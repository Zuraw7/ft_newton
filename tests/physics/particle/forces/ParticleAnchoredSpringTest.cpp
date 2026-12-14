#include <gtest/gtest.h>

#include "helpers/ParticleHelpers.hpp"
#include "helpers/Vec3Assertions.hpp"
#include "newton/math/Vec3.hpp"
#include "newton/physics/particle/Particle.hpp"
#include "newton/physics/particle/forces/ParticleAnchoredSpring.hpp"

namespace newton::physics
{
	namespace
	{
		using math::Vec3;
		using test::accumulatedForce;
		using test::particleAt;
		using test::vec3Near;

		const Vec3 END(1.0f, 1.0f, 0.0f); // Other end of the spring
		const float DT = 1.0f / 120.0f;

		TEST(ParticleAnchoredSpring, StretchedPullsTowardsOtherEnd)
		{
			// Length 5, rest 2: force 10 * 3 = 30 along -d / 5
			ParticleAnchoredSpring spring(END, 10.0f, 2.0f);
			Particle p = particleAt({4.0f, 1.0f, 4.0f});

			spring.updateForce(p, DT);

			EXPECT_TRUE(vec3Near(accumulatedForce(p), {-18.0f, 0.0f, -24.0f}));
		}

		TEST(ParticleAnchoredSpring, CompressedPushesAway)
		{
			// Length 1, rest 2: force 10 * 1 = 10 away from the other end
			ParticleAnchoredSpring spring(END, 10.0f, 2.0f);
			Particle p = particleAt({2.0f, 1.0f, 0.0f});

			spring.updateForce(p, DT);

			EXPECT_TRUE(vec3Near(accumulatedForce(p), {10.0f, 0.0f, 0.0f}));
		}

		TEST(ParticleAnchoredSpring, NoForceAtRestLength)
		{
			ParticleAnchoredSpring spring(END, 10.0f, 2.0f);
			Particle p = particleAt({1.0f, 3.0f, 0.0f});

			spring.updateForce(p, DT);

			EXPECT_TRUE(vec3Near(accumulatedForce(p), Vec3()));
		}

		TEST(ParticleAnchoredSpring, NoForceWhenEndsCoincide)
		{
			// The direction is undefined, dividing by the length would give NaN
			ParticleAnchoredSpring spring(END, 10.0f, 2.0f);
			Particle p = particleAt(END);

			spring.updateForce(p, DT);

			EXPECT_TRUE(vec3Near(accumulatedForce(p), Vec3()));
		}

		TEST(ParticleAnchoredSpring, SetAnchorMovesTheEnd)
		{
			ParticleAnchoredSpring spring(END, 10.0f, 2.0f);
			Particle p = particleAt({3.0f, 1.0f, 0.0f});

			// Length grows from the rest length 2 to 3
			spring.setAnchor({0.0f, 1.0f, 0.0f});
			spring.updateForce(p, DT);

			EXPECT_TRUE(vec3Near(spring.anchor(), {0.0f, 1.0f, 0.0f}));
			EXPECT_TRUE(vec3Near(accumulatedForce(p), {-10.0f, 0.0f, 0.0f}));
		}

		TEST(ParticleAnchoredSpringDeathTest, InvalidParametersAreRejected)
		{
			EXPECT_DEBUG_DEATH(ParticleAnchoredSpring(END, 0.0f, 1.0f), "spring constant must be positive");
			EXPECT_DEBUG_DEATH(ParticleAnchoredSpring(END, 1.0f, -1.0f), "rest length must not be negative");
		}

	} // unnamed namespace

} // namespace newton::physics
