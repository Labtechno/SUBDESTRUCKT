#pragma once

// Every native suite uses assert(): compiling it out must be a build failure.
#ifdef NDEBUG
#error TENSOR_NATIVE_TESTS_REQUIRE_ASSERTIONS
#endif
#include <cassert>
