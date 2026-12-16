#ifndef NEWTON_PHYSICS_PARTICLE_FORCES_PARTICLEBUOYANCY_HPP
#define NEWTON_PHYSICS_PARTICLE_FORCES_PARTICLEBUOYANCY_HPP

#include "newton/physics/particle/Particle.hpp"
#include "newton/physics/particle/forces/ParticleForceGenerator.hpp"

namespace newton::physics
{
	/**
	 * @brief Buoyancy (Archimedes) and drag of a flat liquid surface, acting on +Y.
	 *
	 * Approximates the submerged volume as growing linearly with depth: exact for a block with
	 * vertical sides, close enough for other shapes. Volume and maxDepth describe the object,
	 * so one instance can be shared only by particles of the same size.
	 */
	class ParticleBuoyancy : public ParticleForceGenerator
	{
		public:
			explicit ParticleBuoyancy(float maxDepth, float volume, float liquidHeight, float liquidDensity,
			                          float gravity, float liquidDrag = 0.0f);

			void updateForce(Particle &particle, float dt) override;

		private:
			float m_maxDepth;      ///< Half the object's height, in m
			float m_volume;        ///< Object volume in m^3
			float m_liquidHeight;  ///< Y of the liquid surface, in m
			float m_liquidDensity; ///< kg/m^3
			float m_gravity;       ///< Magnitude in m/s^2
			float m_liquidDrag;    ///< Linear drag coefficient in kg/s, scaled by the submerged fraction
	};

} // namespace newton::physics

#endif // NEWTON_PHYSICS_PARTICLE_FORCES_PARTICLEBUOYANCY_HPP
