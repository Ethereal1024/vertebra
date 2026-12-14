#pragma once

namespace vtb
{
namespace ovrd_
{
struct OvrdFlag_
{
};
}  // namespace ovrd_
}  // namespace vtb

#define VTB_CAT_I(a, b) a##b
#define VTB_CAT(a, b) VTB_CAT_I(a, b)

#define VTB_UNPAREN(...) __VA_ARGS__

#define VTB_SECOND_ARG(arg1, arg2, ...) arg2

#define VTB_PROBE() ~, 1
#define VTB_IS_PROBE_I(...) VTB_SECOND_ARG(__VA_ARGS__, 0)
#define VTB_IS_PROBE(x) VTB_IS_PROBE_I(VTB_CAT(VTB_PROBE_, x))

#define EMPTY_FLAG_5CfC90_ EMPTY_FLAG_5CfC90_
#define VTB_PROBE_EMPTY_FLAG_5CfC90_ VTB_PROBE()
#define VTB_ARG_EMPTY_FLAG(...) VTB_SECOND_ARG(__VA_ARGS__, EMPTY_FLAG_5CfC90_)

#define VTB_IS_EMPTY_TUPLE_I(...) VTB_IS_PROBE(VTB_ARG_EMPTY_FLAG(__VA_ARGS__))
#define VTB_IS_EMPTY_TUPLE(tuple) VTB_IS_EMPTY_TUPLE_I tuple

#define VTB_MAKE_OVRD(                                                                          \
  target_name, template_arg_defs, template_args, result_type, input_arg_defs, input_args, func) \
  VTB_CAT(                                                                                      \
    VTB_MAKE_OVRD_DISPATCH_,                                                                    \
    VTB_CAT(VTB_IS_EMPTY_TUPLE(template_arg_defs), VTB_IS_EMPTY_TUPLE(input_arg_defs)))(        \
    target_name, template_arg_defs, template_args, result_type, input_arg_defs, input_args, func)

#define VTB_MAKE_OVRD_DISPATCH_00(                                                              \
  target_name, template_arg_defs, template_args, result_type, input_arg_defs, input_args, func) \
  VTB_MAKE_OVRD_TI(                                                                             \
    target_name, VTB_UNPAREN template_arg_defs, VTB_UNPAREN template_args, result_type,         \
    VTB_UNPAREN input_arg_defs, VTB_UNPAREN input_args, func)

#define VTB_MAKE_OVRD_DISPATCH_01(                                                              \
  target_name, template_arg_defs, template_args, result_type, input_arg_defs, input_args, func) \
  VTB_MAKE_OVRD_TX(                                                                             \
    target_name, VTB_UNPAREN template_arg_defs, VTB_UNPAREN template_args, result_type, func)

#define VTB_MAKE_OVRD_DISPATCH_10(                                                              \
  target_name, template_arg_defs, template_args, result_type, input_arg_defs, input_args, func) \
  VTB_MAKE_OVRD_XI(                                                                             \
    target_name, result_type, VTB_UNPAREN input_arg_defs, VTB_UNPAREN input_args, func)

#define VTB_MAKE_OVRD_DISPATCH_11(                                                              \
  target_name, template_arg_defs, template_args, result_type, input_arg_defs, input_args, func) \
  VTB_MAKE_OVRD_XX(target_name, result_type, func)

