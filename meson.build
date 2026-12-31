# Alternative Meson build of the portable CNOR projects.
#
# CMake stays the reference build of this repository: every project owns its
# CMake entry point, and nothing here replaces it. This file composes the same
# independent projects for a Meson toolchain, in the same dependency order,
# and it builds the same libraries and the same hosted tests.
#
# Internal CNOR projects live in components/. Configure from the repository
# root; external/ contains the LH submodule, built through its CMake files.
#
# The platform project is deliberately absent: it is the external hardware and
# boot composition, not a portable project.

project('cnor', 'c',
    version: '0.1.0',
    subproject_dir: 'external',
    default_options: [
        'c_std=c11',
        'c_ext=off',
        'warning_level=1',
    ],
)

# Dependency order of the portable projects. Meson evaluates variables where
# they are assigned, so a project may only use the projects before it.
cnor_project_order = ['common', 'core', 'fs', 'dev', 'runtime', 'sys']

# The projects each entry point imports, as declared by its own CMake file.
cnor_project_requires = {
    'common': [],
    'core': ['common'],
    'fs': ['common'],
    'dev': ['common', 'core'],
    'runtime': ['common', 'core', 'dev'],
    'sys': ['common', 'core', 'fs', 'dev', 'runtime'],
}

cnor_selected_projects = []
foreach cnor_requested : get_option('cnor_projects').split(',')
    cnor_project = cnor_requested.strip()
    if cnor_project == ''
        continue
    endif
    if not cnor_project_order.contains(cnor_project)
        error('Unknown CNOR project: ' + cnor_project)
    endif
    if not cnor_selected_projects.contains(cnor_project)
        cnor_selected_projects += cnor_project
    endif
endforeach
if cnor_selected_projects.length() == 0
    error('Select at least one CNOR project')
endif

foreach cnor_project : cnor_selected_projects
    foreach cnor_required : cnor_project_requires[cnor_project]
        if not cnor_selected_projects.contains(cnor_required)
            error('CNOR project ' + cnor_project
                + ' requires ' + cnor_required)
        endif
    endforeach
endforeach

# The portable parts are freestanding and strict ISO C11. The hosted test
# programs keep the ordinary warning set of the toolchain.
cnor_part_args = meson.get_compiler('c').get_supported_arguments([
    '-ffreestanding',
    '-Wall',
    '-Wextra',
    '-Wpedantic',
    '-Werror',
])

# LH has no Meson build of its own, so its CMake project is translated.
lh_options = import('cmake').subproject_options()
lh_options.add_cmake_defines({
    'LH_BUILD_TESTS': false,
    'LH_BUILD_BENCH': false,
    'LH_BUILD_DOCS': false,
    'LH_LIBRARY_OPTION_OS': false,
    'LH_LIBRARY_OPTION_OS_WINDOW': false,
    'LH_LIBRARY_OPTION_OS_WERROR': false,
    'LH_LIBRARY_OPTION_WEB': false,
    'LH_LIBRARY_OPTION_JS': false,
    'LH_LIBRARY_OPTION_COMPRESS': false,
    'LH_LIBRARY_OPTION_LTO': 'OFF',
    'LH_LIBRARY_OPTION_MEMORY_STD_BACKEND': 'OWN',
})
lh_dep = import('cmake').subproject('lh', options: lh_options).dependency('lh')
lh_dep = lh_dep.as_system('system')

foreach cnor_project : cnor_project_order
    if cnor_selected_projects.contains(cnor_project)
        subdir('components' / cnor_project)
    endif
endforeach
