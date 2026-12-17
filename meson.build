project(
    'pxbase',
    'c',
    version: files('VERSION'),
    default_options: ['warning_level=3', 'c_std=c89', 'werror=true'],
    license_files: ['LICENSE'],
    license: 'BSD-3-Clause',
    meson_version: '>=1.12',
)

add_project_arguments('-D_XOPEN_SOURCE=700', language: 'c')
add_project_arguments('-D_DEFAULT_SOURCE', language: 'c')

progs = [
    'yes',
    'true',
    'pwd',
    'false',
    'basename',
    'dirname',
    'echo',
    'uname',
    'cat',
    'mkdir',
    'rm',
    'sleep',
    'tty',
    'rmdir',
    'touch',
    'test',
    'ls',
    'hostname',
    'sync',
    'env',
    'printenv',
    'logname',
    'nohup',
    'ln',
    'link',
    'unlink',
    'mktemp',
    'head',
    'whoami',
    'mkfifo',
    'tee',
    'chroot',
    'sha256',
]

include = include_directories('include')

subdir('src')

if get_option('doc').enabled()
    subdir('doc')

    install_data(
        'LICENSE',
        install_dir: get_option('datadir') / 'licenses' / 'pxbase',
    )

    install_data(
        'README.md',
        'CHANGELOG.md',
        install_dir: get_option('datadir') / 'doc' / 'pxbase',
    )
endif
