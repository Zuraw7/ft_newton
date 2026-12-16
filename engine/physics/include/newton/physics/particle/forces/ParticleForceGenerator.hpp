#ifndef NEWTON_PHYSICS_PARTICLE_FORCES_PARTICLEFORCEGENERATOR_HPP
#define NEWTON_PHYSICS_PARTICLE_FORCES_PARTICLEFORCEGENERATOR_HPP

#include "newton/physics/particle/Particle.hpp"

namespace newton::physics
{
	/**
	 * @brief Base for forces applied to particles through ParticleForceRegistry.
	 *
	 * One generator may act on many particles. Copy and move are protected to prevent slicing
	 * through a base reference.
	 */
	class ParticleForceGenerator
	{
		public:
			virtual ~ParticleForceGenerator() = default;

			/**
			 * @brief Adds this generator's force to the particle via Particle::addForce().
			 *
			 * @param particle particle receiving the force
			 * @param dt step duration in seconds
			 */
			virtual void updateForce(Particle &particle, float dt) = 0;

		protected:
			ParticleForceGenerator() = default;
			ParticleForceGenerator(const ParticleForceGenerator &) = default;
			ParticleForceGenerator &operator=(const ParticleForceGenerator &) = default;
			ParticleForceGenerator(ParticleForceGenerator &&) = default;
			ParticleForceGenerator &operator=(ParticleForceGenerator &&) = default;
	};

} // namespace newton::physics

#endif // NEWTON_PHYSICS_PARTICLE_FORCES_PARTICLEFORCEGENERATOR_HPP
