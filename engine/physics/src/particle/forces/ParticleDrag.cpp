#include "newton/physics/particle/forces/ParticleDrag.hpp"

#include <cassert>

#include "newton/math/Vec3.hpp"
#include "newton/physics/particle/Particle.hpp"

namespace newton::physics
{
	/**
	 * @param k1 linear coefficient in kg/s, dominates at low speed, must not be negative
	 * @param k2 quadratic coefficient in kg/m, dominates at high speed, must not be negative
	 */
	ParticleDrag::ParticleDrag(float k1, float k2)
		: m_k1(k1)
		, m_k2(k2)
	{
		assert(m_k1 >= 0.0f && m_k2 >= 0.0f && "drag coefficients must not be negative");
	}

	/**
	 * @brief Adds -v̂ * (k1 * |v| + k2 * |v|^2), adds nothing to a resting particle.
	 */
	void ParticleDrag::updateForce(Particle &particle, float /* dt */)
	{
		const math::Vec3 &velocity = particle.velocity();

		const float speed = velocity.magnitude();
		const float drag = m_k1 * speed + m_k2 * speed * speed;

		particle.addForce(velocity.normalized() * -drag);
	}

} // namespace newton::physics
