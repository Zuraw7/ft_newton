#include "newton/physics/particle/forces/ParticleGravity.hpp"

#include "newton/math/Vec3.hpp"
#include "newton/physics/particle/Particle.hpp"

namespace newton::physics
{
	/**
	 * @param gravity acceleration in m/s^2, e.g. {0, -9.81f, 0}
	 */
	ParticleGravity::ParticleGravity(const math::Vec3 &gravity)
		: m_gravity(gravity)
	{}

	/**
	 * @brief Adds mass * gravity, so every particle gets the same acceleration.
	 *
	 * Skips particles with infinite mass.
	 */
	void ParticleGravity::updateForce(Particle &particle, float /* dt */)
	{
		if (!particle.hasFiniteMass())
			return;

		particle.addForce(m_gravity * particle.mass());
	}

} // namespace newton::physics
