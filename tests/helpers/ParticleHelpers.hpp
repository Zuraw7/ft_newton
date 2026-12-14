#ifndef NEWTON_TESTS_HELPERS_PARTICLEHELPERS_HPP
#define NEWTON_TESTS_HELPERS_PARTICLEHELPERS_HPP

#include "newton/math/Vec3.hpp"
#include "newton/physics/particle/Particle.hpp"

namespace newton::test
{
	/**
	 * Damping of 1 keeps the expected results exact, the default value would change every velocity.
	 */
	inline physics::Particle undampedParticle()
	{
		physics::Particle p;
		p.setDamping(1.0f);
		return p;
	}

	inline physics::Particle particleAt(const math::Vec3 &position)
	{
		physics::Particle p = undampedParticle();
		p.setPosition(position);
		return p;
	}

	/**
	 * @brief Returns the sum of forces waiting in the particle, in newtons.
	 *
	 * Particle does not expose its accumulator. Integrating a copy with unit mass, starting from
	 * rest, for one second gives a velocity equal to the force. Works for immovable particles too.
	 */
	inline math::Vec3 accumulatedForce(physics::Particle copy)
	{
		copy.setMass(1.0f);
		copy.setDamping(1.0f);
		copy.setVelocity({});
		copy.setAcceleration({});
		copy.integrate(1.0f);
		return copy.velocity();
	}

} // namespace newton::test

#endif // NEWTON_TESTS_HELPERS_PARTICLEHELPERS_HPP
