#pragma once

#define VTB_CAT_I(a, b) a##b
#define VTB_CAT(a, b) VTB_CAT_I(a, b)

#define VTB_UNPAREN(...) __VA_ARGS__

#define VTB_ARG_1(arg, ...) arg
#define VTB_ARG_2(arg, ...) VTB_ARG_1(__VA_ARGS__)
#define VTB_ARG_3(arg, ...) VTB_ARG_2(__VA_ARGS__)
#define VTB_ARG_4(arg, ...) VTB_ARG_3(__VA_ARGS__)
#define VTB_ARG_5(arg, ...) VTB_ARG_4(__VA_ARGS__)
#define VTB_ARG_6(arg, ...) VTB_ARG_5(__VA_ARGS__)
#define VTB_ARG_7(arg, ...) VTB_ARG_6(__VA_ARGS__)
#define VTB_ARG_8(arg, ...) VTB_ARG_7(__VA_ARGS__)
#define VTB_ARG_9(arg, ...) VTB_ARG_8(__VA_ARGS__)
#define VTB_ARG_10(arg, ...) VTB_ARG_9(__VA_ARGS__)
#define VTB_ARG_11(arg, ...) VTB_ARG_10(__VA_ARGS__)
#define VTB_ARG_12(arg, ...) VTB_ARG_11(__VA_ARGS__)
#define VTB_ARG_13(arg, ...) VTB_ARG_12(__VA_ARGS__)
#define VTB_ARG_14(arg, ...) VTB_ARG_13(__VA_ARGS__)
#define VTB_ARG_15(arg, ...) VTB_ARG_14(__VA_ARGS__)
#define VTB_ARG_16(arg, ...) VTB_ARG_15(__VA_ARGS__)

#define VTB_PROBE() ~, 1
#define I_VTB_IS_PROBE(...) VTB_ARG_2(__VA_ARGS__, 0)
#define VTB_IS_PROBE(x) I_VTB_IS_PROBE(VTB_CAT(I_VTB_PROBE_, x))

#define EMPTY_FLAG_5CfC90_ EMPTY_FLAG_5CfC90_
#define I_VTB_PROBE_EMPTY_FLAG_5CfC90_ VTB_PROBE()
#define VTB_ARG_EMPTY_FLAG(...) VTB_ARG_1(__VA_ARGS__ EMPTY_FLAG_5CfC90_, ~)

#define I_VTB_IS_EMPTY_TUPLE(...) VTB_IS_PROBE(VTB_ARG_EMPTY_FLAG(__VA_ARGS__))
#define VTB_IS_EMPTY_TUPLE(tuple) I_VTB_IS_EMPTY_TUPLE tuple

#define VTB_WEAK __attribute__((weak))
#define VTB_PACK struct __attribute__((pack))

namespace vtb
{

}