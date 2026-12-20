#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "$0")"

build_type="${BUILD_TYPE:-Release}"
build_dir="build/${build_type}"

cmake -S . -B "${build_dir}" -DCMAKE_BUILD_TYPE="${build_type}"
cmake --build "${build_dir}"
ctest --test-dir "${build_dir}" --output-on-failure
"./${build_dir}/cfr"
