#include <gtest/gtest.h>

#include "helpers/ParticleHelpers.hpp"
#include "helpers/Vec3Assertions.hpp"
#include "newton/math/Vec3.hpp"
#include "newton/physics/particle/Particle.hpp"
#include "newton/physics/particle/forces/ParticleDrag.hpp"

namespace newton::physics
{
	namespace
	{
		using math::Vec3;
		using test::accumulatedForce;
		using test::vec3Near;

		const float DT = 1.0f / 120.0f;

		TEST(ParticleDrag, LinearTermScalesWithSpeed)
		{
			// |v| = 5, drag = 2 * 5 = 10 along -v / 5
			ParticleDrag drag(2.0f, 0.0f);
			Particle p;
			p.setVelocity({3.0f, -4.0f, 0.0f});

			drag.updateForce(p, DT);

			EXPECT_TRUE(vec3Near(accumulatedForce(p), {-6.0f, 8.0f, 0.0f}));
		}

		TEST(ParticleDrag, QuadraticTermScalesWithSquaredSpeed)
		{
			// |v| = 5, drag = 2 * 25 = 50 along -v / 5
			ParticleDrag drag(0.0f, 2.0f);
			Particle p;
			p.setVelocity({3.0f, -4.0f, 0.0f});

			drag.updateForce(p, DT);

			EXPECT_TRUE(vec3Near(accumulatedForce(p), {-30.0f, 40.0f, 0.0f}));
		}

		TEST(ParticleDrag, TermsAddUp)
		{
			// drag = 1 * 2 + 3 * 4 = 14
			ParticleDrag drag(1.0f, 3.0f);
			Particle p;
			p.setVelocity({0.0f, 0.0f, 2.0f});

			drag.updateForce(p, DT);

			EXPECT_TRUE(vec3Near(accumulatedForce(p), {0.0f, 0.0f, -14.0f}));
		}

		TEST(ParticleDrag, RestingParticleGetsNoForce)
		{
			ParticleDrag drag(1.0f, 1.0f);
			Particle p;

			drag.updateForce(p, DT);

			EXPECT_TRUE(vec3Near(accumulatedForce(p), Vec3()));
		}

		TEST(ParticleDragDeathTest, NegativeCoefficientsAreRejected)
		{
			EXPECT_DEBUG_DEATH(ParticleDrag(-1.0f, 0.0f), "drag coefficients must not be negative");
			EXPECT_DEBUG_DEATH(ParticleDrag(0.0f, -1.0f), "drag coefficients must not be negative");
		}

	} // unnamed namespace

} // namespace newton::physics
