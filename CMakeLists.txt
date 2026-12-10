cmake_minimum_required(VERSION 3.16)
project(fih VERSION 3.2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(fih INTERFACE)
add_library(fih::fih ALIAS fih)

target_include_directories(fih INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
    $<INSTALL_INTERFACE:include>
)
target_compile_features(fih INTERFACE cxx_std_17)

option(FIH_BUILD_TESTS "Build tests" OFF)
option(FIH_INSTALL     "Generate install/export rules" OFF)

if (FIH_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

if (FIH_INSTALL)
    include(GNUInstallDirs)
    include(CMakePackageConfigHelpers)

    install(TARGETS fih EXPORT fihTargets)

    install(DIRECTORY src/
        DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
        FILES_MATCHING PATTERN "*.h" PATTERN "*.hpp"
    )

    install(EXPORT fihTargets
        NAMESPACE fih::
        FILE fihTargets.cmake
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/fih
    )

    set(FIH_VERSION_COMPATIBILITY "SameMinorVersion" CACHE STRING
        "Compatibility mode for fihConfigVersion.cmake \
(AnyNewerVersion | SameMajorVersion | SameMinorVersion | ExactVersion)")
    set_property(CACHE FIH_VERSION_COMPATIBILITY PROPERTY STRINGS
        AnyNewerVersion SameMajorVersion SameMinorVersion ExactVersion)

    write_basic_package_version_file(
        "${CMAKE_CURRENT_BINARY_DIR}/fihConfigVersion.cmake"
        VERSION ${PROJECT_VERSION}
        COMPATIBILITY ${FIH_VERSION_COMPATIBILITY}
    )

    configure_package_config_file(
        "${CMAKE_CURRENT_SOURCE_DIR}/cmake/fihConfig.cmake.in"
        "${CMAKE_CURRENT_BINARY_DIR}/fihConfig.cmake"
        INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/fih
    )

    install(FILES
        "${CMAKE_CURRENT_BINARY_DIR}/fihConfig.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/fihConfigVersion.cmake"
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/fih
    )

    install(FILES
        "${CMAKE_CURRENT_SOURCE_DIR}/README.md"
        "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE"
        DESTINATION ${CMAKE_INSTALL_DATADIR}/doc/fih
        OPTIONAL
    )
endif()
