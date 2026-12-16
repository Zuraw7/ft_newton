#ifndef NEWTON_PHYSICS_PARTICLE_FORCES_PARTICLEGRAVITY_HPP
#define NEWTON_PHYSICS_PARTICLE_FORCES_PARTICLEGRAVITY_HPP

#include "newton/math/Vec3.hpp"
#include "newton/physics/particle/Particle.hpp"
#include "newton/physics/particle/forces/ParticleForceGenerator.hpp"

namespace newton::physics
{
	/**
	 * @brief Applies gravity as a force, so it accumulates with other forces.
	 *
	 * Alternative to Particle::setAcceleration() for gravity that differs between particles
	 * or changes over time. One instance can act on many particles.
	 */
	class ParticleGravity : public ParticleForceGenerator
	{
		public:
			explicit ParticleGravity(const math::Vec3 &gravity);

			void updateForce(Particle &particle, float dt) override;

		private:
			math::Vec3 m_gravity; ///< Acceleration in m/s^2
	};

} // namespace newton::physics

#endif // NEWTON_PHYSICS_PARTICLE_FORCES_PARTICLEGRAVITY_HPP
