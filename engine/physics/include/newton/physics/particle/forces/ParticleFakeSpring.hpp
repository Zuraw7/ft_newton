#ifndef NEWTON_PHYSICS_PARTICLE_FORCES_PARTICLEFAKESPRING_HPP
#define NEWTON_PHYSICS_PARTICLE_FORCES_PARTICLEFAKESPRING_HPP

#include "newton/math/Vec3.hpp"
#include "newton/physics/particle/Particle.hpp"
#include "newton/physics/particle/ParticleForceGenerator.hpp"

namespace newton::physics
{
	/**
	 * @brief Damped spring pulling the registered particle to a point, stable even when stiff.
	 *
	 * Instead of integrating the spring force, it solves the damped oscillator exactly over one
	 * step, so a large springConst does not explode the way ParticleSpring can. Rest length is
	 * zero: the particle is pulled to the anchor itself.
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
