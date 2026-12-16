#include <gtest/gtest.h>

#include "helpers/ParticleHelpers.hpp"
#include "helpers/Vec3Assertions.hpp"
#include "newton/math/Vec3.hpp"
#include "newton/physics/particle/Particle.hpp"
#include "newton/physics/particle/forces/ParticleForceGenerator.hpp"
#include "newton/physics/particle/forces/ParticleForceRegistry.hpp"

namespace newton::physics
{
	namespace
	{
		using math::Vec3;
		using test::accumulatedForce;
		using test::vec3Near;

		const float DT = 1.0f / 120.0f;

		/**
		 * Adds the same force every time, so the tests depend only on the registry.
		 */
		class ConstantForce : public ParticleForceGenerator
		{
			public:
				explicit ConstantForce(const Vec3 &force)
					: m_force(force)
				{}

				float lastDt() const
				{
					return m_lastDt;
				}

				void updateForce(Particle &particle, float dt) override
				{
					particle.addForce(m_force);
					m_lastDt = dt;
				}

			private:
				Vec3 m_force;
				float m_lastDt = 0.0f;
		};

		TEST(ParticleForceRegistry, EmptyRegistryDoesNothing)
		{
			ParticleForceRegistry registry;

			registry.updateForces(DT);
			registry.clear();
		}

		TEST(ParticleForceRegistry, AddedGeneratorActsOnParticle)
		{
			ParticleForceRegistry registry;
			ConstantForce force({1.0f, 2.0f, 3.0f});
			Particle p;

			registry.add(p, force);
			EXPECT_TRUE(vec3Near(accumulatedForce(p), Vec3())); // Nothing happens before updateForces()

			registry.updateForces(DT);
			EXPECT_TRUE(vec3Near(accumulatedForce(p), {1.0f, 2.0f, 3.0f}));
		}

		TEST(ParticleForceRegistry, PassesStepDuration)
		{
			ParticleForceRegistry registry;
			ConstantForce force({1.0f, 0.0f, 0.0f});
			Particle p;
			registry.add(p, force);

			registry.updateForces(0.25f);

			EXPECT_FLOAT_EQ(force.lastDt(), 0.25f);
		}

		TEST(ParticleForceRegistry, ManyGeneratorsOnOneParticleAddUp)
		{
			ParticleForceRegistry registry;
			ConstantForce forceX({1.0f, 0.0f, 0.0f});
			ConstantForce forceY({0.0f, 2.0f, 0.0f});
			Particle p;
			registry.add(p, forceX);
			registry.add(p, forceY);

			registry.updateForces(DT);

			EXPECT_TRUE(vec3Near(accumulatedForce(p), {1.0f, 2.0f, 0.0f}));
		}

		TEST(ParticleForceRegistry, OneGeneratorActsOnManyParticles)
		{
			ParticleForceRegistry registry;
			ConstantForce force({1.0f, 0.0f, 0.0f});
			Particle a;
			Particle b;
			Particle unregistered;
			registry.add(a, force);
			registry.add(b, force);

			registry.updateForces(DT);

			EXPECT_TRUE(vec3Near(accumulatedForce(a), {1.0f, 0.0f, 0.0f}));
			EXPECT_TRUE(vec3Near(accumulatedForce(b), {1.0f, 0.0f, 0.0f}));
			EXPECT_TRUE(vec3Near(accumulatedForce(unregistered), Vec3()));
		}

		TEST(ParticleForceRegistry, RemoveDropsOnlyTheGivenPair)
		{
			ParticleForceRegistry registry;
			ConstantForce forceX({1.0f, 0.0f, 0.0f});
			ConstantForce forceY({0.0f, 2.0f, 0.0f});
			Particle a;
			Particle b;
			registry.add(a, forceX);
			registry.add(a, forceY);
			registry.add(b, forceX);

			registry.remove(a, forceX);
			registry.updateForces(DT);

			EXPECT_TRUE(vec3Near(accumulatedForce(a), {0.0f, 2.0f, 0.0f}));
			EXPECT_TRUE(vec3Near(accumulatedForce(b), {1.0f, 0.0f, 0.0f}));
		}

		TEST(ParticleForceRegistry, RemovingUnregisteredPairDoesNothing)
		{
			ParticleForceRegistry registry;
			ConstantForce forceX({1.0f, 0.0f, 0.0f});
			ConstantForce forceY({0.0f, 2.0f, 0.0f});
			Particle a;
			Particle b;
			registry.remove(a, forceX); // Empty registry
			registry.add(a, forceX);

			registry.remove(a, forceY);
			registry.remove(b, forceX);
			registry.updateForces(DT);

			EXPECT_TRUE(vec3Near(accumulatedForce(a), {1.0f, 0.0f, 0.0f}));
		}

		TEST(ParticleForceRegistry, RemovedPairCanBeAddedAgain)
		{
			ParticleForceRegistry registry;
			ConstantForce force({1.0f, 0.0f, 0.0f});
			Particle p;
			registry.add(p, force);
			registry.remove(p, force);

			registry.add(p, force);
			registry.updateForces(DT);

			EXPECT_TRUE(vec3Near(accumulatedForce(p), {1.0f, 0.0f, 0.0f}));
		}

		TEST(ParticleForceRegistry, ClearRemovesAllRegistrations)
		{
			ParticleForceRegistry registry;
			ConstantForce force({1.0f, 0.0f, 0.0f});
			Particle a;
			Particle b;
			registry.add(a, force);
			registry.add(b, force);

			registry.clear();
			registry.updateForces(DT);

			EXPECT_TRUE(vec3Near(accumulatedForce(a), Vec3()));
			EXPECT_TRUE(vec3Near(accumulatedForce(b), Vec3()));
		}

		TEST(ParticleForceRegistryDeathTest, DuplicatePairIsRejected)
		{
			ParticleForceRegistry registry;
			ConstantForce force({1.0f, 0.0f, 0.0f});
			Particle p;
			registry.add(p, force);

			EXPECT_DEBUG_DEATH(registry.add(p, force), "pair is already registered");
			registry.updateForces(DT);

			EXPECT_TRUE(vec3Near(accumulatedForce(p), {1.0f, 0.0f, 0.0f})); // Applied once, not twice
		}

	} // unnamed namespace

} // namespace newton::physics
