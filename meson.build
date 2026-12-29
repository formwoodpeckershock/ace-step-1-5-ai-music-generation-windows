project('ace_step_1_5', 'c', version : '1.5', default_options : ['c_std=c11', 'warning_level=1'])

c = meson.get_compiler('c')
deps = [dependency('m')]

executable('ace_step_1_5', 'bin/main.c', 'src/input.c', 'src/events.c', dependencies : deps, install : true)
