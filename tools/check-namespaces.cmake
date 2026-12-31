cmake_minimum_required(VERSION 3.13)

get_filename_component(root "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE)
set(parts common core fs dev runtime sys platform)
set(organization components)
foreach(part IN LISTS parts)
    set(project "components/${part}")
    # Migrated component identities participate in the namespace.
    if(NOT part STREQUAL "fs" AND NOT part STREQUAL "dev" AND NOT part STREQUAL "sys")
        list(APPEND organization "${project}")
    endif()
    foreach(dir include src tests tests/src adapters targets tests/src/adapters)
        if(IS_DIRECTORY "${root}/${project}/${dir}")
            list(APPEND organization "${project}/${dir}")
        endif()
    endforeach()
endforeach()
list(APPEND organization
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
# FS is the first component whose identity is an actual namespace.
if(EXISTS "${root}/components/fs/.namespace-ignore")
    message(FATAL_ERROR "The fs component identity must participate in its namespace")
endif()
file(GLOB_RECURSE fs_public RELATIVE "${root}/components/fs/include/cnor"
    "${root}/components/fs/include/cnor/*.h")
foreach(header IN LISTS fs_public)
    if(NOT header STREQUAL "fs.h" AND NOT header MATCHES "^fs/")
        message(FATAL_ERROR "FS public header has escaped cnor/fs: ${header}")
    endif()
endforeach()
file(GLOB_RECURSE fs_files LIST_DIRECTORIES false
    "${root}/components/fs/*.c" "${root}/components/fs/*.h"
    "${root}/components/fs/*.cmake" "${root}/components/fs/CMakeLists.txt"
    "${root}/components/fs/meson.build")
foreach(source IN LISTS fs_files)
    file(READ "${source}" content)
    string(TOLOWER "${content}" content)
    if(content MATCHES "(^|[^a-z0-9_])cnor_(block|vfs|ramdisk|extent|ext2|fat16|fat32|fat|gpt|mbr|mstick)(_|[^a-z0-9_]|$)")
        message(FATAL_ERROR "FS identifier lacks the component namespace: ${source}")
    endif()
endforeach()

# Device mechanisms now have the dev component identity and namespace.
if(EXISTS "${root}/components/dev/.namespace-ignore")
    message(FATAL_ERROR "The dev component identity must participate in its namespace")
endif()
file(GLOB_RECURSE dev_public RELATIVE "${root}/components/dev/include/cnor"
    "${root}/components/dev/include/cnor/*.h")
foreach(header IN LISTS dev_public)
    if(NOT header STREQUAL "dev.h" AND NOT header MATCHES "^dev/")
        message(FATAL_ERROR "DEV public header has escaped cnor/dev: ${header}")
    endif()
endforeach()
file(GLOB_RECURSE dev_files LIST_DIRECTORIES false
    "${root}/components/dev/*.c" "${root}/components/dev/*.h"
    "${root}/components/dev/*.cmake" "${root}/components/dev/CMakeLists.txt"
    "${root}/components/dev/meson.build")
foreach(source IN LISTS dev_files)
    file(READ "${source}" content)
    string(TOLOWER "${content}" content)
    if(content MATCHES "(^|[^a-z0-9_])cnor_(device|resource|driver|binding|display|input|key|flash_nor|xip|user_device|user_input|user_fill)(_|[^a-z0-9_]|$)")
        message(FATAL_ERROR "DEV identifier lacks the component namespace: ${source}")
    endif()
endforeach()

# System's file-backed bridges are sys contracts, not part of core or runtime.
if(EXISTS "${root}/components/sys/.namespace-ignore")
    message(FATAL_ERROR "The sys component identity must participate in its namespace")
endif()
file(GLOB_RECURSE sys_public RELATIVE "${root}/components/sys/include/cnor"
    "${root}/components/sys/include/cnor/*.h")
foreach(header IN LISTS sys_public)
    if(NOT header MATCHES "^sys/")
        message(FATAL_ERROR "SYS public header has escaped cnor/sys: ${header}")
    endif()
endforeach()
file(GLOB_RECURSE sys_files LIST_DIRECTORIES false
    "${root}/components/sys/*.c" "${root}/components/sys/*.h"
    "${root}/components/sys/*.cmake" "${root}/components/sys/CMakeLists.txt"
    "${root}/components/sys/meson.build")
foreach(source IN LISTS sys_files)
    file(READ "${source}" content)
    string(TOLOWER "${content}" content)
    if(content MATCHES "(^|[^a-z0-9_])cnor_(device_catalog_(file|tests)|module_image_(file|read_file|load_file|load_signed_file|signed_file)|module_runtime_tests|process_load_(file|elf_file|tests)|user_file|system)(_|[^a-z0-9_]|$)")
        message(FATAL_ERROR "SYS identifier lacks the component namespace: ${source}")
    endif()
endforeach()
list(LENGTH markers count)
message(STATUS "CNOR namespace markers checked: ${count}")
