#include "newton/physics/particle/forces/ParticleFakeSpring.hpp"

#include <cassert>
#include <cmath>

#include "newton/math/Vec3.hpp"
#include "newton/physics/particle/Particle.hpp"

namespace newton::physics
{
	/**
	 * @param anchor point the particle is pulled to, in world space
	 * @param springConst stiffness per unit mass (k/m) in 1/s^2, must be positive; the same value
	 *                    gives the same motion for any particle mass
	 * @param damping damping coefficient in 1/s, must not be negative and must keep the spring
	 *                underdamped: damping^2 < 4 * springConst
	 */
	ParticleFakeSpring::ParticleFakeSpring(const math::Vec3 &anchor, float springConst, float damping)
		: m_anchor(anchor)
		, m_springConst(springConst)
		, m_damping(damping)
	{
		assert(springConst > 0.0f && "spring constant must be positive");
		assert(damping >= 0.0f && "damping must not be negative");
		assert(damping * damping < 4.0f * springConst &&
		       "damping too high: spring must be underdamped (damping^2 < 4k)");
	}

	const math::Vec3 &ParticleFakeSpring::anchor() const
	{
		return m_anchor;
	}

	/**
	 * @brief Moves the anchor, e.g. each frame to follow a game-controlled point.
	 */
	void ParticleFakeSpring::setAnchor(const math::Vec3 &anchor)
	{
		m_anchor = anchor;
	}

	/**
	 * @brief Adds the force that moves the particle to the exact damped oscillator position after @p dt.
	 */
	void ParticleFakeSpring::updateForce(Particle &particle, float dt)
	{
		assert(dt > 0.0f && "dt must be greater than zero");

		if (!particle.hasFiniteMass())
			return;

		const float discriminant = 4.0f * m_springConst - m_damping * m_damping;
		if (discriminant <= 0.0f)
			return;

		const float gamma = 0.5f * std::sqrt(discriminant);
		const math::Vec3 &velocity = particle.velocity();
		const math::Vec3 position = particle.position() - m_anchor;

		const math::Vec3 c = position * (m_damping / (2.0f * gamma)) + velocity / gamma;

		const math::Vec3 target =
			(position * std::cos(gamma * dt) + c * std::sin(gamma * dt)) * std::exp(-0.5f * dt * m_damping);

		const math::Vec3 acceleration = (target - position) / (dt * dt) - velocity / dt;
		particle.addForce(acceleration * particle.mass());
	}

} // namespace newton::physics
