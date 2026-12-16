add_library(newton_physics STATIC
    src/particle/forces/ParticleAnchoredSpring.cpp
    src/particle/forces/ParticleBungee.cpp
    src/particle/forces/ParticleBuoyancy.cpp
    src/particle/forces/ParticleDrag.cpp
    src/particle/forces/ParticleFakeSpring.cpp
    src/particle/forces/ParticleForceRegistry.cpp
    src/particle/forces/ParticleGravity.cpp
    src/particle/forces/ParticleSpring.cpp
    src/particle/Particle.cpp
)

set_project_warnings(newton_physics)

target_include_directories(newton_physics
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(newton_physics
    PUBLIC
        newton_math
)
