# Alternative Meson build of the portable CNOR projects.
#
# CMake stays the reference build of this repository: every project owns its
# CMake entry point, and nothing here replaces it. This file composes the same
# independent projects for a Meson toolchain, in the same dependency order,
# and it builds the same libraries and the same hosted tests.
#
# Internal CNOR projects live in subprojects/. Reserve a separate directory
# for external Meson wrap dependencies, rather than treating CNOR itself as
# a wrapped dependency. Configure from the repository root.
#
# The platform project is deliberately absent: it is the external hardware and
# boot composition, not a portable project.

project('cnor', 'c',
    version: '0.1.0',
    subproject_dir: 'external',
    default_options: [
        'c_std=c99',
        'c_ext=off',
        'warning_level=1',
    ],
)

# Dependency order of the portable projects. Meson evaluates variables where
# they are assigned, so a project may only use the projects before it.
cnor_project_order = ['foundation', 'core', 'fs', 'device', 'runtime', 'system']

# The projects each entry point imports, as declared by its own CMake file.
cnor_project_requires = {
    'foundation': [],
    'core': ['foundation'],
    'fs': ['foundation'],
    'device': ['foundation', 'core'],
    'runtime': ['foundation', 'core', 'device'],
    'system': ['foundation', 'core', 'fs', 'device', 'runtime'],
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

# The portable parts are freestanding and strict ISO C99. The hosted test
# programs keep the ordinary warning set of the toolchain.
cnor_part_args = meson.get_compiler('c').get_supported_arguments([
    '-ffreestanding',
    '-Wall',
    '-Wextra',
    '-Wpedantic',
    '-Werror',
])

foreach cnor_project : cnor_project_order
    if cnor_selected_projects.contains(cnor_project)
        subdir('subprojects' / cnor_project)
    endif
endforeach
