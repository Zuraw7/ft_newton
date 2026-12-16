#ifndef NEWTON_PHYSICS_PARTICLE_FORCES_PARTICLEANCHOREDSPRING_HPP
#define NEWTON_PHYSICS_PARTICLE_FORCES_PARTICLEANCHOREDSPRING_HPP

#include "newton/math/Vec3.hpp"
#include "newton/physics/particle/Particle.hpp"
#include "newton/physics/particle/forces/ParticleForceGenerator.hpp"

namespace newton::physics
{
	/**
	 * @brief Hooke's law spring between the registered particle and a fixed point.
	 *
	 * One-way: the anchor pulls the particle but feels no force itself. Move it with setAnchor(),
	 * e.g. each frame to follow a camera or another game-controlled point. When the other end
	 * is a simulated particle that should also be pulled, use ParticleSpring.
	 */
	class ParticleAnchoredSpring : public ParticleForceGenerator
	{
		public:
			explicit ParticleAnchoredSpring(const math::Vec3 &anchor, float springConst, float restLen);

			const math::Vec3 &anchor() const;

			void setAnchor(const math::Vec3 &anchor);

			void updateForce(Particle &particle, float dt) override;

		private:
			math::Vec3 m_anchor; ///< Fixed end of the spring, in world space
			float m_springConst; ///< Stiffness k in N/m
			float m_restLen;     ///< Length at which the spring exerts no force, in m
	};

} // namespace newton::physics

#endif // NEWTON_PHYSICS_PARTICLE_FORCES_PARTICLEANCHOREDSPRING_HPP
