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

#define VTB_TEMPLATE_ARG_DEFS(...) __VA_ARGS__
#define VTB_TEMPLATE_ARGS(...) __VA_ARGS__
#define VTB_INPUT_ARG_DEFS(...) __VA_ARGS__
#define VTB_INPUT_ARGS(...) __VA_ARGS__

#define VTB_MAKE_OVRD(                                                                          \
  target_name, template_arg_defs, template_args, result_type, input_arg_defs, input_args, func) \
  template <template_arg_defs, typename OVRD_FLAG>                                              \
  struct target_name##Org_                                                                      \
  {                                                                                             \
    static result_type target_name##_origin(input_arg_defs) { return (func)(input_args); }      \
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