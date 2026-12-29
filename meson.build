project('langgraph_2026', 'c', version : '1.3.6', default_options : ['c_std=c11', 'warning_level=1'])

c = meson.get_compiler('c')
deps = [dependency('m')]

executable('langgraph_2026', 'bin/main.c', 'src/options.c', 'src/playlist.c', dependencies : deps, install : true)
