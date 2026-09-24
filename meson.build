project(
    'cutil',
    'cpp',
    version: '0.0',
    default_options: ['warning_level=3', 'werror=false', 'cpp_std=c++23'],
)
add_project_arguments('-Wfatal-errors', language: 'cpp')

foreach name : [
    'charconv',
    'variant',
    'multi-event',
    'pair-table',
    'rcu',
    'argument-parser',
    'split',
    'random',
    'coroutine',
    'comptime-string',
    'span',
    'light-map',
    'make-array',
    'prependable-buffer',
]
    exe = executable(
        name + '-test',
        files('src/' + name + '-test.cpp'),
    )
    test(name, exe)
endforeach
