#ifndef NEWTON_PHYSICS_PARTICLE_FORCES_SPRINGFORCE_HPP
#define NEWTON_PHYSICS_PARTICLE_FORCES_SPRINGFORCE_HPP

#include "newton/math/Vec3.hpp"

namespace newton::physics::internal
{
	/**
	 * @brief Hooke's law force -k * (|d| - restLen) * d̂ on the end that springVector points to.
	 *
	 * Shared by the spring force generators.
	 *
	 * @param springVector d, from the other end of the spring to the end receiving the force
	 * @param springConst stiffness k in N/m
	 * @param restLen length at which the spring exerts no force, in m
	 * @return force in N; zero when both ends coincide, since the direction is undefined
	 */
	inline math::Vec3 springForce(const math::Vec3 &springVector, float springConst, float restLen)
	{
		const float len = springVector.magnitude();

		if (len <= 0.0f)
			return {};

		return -springConst * (len - restLen) * springVector / len;
	}

} // namespace newton::physics::internal

#endif // NEWTON_PHYSICS_PARTICLE_FORCES_SPRINGFORCE_HPP
