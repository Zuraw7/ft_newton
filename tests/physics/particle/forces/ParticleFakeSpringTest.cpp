#include <cmath>

#include <gtest/gtest.h>

#include "helpers/ParticleHelpers.hpp"
#include "helpers/Vec3Assertions.hpp"
#include "newton/math/Vec3.hpp"
#include "newton/physics/particle/Particle.hpp"
#include "newton/physics/particle/forces/ParticleAnchoredSpring.hpp"
#include "newton/physics/particle/forces/ParticleFakeSpring.hpp"

namespace newton::physics
{
	namespace
	{
		using math::Vec3;
		using test::accumulatedForce;
		using test::particleAt;
		using test::vec3Near;

		const Vec3 ANCHOR(1.0f, 2.0f, 0.0f);
		const float DT = 1.0f / 120.0f;

		// One step must land exactly on the oscillator solution
		// x(t) = e^(-d * t / 2) * (x0 * cos(g * t) + c * sin(g * t)), g = sqrt(4k - d^2) / 2

		TEST(ParticleFakeSpring, UndampedStepMatchesCosine)
		{
			// k = 4, d = 0: g = 2, x(0.5) = cos(1)
			ParticleFakeSpring spring(ANCHOR, 4.0f, 0.0f);
			Particle p = particleAt(ANCHOR + Vec3(1.0f, 0.0f, 0.0f));

			spring.updateForce(p, 0.5f);
			p.integrate(0.5f);

			EXPECT_TRUE(vec3Near(p.position(), ANCHOR + Vec3(std::cos(1.0f), 0.0f, 0.0f)));
		}

		TEST(ParticleFakeSpring, InitialVelocityGivesSine)
		{
			// k = 4, d = 0: g = 2, c = v / g = 1, x(0.5) = sin(1)
			ParticleFakeSpring spring(ANCHOR, 4.0f, 0.0f);
			Particle p = particleAt(ANCHOR);
			p.setVelocity({0.0f, 2.0f, 0.0f});

			spring.updateForce(p, 0.5f);
			p.integrate(0.5f);

			EXPECT_TRUE(vec3Near(p.position(), ANCHOR + Vec3(0.0f, std::sin(1.0f), 0.0f)));
		}

		TEST(ParticleFakeSpring, DampedStepMatchesFormula)
		{
			// k = 5, d = 2: g = 2, c = x0 * d / (2g) = 0.5
			ParticleFakeSpring spring(ANCHOR, 5.0f, 2.0f);
			Particle p = particleAt(ANCHOR + Vec3(1.0f, 0.0f, 0.0f));
			const float expected = (std::cos(1.0f) + 0.5f * std::sin(1.0f)) * std::exp(-0.5f);

			spring.updateForce(p, 0.5f);
			p.integrate(0.5f);

			EXPECT_TRUE(vec3Near(p.position(), ANCHOR + Vec3(expected, 0.0f, 0.0f)));
		}

		TEST(ParticleFakeSpring, MotionIgnoresMass)
		{
			ParticleFakeSpring spring(ANCHOR, 5.0f, 2.0f);
			Particle light = particleAt({3.0f, 0.0f, 0.0f});
			Particle heavy = particleAt({3.0f, 0.0f, 0.0f});
			light.setMass(0.5f);
			heavy.setMass(50.0f);

			for (int i = 0; i < 60; ++i) {
				spring.updateForce(light, DT);
				spring.updateForce(heavy, DT);
				light.integrate(DT);
				heavy.integrate(DT);
			}

			EXPECT_TRUE(vec3Near(light.position(), heavy.position(), 1e-3f));
		}

		TEST(ParticleFakeSpring, StiffSpringSettlesWhereHookeSpringExplodes)
		{
			// Semi-implicit Euler is stable up to k / m = 4 / dt^2 = 57600
			const float stiffness = 100000.0f;
			ParticleFakeSpring fake(ANCHOR, stiffness, 10.0f);
			ParticleAnchoredSpring hooke(ANCHOR, stiffness, 0.0f);
			Particle onFake = particleAt(ANCHOR + Vec3(1.0f, 0.0f, 0.0f));
			Particle onHooke = particleAt(ANCHOR + Vec3(1.0f, 0.0f, 0.0f));

			for (int i = 0; i < 10; ++i) {
				hooke.updateForce(onHooke, DT);
				onHooke.integrate(DT);
			}
			for (int i = 0; i < 120 * 5; ++i) {
				fake.updateForce(onFake, DT);
				onFake.integrate(DT);
			}

			EXPECT_GT((onHooke.position() - ANCHOR).magnitude(), 100.0f);
			EXPECT_TRUE(vec3Near(onFake.position(), ANCHOR, 1e-3f));
		}

		TEST(ParticleFakeSpring, SetAnchorMovesTheTarget)
		{
			const Vec3 newAnchor(-4.0f, 0.0f, 2.0f);
			ParticleFakeSpring spring(ANCHOR, 100.0f, 10.0f);
			Particle p = particleAt(ANCHOR);

			spring.setAnchor(newAnchor);
			for (int i = 0; i < 120 * 5; ++i) {
				spring.updateForce(p, DT);
				p.integrate(DT);
			}

			EXPECT_TRUE(vec3Near(spring.anchor(), newAnchor));
			EXPECT_TRUE(vec3Near(p.position(), newAnchor, 1e-3f));
		}

		TEST(ParticleFakeSpring, SkipsInfiniteMass)
		{
			ParticleFakeSpring spring(ANCHOR, 5.0f, 2.0f);
			Particle p = particleAt({3.0f, 0.0f, 0.0f});
			p.setInverseMass(0.0f);

			spring.updateForce(p, DT);

			EXPECT_TRUE(vec3Near(accumulatedForce(p), Vec3()));
		}

		TEST(ParticleFakeSpringDeathTest, InvalidParametersAreRejected)
		{
			EXPECT_DEBUG_DEATH(ParticleFakeSpring(ANCHOR, 0.0f, 0.0f), "spring constant must be positive");
			EXPECT_DEBUG_DEATH(ParticleFakeSpring(ANCHOR, 1.0f, -1.0f), "damping must not be negative");
			EXPECT_DEBUG_DEATH(ParticleFakeSpring(ANCHOR, 1.0f, 2.0f), "damping too high"); // Critical
			EXPECT_DEBUG_DEATH(ParticleFakeSpring(ANCHOR, 1.0f, 3.0f), "damping too high"); // Overdamped
		}

		TEST(ParticleFakeSpringDeathTest, NonPositiveStepIsRejected)
		{
			ParticleFakeSpring spring(ANCHOR, 5.0f, 2.0f);
			Particle p;

			EXPECT_DEBUG_DEATH(spring.updateForce(p, 0.0f), "dt must be greater than zero");
		}

	} // unnamed namespace

} // namespace newton::physics
