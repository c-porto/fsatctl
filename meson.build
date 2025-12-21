project(
  'fsatctl',
  'cpp',
  version: '0.2.10',
  default_options: [
    'warning_level=3',
    'cpp_std=c++20',
    'optimization=3',
    'buildtype=release',
  ],
)

fsatctl_deps = []
fsatctl_srcs = []

fsatctl_inc = include_directories('include')

libiio = dependency('libiio')

zmq = dependency('libzmq')

nlohmann_json = dependency('nlohmann_json')

fsatutils = dependency('fsatutils')

fsatctl_deps += libiio
fsatctl_deps += zmq
fsatctl_deps += nlohmann_json
fsatctl_deps += fsatutils

subdir('src')

c_args = [
  '-Wno-unused-parameter',
  '-Wno-unused-value',
  '-Wno-missing-field-initializers',
  '-Wno-narrowing',
  '-Wno-pointer-arith',
  '-Wshadow',
  '-Wcast-align',
  '-Wwrite-strings',
]


add_project_arguments(
  [
    '-Wno-unused-parameter',
    '-Wno-unused-value',
    '-Wno-missing-field-initializers',
    '-Wno-narrowing',
    '-Wno-pointer-arith',
  ],
  language: 'cpp',
)

py = find_program('python3')

version_header_path = meson.current_build_dir() / 'version.hpp'

version_hpp = custom_target(
  'version_hpp',
  output: 'version.hpp',
  input: 'scripts/gen_versioning.py',
  command: [
    py,
    '@INPUT@',
    version_header_path,
    meson.project_version(),
  ],
  build_by_default: true,
)

bin = executable(
  meson.project_name(),
  sources: [fsatctl_srcs, version_hpp],
  include_directories: fsatctl_inc,
  dependencies: fsatctl_deps,
  c_args: c_args,
  install: true,
)
