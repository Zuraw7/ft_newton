#include "newton/physics/particle/forces/ParticleBungee.hpp"

#include <cassert>

#include "newton/math/Vec3.hpp"
#include "newton/physics/particle/Particle.hpp"
#include "particle/forces/SpringForce.hpp"

namespace newton::physics
{
	/**
	 * @param other particle at the other end of the cord
	 * @param springConst stiffness k in N/m, must be positive
	 * @param restLen length below which the cord is slack, in m, must not be negative
	 */
	ParticleBungee::ParticleBungee(const Particle &other, float springConst, float restLen)
		: m_other(&other)
		, m_springConst(springConst)
		, m_restLen(restLen)
	{
		assert(springConst > 0.0f && "spring constant must be positive");
		assert(restLen >= 0.0f && "rest length must not be negative");
	}

	/**
	 * @brief Adds the spring force pulling the particle towards the other end, if the cord is stretched.
	 */
	void ParticleBungee::updateForce(Particle &particle, float /* dt */)
	{
		const math::Vec3 springVector = particle.position() - m_other->position();

		if (springVector.squareMagnitude() <= m_restLen * m_restLen)
			return;

		particle.addForce(internal::springForce(springVector, m_springConst, m_restLen));
	}

} // namespace newton::physics