#define VTB_MAKE_OVRD_TI(                                                                       \
  target_name, template_arg_defs, template_args, result_type, input_arg_defs, input_args, func) \
  template <template_arg_defs, typename OVRD_FLAG>                                              \
  struct target_name##Org_                                                                      \
  {                                                                                             \
    static result_type target_name##_origin(input_arg_defs)                                     \
    {                                                                                           \
      return (func)<template_args>(input_args);                                                 \
    }                                                                                           \
  };                                                                                            \
                                                                                                \
  template <template_arg_defs, typename OVRD_FLAG>                                              \
  struct target_name##Ovrd_ : target_name##Org_<template_args, OVRD_FLAG>                       \
  {                                                                                             \
  };                                                                                            \
                                                                                                \
  template <template_arg_defs, typename OVRD_FLAG>                                              \
  result_type target_name##_select(input_arg_defs, const OVRD_FLAG & flag)                      \
  {                                                                                             \
    (void)flag;                                                                                 \
    return target_name##Ovrd_<template_args, OVRD_FLAG>::target_name##_origin(input_args);      \
  }                                                                                             \
                                                                                                \
  template <template_arg_defs>                                                                  \
  result_type target_name(input_arg_defs)                                                       \
  {                                                                                             \
    return target_name##_select<template_args>(input_args, vtb::ovrd_::OvrdFlag_{});            \
  }

#define VTB_MAKE_OVRD_XI(target_name, result_type, input_arg_defs, input_args, func)       \
  template <typename OVRD_FLAG>                                                            \
  struct target_name##Org_                                                                 \
  {                                                                                        \
    static result_type target_name##_origin(input_arg_defs) { return (func)(input_args); } \
  };                                                                                       \
                                                                                           \
  template <typename OVRD_FLAG>                                                            \
  struct target_name##Ovrd_ : target_name##Org_<OVRD_FLAG>                                 \
  {                                                                                        \
  };                                                                                       \
                                                                                           \
  template <typename OVRD_FLAG>                                                            \
  result_type target_name##_select(input_arg_defs, const OVRD_FLAG & flag)                 \
  {                                                                                        \
    (void)flag;                                                                            \
    return target_name##Ovrd_<OVRD_FLAG>::target_name##_origin(input_args);                \
  }                                                                                        \
                                                                                           \
  result_type target_name(input_arg_defs)                                                  \
  {                                                                                        \
    return target_name##_select(input_args, vtb::ovrd_::OvrdFlag_{});                      \
  }

#define VTB_MAKE_OVRD_TX(target_name, template_arg_defs, template_args, result_type, func) \
  template <template_arg_defs, typename OVRD_FLAG>                                         \
  struct target_name##Org_                                                                 \
  {                                                                                        \
    static result_type target_name##_origin() { return (func)<template_args>(); }          \
  };                                                                                       \
                                                                                           \
  template <template_arg_defs, typename OVRD_FLAG>                                         \
  struct target_name##Ovrd_ : target_name##Org_<template_args, OVRD_FLAG>                  \
  {                                                                                        \
  };                                                                                       \
                                                                                           \
  template <template_arg_defs, typename OVRD_FLAG>                                         \
  result_type target_name##_select(const OVRD_FLAG & flag)                                 \
  {                                                                                        \
    (void)flag;                                                                            \
    return target_name##Ovrd_<template_args, OVRD_FLAG>::target_name##_origin();           \
  }                                                                                        \
                                                                                           \
  template <template_arg_defs>                                                             \
  result_type target_name()                                                                \
  {                                                                                        \
    return target_name##_select<template_args>(vtb::ovrd_::OvrdFlag_{});                   \
  }

#define VTB_MAKE_OVRD_XX(target_name, result_type, func)           \
  template <typename OVRD_FLAG>                                    \
  struct target_name##Org_                                         \
  {                                                                \
    static result_type target_name##_origin() { return (func)(); } \
  };                                                               \
                                                                   \
  template <typename OVRD_FLAG>                                    \
  struct target_name##Ovrd_ : target_name##Org_<OVRD_FLAG>         \
  {                                                                \
  };                                                               \
                                                                   \
  template <typename OVRD_FLAG>                                    \
  result_type target_name##_select(const OVRD_FLAG & flag)         \
  {                                                                \
    (void)flag;                                                    \
    return target_name##Ovrd_<OVRD_FLAG>::target_name##_origin();  \
  }                                                                \
                                                                   \
  result_type target_name() { return target_name##_select(vtb::ovrd_::OvrdFlag_{}); }
