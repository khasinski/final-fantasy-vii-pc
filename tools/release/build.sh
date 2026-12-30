#!/usr/bin/env bash
set -euo pipefail
flags=()
if [[ "$TARGET" == windows-* ]]; then
  # The UCRT has _putenv_s in place of POSIX setenv.
  # Use a response file so cmd.exe and Ninja do not parse the expression.
  mkdir -p build
  printf '%s\n' '-D_FILE_OFFSET_BITS=64' '-Dsetenv(k,v,r)=((r)||!getenv(k)?_putenv_s(k,v):0)' > build/ucrt.rsp
  flags+=("-DCMAKE_C_FLAGS=@$(cygpath -m "$PWD/build/ucrt.rsp")")
else
  # Clang 18 groups discarded const qualifiers under incompatible pointer
  # types. Keep that specific diagnostic as a warning as on macOS.
  flags+=("-DCMAKE_C_COMPILER_LAUNCHER=$PWD/tools/release/linux-cc.sh")
fi
cmake -S . -B build/native -G Ninja -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++ \
  -DCMAKE_BUILD_TYPE=RelWithDebInfo -DCMAKE_EXE_LINKER_FLAGS=-fuse-ld=lld "${flags[@]}"
cmake --build build/native --parallel 4
ctest --test-dir build/native --output-on-failure --no-tests=error
python3 tools/release/package.py "$TARGET" "${VERSION#v}" build/native build/dist
