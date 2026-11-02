add_library(NFSMODSDK_MW05 STATIC
        src/CarSfx.cpp
        src/SimulationClock.cpp
)
add_library(NFSMODSDK::MW05 ALIAS NFSMODSDK_MW05)
target_include_directories(NFSMODSDK_MW05 PUBLIC include)
target_link_libraries(NFSMODSDK_MW05 PUBLIC NFSMODSDK_Core)
nfsmodsdk_configure_target(NFSMODSDK_MW05)
nfsmodsdk_add_header_check(NFSMODSDK_MW05 "${CMAKE_CURRENT_SOURCE_DIR}/include")
