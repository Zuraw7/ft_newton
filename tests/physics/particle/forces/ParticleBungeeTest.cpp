#include <gtest/gtest.h>

#include "helpers/ParticleHelpers.hpp"
#include "helpers/Vec3Assertions.hpp"
#include "newton/math/Vec3.hpp"
#include "newton/physics/particle/Particle.hpp"
#include "newton/physics/particle/forces/ParticleBungee.hpp"

namespace newton::physics
{
	namespace
	{
		using math::Vec3;
		using test::accumulatedForce;
		using test::particleAt;
		using test::vec3Near;

		const Vec3 END(1.0f, 1.0f, 0.0f); // Other end of the cord
		const float DT = 1.0f / 120.0f;

		TEST(ParticleBungee, StretchedPullsTowardsOtherEnd)
		{
			// Length 5, rest 2: force 10 * 3 = 30 along -d / 5
			const Particle other = particleAt(END);
			ParticleBungee bungee(other, 10.0f, 2.0f);
			Particle p = particleAt({4.0f, 1.0f, 4.0f});

			bungee.updateForce(p, DT);

			EXPECT_TRUE(vec3Near(accumulatedForce(p), {-18.0f, 0.0f, -24.0f}));
		}

		TEST(ParticleBungee, SlackGivesNoForce)
		{
			// A spring would push here, a cord cannot
			const Particle other = particleAt(END);
			ParticleBungee bungee(other, 10.0f, 2.0f);
			Particle p = particleAt({2.0f, 1.0f, 0.0f});

			bungee.updateForce(p, DT);

			EXPECT_TRUE(vec3Near(accumulatedForce(p), Vec3()));
		}

		TEST(ParticleBungee, NoForceAtRestLength)
		{
			const Particle other = particleAt(END);
			ParticleBungee bungee(other, 10.0f, 2.0f);
			Particle p = particleAt({3.0f, 1.0f, 0.0f});

			bungee.updateForce(p, DT);

			EXPECT_TRUE(vec3Near(accumulatedForce(p), Vec3()));
		}

		TEST(ParticleBungee, NoForceWhenEndsCoincide)
		{
			const Particle other = particleAt(END);
			ParticleBungee bungee(other, 10.0f, 0.0f);
			Particle p = particleAt(END);

			bungee.updateForce(p, DT);

			EXPECT_TRUE(vec3Near(accumulatedForce(p), Vec3()));
		}

		TEST(ParticleBungeeDeathTest, InvalidParametersAreRejected)
		{
			const Particle other;

			EXPECT_DEBUG_DEATH(ParticleBungee(other, 0.0f, 1.0f), "spring constant must be positive");
			EXPECT_DEBUG_DEATH(ParticleBungee(other, 1.0f, -1.0f), "rest length must not be negative");
		}

	} // unnamed namespace

} // namespace newton::physics
