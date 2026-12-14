#include <gtest/gtest.h>

#include "helpers/ParticleHelpers.hpp"
#include "helpers/Vec3Assertions.hpp"
#include "newton/math/Vec3.hpp"
#include "newton/physics/particle/Particle.hpp"
#include "newton/physics/particle/forces/ParticleSpring.hpp"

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

		TEST(ParticleSpring, StretchedPullsTowardsOtherEnd)
		{
			// Length 5, rest 2: force 10 * 3 = 30 along -d / 5
			const Particle other = particleAt(END);
			ParticleSpring spring(other, 10.0f, 2.0f);
			Particle p = particleAt({4.0f, 1.0f, 4.0f});

			spring.updateForce(p, DT);

			EXPECT_TRUE(vec3Near(accumulatedForce(p), {-18.0f, 0.0f, -24.0f}));
		}

		TEST(ParticleSpring, CompressedPushesAway)
		{
			// Length 1, rest 2: force 10 * 1 = 10 away from the other end
			const Particle other = particleAt(END);
			ParticleSpring spring(other, 10.0f, 2.0f);
			Particle p = particleAt({2.0f, 1.0f, 0.0f});

			spring.updateForce(p, DT);

			EXPECT_TRUE(vec3Near(accumulatedForce(p), {10.0f, 0.0f, 0.0f}));
		}

		TEST(ParticleSpring, NoForceAtRestLength)
		{
			const Particle other = particleAt(END);
			ParticleSpring spring(other, 10.0f, 2.0f);
			Particle p = particleAt({1.0f, 3.0f, 0.0f});

			spring.updateForce(p, DT);

			EXPECT_TRUE(vec3Near(accumulatedForce(p), Vec3()));
		}

		TEST(ParticleSpring, NoForceWhenEndsCoincide)
		{
			// The direction is undefined, dividing by the length would give NaN
			const Particle other = particleAt(END);
			ParticleSpring spring(other, 10.0f, 2.0f);
			Particle p = particleAt(END);

			spring.updateForce(p, DT);

			EXPECT_TRUE(vec3Near(accumulatedForce(p), Vec3()));
		}

		TEST(ParticleSpring, OtherEndIsNotAffected)
		{
			Particle other = particleAt(END);
			ParticleSpring spring(other, 10.0f, 2.0f);
			Particle p = particleAt({6.0f, 1.0f, 0.0f});

			spring.updateForce(p, DT);

			EXPECT_TRUE(vec3Near(accumulatedForce(other), Vec3()));
		}

		TEST(ParticleSpring, FollowsMovingOtherEnd)
		{
			Particle other = particleAt(END);
			ParticleSpring spring(other, 10.0f, 2.0f);
			Particle p = particleAt({3.0f, 1.0f, 0.0f});

			// Length grows from the rest length 2 to 3
			other.setPosition({0.0f, 1.0f, 0.0f});
			spring.updateForce(p, DT);

			EXPECT_TRUE(vec3Near(accumulatedForce(p), {-10.0f, 0.0f, 0.0f}));
		}

		TEST(ParticleSpring, PairOfSpringsKeepsMomentum)
		{
			Particle a = particleAt({-1.0f, 0.0f, 0.0f});
			Particle b = particleAt({2.0f, 1.0f, 0.0f});
			a.setMass(1.0f);
			b.setMass(3.0f);
			ParticleSpring onA(b, 20.0f, 1.0f);
			ParticleSpring onB(a, 20.0f, 1.0f);

			for (int i = 0; i < 120; ++i) {
				onA.updateForce(a, DT);
				onB.updateForce(b, DT);
				a.integrate(DT);
				b.integrate(DT);
			}

			// Both started at rest, so the total momentum must stay zero while they move
			EXPECT_GT(a.velocity().magnitude(), 0.1f);
			EXPECT_TRUE(vec3Near(a.velocity() * a.mass() + b.velocity() * b.mass(), Vec3(), 1e-3f));
		}

		TEST(ParticleSpringDeathTest, InvalidParametersAreRejected)
		{
			const Particle other;

			EXPECT_DEBUG_DEATH(ParticleSpring(other, 0.0f, 1.0f), "spring constant must be positive");
			EXPECT_DEBUG_DEATH(ParticleSpring(other, 1.0f, -1.0f), "rest length must not be negative");
		}

	} // unnamed namespace

} // namespace newton::physics
