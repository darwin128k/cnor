# Optional build of the LH submodule beside the current libs/lh projects.
# No CNOR project links it yet. See docs/decisions/0107-lh-submodule-c11.md.
option(CNOR_BUILD_LH_SUBMODULE "Build the external/lh submodule for the selected target" OFF)

function(cnor_add_lh_submodule)
    set(root "${CNOR_REPO_ROOT}/external/lh")
    if(NOT EXISTS "${root}/CMakeLists.txt")
        message(FATAL_ERROR "Run git submodule update --init external/lh")
    endif()
    if(CMAKE_VERSION VERSION_LESS 3.13)
        message(FATAL_ERROR "The LH submodule requires CMake 3.13 or later")
    endif()

    # The kernel owns the operating-system layer, tests and documentation.
    foreach(name LH_BUILD_TESTS LH_BUILD_BENCH LH_BUILD_DOCS LH_LIBRARY_OPTION_OS
            LH_LIBRARY_OPTION_OS_WINDOW LH_LIBRARY_OPTION_OS_WERROR)
        set(${name} OFF)
    endforeach()
    # String options are cache entries, which would discard normal variables.
    set(LH_LIBRARY_OPTION_LTO OFF CACHE STRING "Release LTO of the LH submodule")

    set(flags)
    if(CNOR_BUILD_X86_MULTIBOOT)
        set(flags ${CNOR_X86_C_FLAGS})
        # The host processor name would export SSE flags to every consumer,
        # and the SIMD probes do not see the native target flags.
        set(CMAKE_SYSTEM_PROCESSOR none)
        foreach(tier SSE2 SSSE3 AVX2 AESNI)
            set(LH_SIMD_HAVE_${tier} OFF)
        endforeach()
    elseif(CNOR_BUILD_ARM_VERSATILE OR CNOR_BUILD_ARM_DB2010 OR CNOR_BUILD_ARM_VERSATILE_XIP)
        set(flags ${CNOR_ARM_C_FLAGS})
    endif()
    if(flags)
        set(LH_POSITION_INDEPENDENT_CODE OFF)
        set(LH_LIBRARY_OPTION_THREAD_LOCAL OFF)
        set(LH_LIBRARY_OPTION_ATOMIC CRITICAL CACHE STRING "LH atomics without an operating system")
        set(LH_LIBRARY_OPTION_REAL NONE CACHE STRING "LH real type without floating point")
        set(LH_LIBRARY_OPTION_MEMORY_STD_BACKEND OWN CACHE STRING "LH memory without a C library")
    endif()

    add_subdirectory("${root}" "${CMAKE_BINARY_DIR}/external/lh")
    target_compile_options(lh PRIVATE ${flags})
endfunction()

if(CNOR_BUILD_LH_SUBMODULE)
    cnor_add_lh_submodule()
endif()
