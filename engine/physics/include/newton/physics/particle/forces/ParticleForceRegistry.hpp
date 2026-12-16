#ifndef NEWTON_PHYSICS_PARTICLE_FORCES_PARTICLEFORCEREGISTRY_HPP
#define NEWTON_PHYSICS_PARTICLE_FORCES_PARTICLEFORCEREGISTRY_HPP

#include <vector>

#include "newton/physics/particle/Particle.hpp"
#include "newton/physics/particle/forces/ParticleForceGenerator.hpp"

namespace newton::physics
{
	/**
	 * @brief Pairs particles with the force generators acting on them.
	 *
	 * Does not own particles or generators, both must outlive their registration.
	 * Generators must not modify the registry from within updateForces().
	 */
	class ParticleForceRegistry
	{
		public:
			void add(Particle &particle, ParticleForceGenerator &generator);
			void remove(Particle &particle, ParticleForceGenerator &generator);
			void clear();
			void updateForces(float dt);

		private:
			/**
			 * @brief One generator acting on one particle.
			 */
			struct Registration
			{
					Particle *particle;
					ParticleForceGenerator *generator;
			};

			using Registrations = std::vector<Registration>;

			Registrations::iterator findRegistration(Particle &particle, ParticleForceGenerator &generator);

			Registrations m_registrations;
	};

} // namespace newton::physics

#endif // NEWTON_PHYSICS_PARTICLE_FORCES_PARTICLEFORCEREGISTRY_HPP
