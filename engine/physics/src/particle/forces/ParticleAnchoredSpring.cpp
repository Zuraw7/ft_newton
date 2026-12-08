#include "newton/physics/particle/forces/ParticleAnchoredSpring.hpp"

#include <cassert>

#include "newton/math/Vec3.hpp"
#include "newton/physics/particle/Particle.hpp"
#include "particle/forces/SpringForce.hpp"

namespace newton::physics
{
	/**
	 * @param anchor fixed end of the spring, in world space
	 * @param springConst stiffness k in N/m, must be positive
	 * @param restLen length at which the spring exerts no force, in m, must not be negative
	 */
	ParticleAnchoredSpring::ParticleAnchoredSpring(const math::Vec3 &anchor, float springConst, float restLen)
		: m_anchor(anchor)
		, m_springConst(springConst)
		, m_restLen(restLen)
	{
		assert(springConst > 0.0f && "spring constant must be positive");
		assert(restLen >= 0.0f && "rest length must not be negative");
	}

	const math::Vec3 &ParticleAnchoredSpring::anchor() const
	{
		return m_anchor;
	}

	/**
	 * @brief Moves the anchor, e.g. each frame to follow a game-controlled point.
	 */
	void ParticleAnchoredSpring::setAnchor(const math::Vec3 &anchor)
	{
		m_anchor = anchor;
	}

	/**
	 * @brief Adds the spring force between the particle and the anchor.
	 */
	void ParticleAnchoredSpring::updateForce(Particle &particle, float /* dt */)
	{
		const math::Vec3 springVector = particle.position() - m_anchor;

		particle.addForce(internal::springForce(springVector, m_springConst, m_restLen));
	}

} // namespace newton::physics
