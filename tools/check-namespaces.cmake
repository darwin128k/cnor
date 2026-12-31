cmake_minimum_required(VERSION 3.10)

get_filename_component(root "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE)
set(parts foundation core fs device runtime system platform)
set(organization components)
foreach(part IN LISTS parts)
    set(project "components/${part}")
    list(APPEND organization "${project}")
    foreach(dir include src tests tests/src adapters targets tests/src/adapters)
        if(IS_DIRECTORY "${root}/${project}/${dir}")
            list(APPEND organization "${project}/${dir}")
        endif()
    endforeach()
endforeach()
list(APPEND organization
    components/fs/adapters/storage
    components/fs/tests/src/adapters/storage
    components/fs/tests/src/cnor/storage
    components/platform/adapters/boot
    components/platform/adapters/description
    components/platform/adapters/hardware
    components/platform/targets/arm/db2010/storage
    components/platform/tests/src/adapters/boot
    components/platform/tests/src/adapters/description
    components/platform/tests/src/adapters/hardware
    components/runtime/adapters/crypto
    components/runtime/tests/src/adapters/crypto)
foreach(dir IN LISTS organization)
    if(IS_DIRECTORY "${root}/${dir}" AND NOT EXISTS "${root}/${dir}/.namespace-ignore")
        message(FATAL_ERROR "Missing organizational namespace marker: ${dir}")
    endif()
endforeach()

# Keep all markers empty, including any organizational directories added later.
file(GLOB_RECURSE markers LIST_DIRECTORIES false
    "${root}/components/.namespace-ignore")
foreach(marker IN LISTS markers)
    file(READ "${marker}" content LIMIT 1 HEX)
    if(NOT content STREQUAL "")
        message(FATAL_ERROR "Namespace marker is not empty: ${marker}")
    endif()
    if(marker MATCHES "/cnor/\\.namespace-ignore$")
        message(FATAL_ERROR "The logical cnor namespace must not be excluded: ${marker}")
    endif()
endforeach()
list(LENGTH markers count)
message(STATUS "CNOR namespace markers checked: ${count}")
