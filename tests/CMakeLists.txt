include(GoogleTest)

add_executable(newton_tests
    math/Vec3Test.cpp
    physics/particle/forces/ParticleAnchoredSpringTest.cpp
    physics/particle/forces/ParticleBungeeTest.cpp
    physics/particle/forces/ParticleBuoyancyTest.cpp
    physics/particle/forces/ParticleDragTest.cpp
    physics/particle/forces/ParticleFakeSpringTest.cpp
    physics/particle/forces/ParticleGravityTest.cpp
    physics/particle/forces/ParticleSpringTest.cpp
    physics/particle/forces/ParticleForceRegistryTest.cpp
    physics/particle/ParticleTest.cpp
)

set_project_warnings(newton_tests)

target_include_directories(newton_tests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(newton_tests PRIVATE
    newton_math
    newton_physics
    GTest::gtest_main
)

# Registers every TEST() as a separate ctest test
gtest_discover_tests(newton_tests)
