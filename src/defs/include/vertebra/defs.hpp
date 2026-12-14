#pragma once

namespace vtb
{

}

#define VTB_CAT_I(a, b) a##b
#define VTB_CAT(a, b) VTB_CAT_I(a, b)

#define VTB_UNPAREN(...) __VA_ARGS__

#define VTB_ARG_1(arg1, ...) arg1
#define VTB_ARG_2(arg1, arg2, ...) arg2

#define VTB_PROBE() ~, 1
#define I_VTB_IS_PROBE(...) VTB_ARG_2(__VA_ARGS__, 0)
#define VTB_IS_PROBE(x) I_VTB_IS_PROBE(VTB_CAT(I_VTB_PROBE_, x))

#define EMPTY_FLAG_5CfC90_ EMPTY_FLAG_5CfC90_
#define I_VTB_PROBE_EMPTY_FLAG_5CfC90_ VTB_PROBE()
#define VTB_ARG_EMPTY_FLAG(...) VTB_ARG_1(__VA_ARGS__ EMPTY_FLAG_5CfC90_, ~)

#define I_VTB_IS_EMPTY_TUPLE(...) VTB_IS_PROBE(VTB_ARG_EMPTY_FLAG(__VA_ARGS__))
#define VTB_IS_EMPTY_TUPLE(tuple) I_VTB_IS_EMPTY_TUPLE tuple

#define VTB_WEAK __attribute__((weak))