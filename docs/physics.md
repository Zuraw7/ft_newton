# Physics {#physics}

[fiedler-timestep]: https://gafferongames.com/post/fix_your_timestep/
[fiedler-integration]: https://gafferongames.com/post/integration_basics/
[wiki-semi-implicit-euler]: https://en.wikipedia.org/wiki/Semi-implicit_Euler_method
[cyclone]: https://github.com/idmillington/cyclone-physics
[wiki-force]: https://en.wikipedia.org/wiki/Force
[wiki-impulse]: https://en.wikipedia.org/wiki/Impulse_(physics)

[TOC]

How the simulation works and why these methods were chosen. The engine is written from scratch on top of
`newton_math` and follows Millington's book, with the differences listed [below](#physics-millington).
So far it covers particles and the forces acting on them.

All values are in SI units: meters, seconds, kilograms, newtons.

## Particles {#physics-particles}

A @ref newton::physics::Particle "Particle" is a point mass: it has a position, a velocity and a mass, but no size
and no rotation.

Mass is stored as its inverse. Integration needs `1 / m` anyway, and an immovable object gets inverse mass 0 instead
of an infinite mass.

### Integration

Each step turns the acceleration into a new velocity and the velocity into a new position:

```bash
a  = g + F / m
v' = (v + a * dt) * damping^dt
p' = p + v' * dt
```

This is the **semi-implicit Euler** method: the position moves with the *new* velocity. Explicit Euler, used in the
book, moves it with the old one. Both cost the same, but explicit Euler adds energy in every step, so a spring swings
wider and wider. Semi-implicit Euler keeps the energy close to constant as long as the step is short enough.

It is still an approximation. Under constant acceleration the velocity is exact, and the position is off by
`a * dt * t / 2`, so the error shrinks in proportion to the step.

### Damping

Damping is the fraction of velocity kept **per second**, hence the power of `dt`. Multiplying by a constant in every
step would slow objects down more at a higher step rate. The default 0.995 is a very light resistance, 1 turns damping
off.

## Forces {#physics-forces}

Forces are added to the particle during a step, summed, divided by the mass in `integrate()` and cleared. Adding them up
is enough, because the acceleration depends only on the total force (d'Alembert's principle).

A force comes from a generator derived from @ref newton::physics::ParticleForceGenerator "ParticleForceGenerator".
@ref newton::physics::ParticleForceRegistry "ParticleForceRegistry" stores pairs of a particle and a generator acting on
it. One step is:

1. `registry.updateForces(dt)`: every generator adds its force,
2. `particle.integrate(dt)` for every particle: forces become motion and are cleared.

| Generator | Force | Acts between |
| --- | --- | --- |
| @ref newton::physics::ParticleGravity "ParticleGravity" | `m * g` | particle and the world |
| @ref newton::physics::ParticleDrag "ParticleDrag" | `-v̂ * (k1 * speed + k2 * speed^2)` | particle and the air |
| @ref newton::physics::ParticleSpring "ParticleSpring" | `-k * (length - l0) * d̂` | two particles |
| @ref newton::physics::ParticleAnchoredSpring "ParticleAnchoredSpring" | `-k * (length - l0) * d̂` | particle and a point |
| @ref newton::physics::ParticleBungee "ParticleBungee" | as a spring, only when stretched | two particles |
| @ref newton::physics::ParticleFakeSpring "ParticleFakeSpring" | reaches the solved position | particle and a point |
| @ref newton::physics::ParticleBuoyancy "ParticleBuoyancy" | `rho * V * g * s - c * s * v` | particle and a liquid |

`speed` is the length of `v`, `length` is the length of `d`, the vector from the other end of the spring to the
particle. A hat marks the direction alone: `v̂` and `d̂` have length 1.

### Gravity

Gravity gives every object the same acceleration, and there are two ways to apply it:

- `Particle::setAcceleration()`: added directly, the mass is not involved. The cheaper and usual choice.
- `ParticleGravity`: a force `m * g`. The mass cancels out when `integrate()` divides by it, so the result is the same.
  Useful when only some particles should fall.

Using both at once doubles gravity.

### Springs

`l0` is the rest length, at which the spring exerts no force, and `k` the stiffness in N/m.
A stretched spring pulls and a compressed one pushes. When both ends meet, the direction is undefined and the force
is zero.

A generator pushes only the particle it is registered for. To connect two particles, create two springs, one for each
end. Their forces are opposite, so the total momentum does not change.

The stiffness can be chosen from the expected behavior:

- from the stretch `x` under the weight of mass `m`: `k = m * g / x`,
- from the frequency `f` of the swing: `k = m * (2 * pi * f)^2`.

### Stiff springs

The stiffness of a spring is limited. Within one step the force is constant, so if the step is too long, the particle
overshoots the rest position further every time and the simulation explodes. For semi-implicit Euler and a spring with
one end fixed, the limit is:

```bash
k < 4 * m / dt^2
```

For 1 kg and a step of 1/120 s this is 57 600 N/m. Lighter particles and longer steps lower it.

`ParticleFakeSpring` raises the limit. The motion of a damped spring has an exact solution, so instead of applying the
current force for the whole step, it computes where the particle should be at the end of it:

```bash
gamma = sqrt(4 * k - b^2) / 2
c     = x0 * b / (2 * gamma) + v0 / gamma
x(dt) = (x0 * cos(gamma * dt) + c * sin(gamma * dt)) * e^(-b * dt / 2)
```

Here `x0` is the position relative to the anchor, `v0` the velocity and `b` the damping coefficient. The generator then
adds the force that takes the particle there in one step: `F = m * ((x(dt) - x0) / dt^2 - v0 / dt)`.

It has its own limitations:

- `k` is a stiffness per unit mass, in 1/s^2, so it is not interchangeable with `k` of the other springs.
- The formula covers only a spring that swings: `b^2 < 4 * k`.
- It must be the only spring acting on the particle. It does not suit chains or cloth.
- Only the position is exact. The velocity after the step is the average over the step, so the swing fades even with
  `b = 0`, and a weakly damped spring can still explode when `gamma * dt` exceeds pi. At 1/120 s this means `k` above
  about 142 000.

### Buoyancy

An object in a liquid is pushed up by the weight of the liquid it displaces (Archimedes): `rho * V * g`, with the
liquid density `rho` and the object volume `V`. For an object partly under the surface, the force is multiplied by the
submerged fraction:

```bash
s = (liquidHeight + maxDepth - y) / (2 * maxDepth)    limited to [0, 1]
```

`y` is the center of the object and `maxDepth` half of its height. The fraction grows linearly with depth, which is
exact for an object with vertical walls, such as an upright box, and an approximation for other shapes.

Buoyancy alone would make the object bob almost forever, so the generator can also add liquid drag `-c * s * v`. It
scales with the same fraction and disappears above the surface, unlike `ParticleDrag`, which always acts.

## Books

- Ian Millington, *Game Physics Engine Development*

## Articles

- Glenn Fiedler, [Fix Your Timestep!][fiedler-timestep]
- Glenn Fiedler, [Integration Basics][fiedler-integration]
- [Semi-implicit Euler method][wiki-semi-implicit-euler]
- [Force][wiki-force]
- [Impulse][wiki-impulse]
