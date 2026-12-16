#ifndef NEWTON_PHYSICS_PARTICLE_FORCES_PARTICLEFAKESPRING_HPP
#define NEWTON_PHYSICS_PARTICLE_FORCES_PARTICLEFAKESPRING_HPP

#include "newton/math/Vec3.hpp"
#include "newton/physics/particle/Particle.hpp"
#include "newton/physics/particle/forces/ParticleForceGenerator.hpp"

namespace newton::physics
{
	/**
	 * @brief Damped spring pulling the registered particle to a point, stable at higher stiffness than ParticleSpring.
	 *
	 * Instead of integrating the spring force, it solves the damped oscillator exactly over one
	 * step. Rest length is zero: the particle is pulled to the anchor itself.
	 *
	 * Keep sqrt(springConst) * dt below pi, above that a weakly damped spring can still explode.
	 * At dt = 1/120 s this means springConst up to about 142 000.
	 *
	 * The solution assumes this is the only spring acting on the particle.
	 * Other forces are not part of the solution, e.g. gravity makes the
	 * particle hang slightly below the anchor.
	 */
	class ParticleFakeSpring : public ParticleForceGenerator
	{
		public:
			explicit ParticleFakeSpring(const math::Vec3 &anchor, float springConst, float damping);

			const math::Vec3 &anchor() const;

			void setAnchor(const math::Vec3 &anchor);

			void updateForce(Particle &particle, float dt) override;

		private:
			math::Vec3 m_anchor; ///< Point the particle is pulled to, in world space
			float m_springConst; ///< Stiffness per unit mass (k/m) in 1/s^2
			float m_damping;     ///< Damping coefficient in 1/s
	};

} // namespace newton::physics

#endif // NEWTON_PHYSICS_PARTICLE_FORCES_PARTICLEFAKESPRING_HPP
