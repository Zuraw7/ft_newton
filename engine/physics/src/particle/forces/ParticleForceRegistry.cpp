#include "newton/physics/particle/forces/ParticleForceRegistry.hpp"

#include <algorithm>
#include <cassert>

namespace newton::physics
{
	/**
	 * @brief Registers the generator to act on the particle.
	 *
	 * Registering the same pair twice is treated as an error.
	 */
	void ParticleForceRegistry::add(Particle &particle, ParticleForceGenerator &generator)
	{
		const bool valid = findRegistration(particle, generator) == m_registrations.end();

		assert(valid && "particle and generator pair is already registered");

		if (!valid)
			return;

		m_registrations.push_back({&particle, &generator});
	}

	/**
	 * @brief Unregisters the pair, does nothing if it is not registered.
	 */
	void ParticleForceRegistry::remove(Particle &particle, ParticleForceGenerator &generator)
	{
		const auto it = findRegistration(particle, generator);

		if (it != m_registrations.end())
			m_registrations.erase(it);
	}

	/**
	 * @brief Removes all registrations, particles and generators are not affected.
	 */
	void ParticleForceRegistry::clear()
	{
		m_registrations.clear();
	}

	/**
	 * @brief Lets every generator add its force to its particle.
	 *
	 * Call once per step, before Particle::integrate(), which consumes the forces.
	 *
	 * @param dt step duration in seconds
	 */
	void ParticleForceRegistry::updateForces(float dt)
	{
		for (const auto &registration : m_registrations) {
			registration.generator->updateForce(*registration.particle, dt);
		}
	}

	/**
	 * @brief Returns an iterator to the pair's registration, or the end iterator if not registered.
	 */
	ParticleForceRegistry::Registrations::iterator ParticleForceRegistry::findRegistration(
		Particle &particle, ParticleForceGenerator &generator)
	{
		auto isSamePair = [&particle, &generator](const Registration &registration) {
			return registration.particle == &particle && registration.generator == &generator;
		};

		return std::find_if(m_registrations.begin(), m_registrations.end(), isSamePair);
	}

} // namespace newton::physics
