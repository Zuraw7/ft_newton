#ifndef NEWTON_TESTS_HELPERS_VEC3ASSERTIONS_HPP
#define NEWTON_TESTS_HELPERS_VEC3ASSERTIONS_HPP

#include <cmath>
#include <iomanip>
#include <sstream>
#include <string>

#include <gtest/gtest.h>

#include "newton/math/Vec3.hpp"

namespace newton::test
{
	inline std::string toString(const math::Vec3 &vec)
	{
		std::ostringstream oss;
		oss << std::setprecision(9);
		oss << "(" << vec.x << ", " << vec.y << ", " << vec.z << ")";
		return oss.str();
	}

	/**
	 * @brief Compares components exactly, without a tolerance.
	 */
	inline testing::AssertionResult vec3Eq(const math::Vec3 &actual, const math::Vec3 &expected)
	{
		if (actual.x == expected.x && actual.y == expected.y && actual.z == expected.z)
			return testing::AssertionSuccess();

		return testing::AssertionFailure() << "Expected " << toString(expected) << "\nGot " << toString(actual);
	}

	/**
	 * @brief Compares components with an absolute tolerance @p eps. NaN never matches.
	 */
	inline testing::AssertionResult vec3Near(const math::Vec3 &actual, const math::Vec3 &expected, float eps = 1e-5f)
	{
		if (std::abs(actual.x - expected.x) <= eps && std::abs(actual.y - expected.y) <= eps &&
		    std::abs(actual.z - expected.z) <= eps)
			return testing::AssertionSuccess();

		return testing::AssertionFailure()
		       << "Expected " << toString(expected) << "\nGot " << toString(actual) << "\n(eps " << eps << ")";
	}

} // namespace newton::test

#endif // NEWTON_TESTS_HELPERS_VEC3ASSERTIONS_HPP
