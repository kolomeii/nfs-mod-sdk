add_library(NFSMODSDK_UC08 STATIC
        src/ExecutableProfile.cpp
        src/Steam1001Runtime.cpp
        src/Input/GameDevice.cpp
        src/World/EncounterManager.cpp
        src/Race/MissionStatus.cpp
        src/Vehicle/NativeVehicle.cpp
        src/Frontend/Language.cpp
        src/Resource/NativeAttrib.cpp
        src/Career/NativeCars.cpp
        src/Frontend/NativeClasses.cpp
        src/Frontend/NativeMenu.cpp
        src/NativePatch.cpp
        src/Career/NativeProfile.cpp
)
add_library(NFSMODSDK::UC08 ALIAS NFSMODSDK_UC08)
target_include_directories(NFSMODSDK_UC08 PUBLIC include)
target_link_libraries(NFSMODSDK_UC08 PUBLIC NFSMODSDK_Core)
nfsmodsdk_configure_target(NFSMODSDK_UC08)
set_target_properties(NFSMODSDK_UC08 PROPERTIES CXX_EXTENSIONS NO)
nfsmodsdk_add_header_check(NFSMODSDK_UC08 "${CMAKE_CURRENT_SOURCE_DIR}/include")
