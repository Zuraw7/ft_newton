#include <gtest/gtest.h>

#include "helpers/ParticleHelpers.hpp"
#include "helpers/Vec3Assertions.hpp"
#include "newton/math/Vec3.hpp"
#include "newton/physics/particle/Particle.hpp"
#include "newton/physics/particle/forces/ParticleBuoyancy.hpp"

namespace newton::physics
{
	namespace
	{
		using math::Vec3;
		using test::accumulatedForce;
		using test::particleAt;
		using test::vec3Near;

		// Round values, so expected results are easy to compute
		const float MAX_DEPTH = 0.5f;
		const float VOLUME = 2.0f;
		const float SURFACE = 3.0f;
		const float DENSITY = 4.0f;
		const float GRAVITY = 10.0f;
		const float FULL_FORCE = DENSITY * VOLUME * GRAVITY; // 80 N
		const float DT = 1.0f / 120.0f;

		ParticleBuoyancy makeBuoyancy(float liquidDrag = 0.0f)
		{
			return ParticleBuoyancy(MAX_DEPTH, VOLUME, SURFACE, DENSITY, GRAVITY, liquidDrag);
		}

		TEST(ParticleBuoyancy, NoForceAboveLiquid)
		{
			ParticleBuoyancy buoyancy = makeBuoyancy(5.0f);
			Particle p = particleAt({0.0f, SURFACE + 2.0f, 0.0f});
			p.setVelocity({1.0f, -1.0f, 0.0f});

			buoyancy.updateForce(p, DT);

			EXPECT_TRUE(vec3Near(accumulatedForce(p), Vec3()));
		}

		TEST(ParticleBuoyancy, NoForceWhenTouchingSurface)
		{
			ParticleBuoyancy buoyancy = makeBuoyancy();
			Particle p = particleAt({0.0f, SURFACE + MAX_DEPTH, 0.0f});

			buoyancy.updateForce(p, DT);

			EXPECT_TRUE(vec3Near(accumulatedForce(p), Vec3()));
		}

		TEST(ParticleBuoyancy, FullySubmergedGivesWeightOfDisplacedLiquid)
		{
			ParticleBuoyancy buoyancy = makeBuoyancy();
			Particle justBelow = particleAt({0.0f, SURFACE - MAX_DEPTH, 0.0f});
			Particle deep = particleAt({0.0f, SURFACE - 100.0f, 0.0f});

			buoyancy.updateForce(justBelow, DT);
			buoyancy.updateForce(deep, DT);

			EXPECT_TRUE(vec3Near(accumulatedForce(justBelow), {0.0f, FULL_FORCE, 0.0f}));
			EXPECT_TRUE(vec3Near(accumulatedForce(deep), {0.0f, FULL_FORCE, 0.0f}));
		}

		TEST(ParticleBuoyancy, PartlySubmergedScalesLinearly)
		{
			ParticleBuoyancy buoyancy = makeBuoyancy();
			Particle quarter = particleAt({0.0f, SURFACE + 0.5f * MAX_DEPTH, 0.0f});
			Particle half = particleAt({0.0f, SURFACE, 0.0f});
			Particle threeQuarters = particleAt({0.0f, SURFACE - 0.5f * MAX_DEPTH, 0.0f});

			buoyancy.updateForce(quarter, DT);
			buoyancy.updateForce(half, DT);
			buoyancy.updateForce(threeQuarters, DT);

			EXPECT_TRUE(vec3Near(accumulatedForce(quarter), {0.0f, 0.25f * FULL_FORCE, 0.0f}));
			EXPECT_TRUE(vec3Near(accumulatedForce(half), {0.0f, 0.5f * FULL_FORCE, 0.0f}));
			EXPECT_TRUE(vec3Near(accumulatedForce(threeQuarters), {0.0f, 0.75f * FULL_FORCE, 0.0f}));
		}

		TEST(ParticleBuoyancy, LiquidDragOpposesVelocityAndScalesWithSubmersion)
		{
			ParticleBuoyancy buoyancy = makeBuoyancy(5.0f);
			Particle full = particleAt({0.0f, SURFACE - 10.0f, 0.0f});
			Particle half = particleAt({0.0f, SURFACE, 0.0f});
			full.setVelocity({2.0f, 0.0f, -4.0f});
			half.setVelocity({2.0f, 0.0f, -4.0f});

			buoyancy.updateForce(full, DT);
			buoyancy.updateForce(half, DT);

			EXPECT_TRUE(vec3Near(accumulatedForce(full), {-10.0f, FULL_FORCE, 20.0f}));
			EXPECT_TRUE(vec3Near(accumulatedForce(half), {-5.0f, 0.5f * FULL_FORCE, 10.0f}));
		}

		TEST(ParticleBuoyancy, LightObjectSettlesWhereBuoyancyEqualsWeight)
		{
			// Weight is a quarter of the full force, so it floats a quarter submerged
			ParticleBuoyancy buoyancy = makeBuoyancy(20.0f);
			Particle p = particleAt({0.0f, SURFACE + 2.0f, 0.0f});
			p.setMass(0.25f * FULL_FORCE / GRAVITY);
			p.setAcceleration({0.0f, -GRAVITY, 0.0f});

			for (int i = 0; i < 120 * 30; ++i) {
				buoyancy.updateForce(p, DT);
				p.integrate(DT);
			}

			EXPECT_TRUE(vec3Near(p.position(), {0.0f, SURFACE + 0.5f * MAX_DEPTH, 0.0f}, 1e-3f));
			EXPECT_TRUE(vec3Near(p.velocity(), Vec3(), 1e-3f));
		}

		TEST(ParticleBuoyancyDeathTest, InvalidParametersAreRejected)
		{
			EXPECT_DEBUG_DEATH(ParticleBuoyancy(0.0f, 1.0f, 0.0f, 1.0f, 1.0f), "max depth must be positive");
			EXPECT_DEBUG_DEATH(ParticleBuoyancy(1.0f, 0.0f, 0.0f, 1.0f, 1.0f), "volume must be positive");
			EXPECT_DEBUG_DEATH(ParticleBuoyancy(1.0f, 1.0f, 0.0f, 0.0f, 1.0f), "liquid density must be positive");
			EXPECT_DEBUG_DEATH(ParticleBuoyancy(1.0f, 1.0f, 0.0f, 1.0f, -1.0f), "gravity must be positive");
			EXPECT_DEBUG_DEATH(ParticleBuoyancy(1.0f, 1.0f, 0.0f, 1.0f, 1.0f, -1.0f),
			                   "liquid drag must not be negative");
		}

	} // unnamed namespace

} // namespace newton::physics
