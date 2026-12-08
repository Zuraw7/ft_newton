#include "newton/physics/particle/forces/ParticleSpring.hpp"

#include <cassert>

#include "newton/math/Vec3.hpp"
#include "newton/physics/particle/Particle.hpp"
#include "particle/forces/SpringForce.hpp"

namespace newton::physics
{
	/**
	 * @param other particle at the other end of the spring
	 * @param springConst stiffness k in N/m, must be positive
	 * @param restLen length at which the spring exerts no force, in m, must not be negative
	 */
	ParticleSpring::ParticleSpring(const Particle &other, float springConst, float restLen)
		: m_other(&other)
		, m_springConst(springConst)
		, m_restLen(restLen)
	{
		assert(springConst > 0.0f && "spring constant must be positive");
		assert(restLen >= 0.0f && "rest length must not be negative");
	}

	/**
	 * @brief Adds the spring force between the particle and the other end.
	 */
	void ParticleSpring::updateForce(Particle &particle, float /* dt */)
	{
		const math::Vec3 springVector = particle.position() - m_other->position();

		particle.addForce(internal::springForce(springVector, m_springConst, m_restLen));
	}

} // namespace newton::physics
