#ifndef NEWTON_PHYSICS_PARTICLE_FORCES_PARTICLEDRAG_HPP
#define NEWTON_PHYSICS_PARTICLE_FORCES_PARTICLEDRAG_HPP

#include "newton/physics/particle/Particle.hpp"
#include "newton/physics/particle/forces/ParticleForceGenerator.hpp"

namespace newton::physics
{
	/**
	 * @brief Slows particles down with a force opposite to their velocity.
	 *
	 * One instance can act on many particles.
	 */
	class ParticleDrag : public ParticleForceGenerator
	{
		public:
			explicit ParticleDrag(float k1, float k2);

			void updateForce(Particle &particle, float dt) override;

		private:
			float m_k1; ///< Linear coefficient in kg/s
			float m_k2; ///< Quadratic coefficient in kg/m
	};

} // namespace newton::physics

#endif // NEWTON_PHYSICS_PARTICLE_FORCES_PARTICLEDRAG_HPP
