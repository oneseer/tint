set -e # Fail on any error.

. ~/src/chromium/setup_env.sh

pushd build
    ninja
popd

./build/tint_unittests --gtest_brief

autoninja -C out/Debug

./tools/lint
