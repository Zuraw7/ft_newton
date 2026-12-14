#include "newton/physics/particle/forces/ParticleBuoyancy.hpp"

#include <cassert>

#include "newton/math/Vec3.hpp"
#include "newton/physics/particle/Particle.hpp"

namespace newton::physics
{
	/**
	 * @param maxDepth half the object's height in m; the object is fully submerged once its
	 * center is this far below the surface; must be positive
	 * @param volume object volume in m^3, must be positive
	 * @param liquidHeight Y of the liquid surface, in m
	 * @param liquidDensity kg/m^3 (e.g. density of water), must be positive
	 * @param gravity magnitude in m/s^2, must be positive
	 * @param liquidDrag linear drag in kg/s that damps bobbing, must not be negative; 0 keeps
	 * the object bobbing (damped only by Particle damping)
	 */
	ParticleBuoyancy::ParticleBuoyancy(float maxDepth, float volume, float liquidHeight, float liquidDensity,
	                                   float gravity, float liquidDrag)
		: m_maxDepth(maxDepth)
		, m_volume(volume)
		, m_liquidHeight(liquidHeight)
		, m_liquidDensity(liquidDensity)
		, m_gravity(gravity)
		, m_liquidDrag(liquidDrag)
	{
		assert(maxDepth > 0.0f && "max depth must be positive");
		assert(volume > 0.0f && "volume must be positive");
		assert(liquidDensity > 0.0f && "liquid density must be positive");
		assert(gravity > 0.0f && "gravity must be positive");
		assert(liquidDrag >= 0.0f && "liquid drag must not be negative");
	}

	/**
	 * @brief Adds liquidDensity * volume * gravity upwards and liquid drag, both scaled by the
	 * submerged fraction; adds nothing above the liquid.
	 */
	void ParticleBuoyancy::updateForce(Particle &particle, float /* dt */)
	{
		const float height = particle.position().y;

		if (height >= m_liquidHeight + m_maxDepth)
			return;

		const float submerged = (height <= m_liquidHeight - m_maxDepth)
		                            ? 1.0f
		                            : (m_liquidHeight + m_maxDepth - height) / (2.0f * m_maxDepth);
		const math::Vec3 buoyancy(0.0f, m_liquidDensity * m_volume * m_gravity * submerged, 0.0f);
		const math::Vec3 drag = -m_liquidDrag * submerged * particle.velocity();

		particle.addForce(buoyancy + drag);
	}

} // namespace newton::physics
