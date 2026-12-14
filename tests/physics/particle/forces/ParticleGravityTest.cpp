#include <gtest/gtest.h>

#include "helpers/ParticleHelpers.hpp"
#include "helpers/Vec3Assertions.hpp"
#include "newton/math/Vec3.hpp"
#include "newton/physics/particle/Particle.hpp"
#include "newton/physics/particle/forces/ParticleGravity.hpp"

namespace newton::physics
{
	namespace
	{
		using math::Vec3;
		using test::accumulatedForce;
		using test::undampedParticle;
		using test::vec3Near;

		const Vec3 GRAVITY(0.0f, -10.0f, 0.0f); // Round value, so expected results are easy to compute
		const float DT = 1.0f / 120.0f;

		TEST(ParticleGravity, ForceIsMassTimesGravity)
		{
			ParticleGravity gravity(GRAVITY);
			Particle p;
			p.setMass(2.0f);

			gravity.updateForce(p, DT);

			EXPECT_TRUE(vec3Near(accumulatedForce(p), {0.0f, -20.0f, 0.0f}));
		}

		TEST(ParticleGravity, AccelerationIgnoresMass)
		{
			ParticleGravity gravity(GRAVITY);
			Particle light = undampedParticle();
			Particle heavy = undampedParticle();
			light.setMass(0.5f);
			heavy.setMass(50.0f);

			gravity.updateForce(light, DT);
			gravity.updateForce(heavy, DT);
			light.integrate(1.0f);
			heavy.integrate(1.0f);

			EXPECT_TRUE(vec3Near(light.velocity(), GRAVITY));
			EXPECT_TRUE(vec3Near(heavy.velocity(), GRAVITY));
		}

		TEST(ParticleGravity, SkipsInfiniteMass)
		{
			ParticleGravity gravity(GRAVITY);
			Particle p;
			p.setInverseMass(0.0f);

			gravity.updateForce(p, DT);

			EXPECT_TRUE(vec3Near(accumulatedForce(p), Vec3()));
		}

	} // unnamed namespace

} // namespace newton::physics
