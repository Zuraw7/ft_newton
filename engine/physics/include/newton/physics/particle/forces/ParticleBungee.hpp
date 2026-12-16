#ifndef NEWTON_PHYSICS_PARTICLE_FORCES_PARTICLEBUNGEE_HPP
#define NEWTON_PHYSICS_PARTICLE_FORCES_PARTICLEBUNGEE_HPP

#include "newton/physics/particle/Particle.hpp"
#include "newton/physics/particle/forces/ParticleForceGenerator.hpp"

namespace newton::physics
{
	/**
	 * @brief Elastic cord between the registered particle and another particle.
	 *
	 * Like ParticleSpring, but only pulls: a slack cord (shorter than its rest length)
	 * exerts no force. Acts on one end only: a cord between two particles needs a second
	 * instance, with the same parameters, registered for the other end. The other particle
	 * must outlive the cord.
	 */
	class ParticleBungee : public ParticleForceGenerator
	{
		public:
			explicit ParticleBungee(const Particle &other, float springConst, float restLen);
			/// Prevents binding a temporary, which would leave m_other dangling.
			ParticleBungee(const Particle &&, float, float) = delete;

			void updateForce(Particle &particle, float dt) override;

		private:
			const Particle *m_other; ///< Other end of the cord, non-owning
			float m_springConst;     ///< Stiffness k in N/m
			float m_restLen;         ///< Length below which the cord is slack, in m
	};

} // namespace newton::physics

#endif // NEWTON_PHYSICS_PARTICLE_FORCES_PARTICLEBUNGEE_HPP
