#ifndef NEWTON_PHYSICS_PARTICLE_FORCES_PARTICLESPRING_HPP
#define NEWTON_PHYSICS_PARTICLE_FORCES_PARTICLESPRING_HPP

#include "newton/physics/particle/Particle.hpp"
#include "newton/physics/particle/forces/ParticleForceGenerator.hpp"

namespace newton::physics
{
	/**
	 * @brief Hooke's law spring between the registered particle and another particle.
	 *
	 * Pushes the particle away when the spring is compressed and pulls it in when stretched.
	 * Acts on one end only: a spring between two particles needs a second instance,
	 * with the same parameters, registered for the other end. The other particle must
	 * outlive the spring.
	 */
	class ParticleSpring : public ParticleForceGenerator
	{
		public:
			explicit ParticleSpring(const Particle &other, float springConst, float restLen);
			/// Prevents binding a temporary, which would leave m_other dangling.
			ParticleSpring(const Particle &&, float, float) = delete;

			void updateForce(Particle &particle, float dt) override;

		private:
			const Particle *m_other; ///< Other end of the spring, non-owning
			float m_springConst;     ///< Stiffness k in N/m
			float m_restLen;         ///< Length at which the spring exerts no force, in m
	};

} // namespace newton::physics

#endif // NEWTON_PHYSICS_PARTICLE_FORCES_PARTICLESPRING_HPP
