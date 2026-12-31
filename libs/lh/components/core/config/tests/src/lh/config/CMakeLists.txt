lh_part(lh_config_freestanding freestanding.c)
target_link_libraries(lh_config_freestanding PRIVATE lh_config)
if(MSVC)
    target_compile_options(lh_config_freestanding PRIVATE /X)
elseif(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(lh_config_freestanding PRIVATE -nostdinc)
endif()

add_executable(lh_config_tests test.c)
target_link_libraries(lh_config_tests PRIVATE lh_config)
add_test(NAME config.standard COMMAND lh_config_tests)

add_executable(lh_config_override_tests override.c)
target_link_libraries(lh_config_override_tests PRIVATE lh_config)
target_compile_definitions(lh_config_override_tests PRIVATE LH_CONFIG_C_STANDARD=999999L)
add_test(NAME config.override COMMAND lh_config_override_tests)

lh_reject_definition(LH_CONFIG_OLD_STANDARD lh_config "LH_CONFIG_C_STANDARD" "199409L" "lh/config.h")
