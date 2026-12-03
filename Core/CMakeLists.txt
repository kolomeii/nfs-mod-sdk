add_library(NFSMODSDK_Core STATIC
        src/CodePatch.cpp
        src/Diagnostics.cpp
        src/FileDigest.cpp
        src/GameMemory.cpp
)
add_library(NFSMODSDK::Core ALIAS NFSMODSDK_Core)
target_include_directories(NFSMODSDK_Core PUBLIC include)
target_compile_definitions(NFSMODSDK_Core PUBLIC WIN32_LEAN_AND_MEAN NOMINMAX)
target_link_libraries(NFSMODSDK_Core PRIVATE advapi32)
nfsmodsdk_configure_target(NFSMODSDK_Core)
nfsmodsdk_add_header_check(NFSMODSDK_Core "${CMAKE_CURRENT_SOURCE_DIR}/include")
