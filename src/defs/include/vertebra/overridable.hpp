#pragma once

#include "vertebra/defs.hpp"

namespace vtb
{
namespace ovrd_
{
struct OvrdFlag_
{
};
}  // namespace ovrd_
}  // namespace vtb

#define VTB_MAKE_BASIC(                                                                     \
  target_name, template_arg_defs, template_args, result_type, input_arg_defs, input_args,   \
  impl_func)                                                                                \
  VTB_CAT(                                                                                  \
    VTB_MAKE_BASIC_DISPATCH_,                                                               \
    VTB_CAT(VTB_IS_EMPTY_TUPLE(template_arg_defs), VTB_IS_EMPTY_TUPLE(input_arg_defs)))(    \
    target_name, template_arg_defs, template_args, result_type, input_arg_defs, input_args, \
    impl_func)

#define VTB_MAKE_BASIC_DISPATCH_00(                                                         \
  target_name, template_arg_defs, template_args, result_type, input_arg_defs, input_args,   \
  impl_func)                                                                                \
  VTB_MAKE_BASIC_TI(                                                                        \
    target_name, template_arg_defs, template_args, result_type, input_arg_defs, input_args, \
    impl_func)

#define VTB_MAKE_BASIC_DISPATCH_01(                                                       \
  target_name, template_arg_defs, template_args, result_type, input_arg_defs, input_args, \
  impl_func)                                                                              \
  VTB_MAKE_BASIC_TX(target_name, template_arg_defs, template_args, result_type, impl_func)

#define VTB_MAKE_BASIC_DISPATCH_10(                                                       \
  target_name, template_arg_defs, template_args, result_type, input_arg_defs, input_args, \
  impl_func)                                                                              \
  VTB_MAKE_BASIC_XI(target_name, result_type, input_arg_defs, input_args, impl_func)

#define VTB_MAKE_BASIC_DISPATCH_11(                                                       \
  target_name, template_arg_defs, template_args, result_type, input_arg_defs, input_args, \
  impl_func)                                                                              \
  VTB_MAKE_BASIC_XX(target_name, result_type, impl_func)

#define VTB_MAKE_OVRD(                                                                             \
  target_name, template_arg_defs, template_args, basic_template_args, result_type, input_arg_defs, \
  input_args, impl_func)                                                                           \
  VTB_CAT(                                                                                         \
    VTB_MAKE_OVRD_DISPATCH_,                                                                       \
    VTB_CAT(VTB_IS_EMPTY_TUPLE(template_arg_defs), VTB_IS_EMPTY_TUPLE(basic_template_args)))(      \
    target_name, template_arg_defs, template_args, basic_template_args, result_type,               \
    input_arg_defs, input_args, impl_func)

#define VTB_MAKE_OVRD_DISPATCH_00(                                                                 \
  target_name, template_arg_defs, template_args, basic_template_args, result_type, input_arg_defs, \
  input_args, impl_func)                                                                           \
  VTB_MAKE_OVRD_TB(                                                                                \
    target_name, template_arg_defs, template_args, basic_template_args, result_type,               \
    input_arg_defs, input_args, impl_func)

#define VTB_MAKE_OVRD_DISPATCH_01(                                                                 \
  target_name, template_arg_defs, template_args, basic_template_args, result_type, input_arg_defs, \
  input_args, impl_func)                                                                           \
  VTB_MAKE_OVRD_XX(target_name, result_type, input_arg_defs, input_args, impl_func)

#define VTB_MAKE_OVRD_DISPATCH_10(                                                                 \
  target_name, template_arg_defs, template_args, basic_template_args, result_type, input_arg_defs, \
  input_args, impl_func)                                                                           \
  VTB_MAKE_OVRD_XB(                                                                                \
    target_name, basic_template_args, result_type, input_arg_defs, input_args, impl_func)

#define VTB_MAKE_OVRD_DISPATCH_11(                                                                 \
  target_name, template_arg_defs, template_args, basic_template_args, result_type, input_arg_defs, \
  input_args, impl_func)                                                                           \
  VTB_MAKE_OVRD_XX(target_name, result_type, input_arg_defs, input_args, impl_func)

#define VTB_MAKE_BASIC_TI(                                                                \
  target_name, template_arg_defs, template_args, result_type, input_arg_defs, input_args, \
  impl_func)                                                                              \
  template <VTB_UNPAREN template_arg_defs, typename OVRD_FLAG>                            \
  struct target_name##Basic_                                                              \
  {                                                                                       \
    static result_type target_name##_raw(VTB_UNPAREN input_arg_defs)                      \
    {                                                                                     \
      return impl_func<VTB_UNPAREN template_args>(VTB_UNPAREN input_args);                \
    }                                                                                     \
  };                                                                                      \
                                                                                          \
  template <VTB_UNPAREN template_arg_defs, typename OVRD_FLAG>                            \
  struct target_name##Ovrd_ : target_name##Basic_<VTB_UNPAREN template_args, OVRD_FLAG>   \
  {                                                                                       \
  };                                                                                      \
                                                                                          \
  template <VTB_UNPAREN template_arg_defs, typename OVRD_FLAG>                            \
  result_type target_name##_select(VTB_UNPAREN input_arg_defs, const OVRD_FLAG & flag)    \
  {                                                                                       \
    (void)flag;                                                                           \
    return target_name##Ovrd_<VTB_UNPAREN template_args, OVRD_FLAG>::target_name##_raw(   \
      VTB_UNPAREN input_args);                                                            \
  }                                                                                       \
                                                                                          \
  template <VTB_UNPAREN template_arg_defs>                                                \
  result_type target_name(VTB_UNPAREN input_arg_defs)                                     \
  {                                                                                       \
    return target_name##_select<VTB_UNPAREN template_args>(                               \
      VTB_UNPAREN input_args, vtb::ovrd_::OvrdFlag_{});                                   \
  }

#define VTB_MAKE_BASIC_XI(target_name, result_type, input_arg_defs, input_args, impl_func) \
  template <typename OVRD_FLAG>                                                            \
  struct target_name##Basic_                                                               \
  {                                                                                        \
    static result_type target_name##_raw(VTB_UNPAREN input_arg_defs)                       \
    {                                                                                      \
      return impl_func<VTB_UNPAREN template_args>(VTB_UNPAREN input_args);                 \
    }                                                                                      \
  };                                                                                       \
                                                                                           \
  template <typename OVRD_FLAG>                                                            \
  struct target_name##Ovrd_ : target_name##Basic_<OVRD_FLAG>                               \
  {                                                                                        \
  };                                                                                       \
                                                                                           \
  template <typename OVRD_FLAG>                                                            \
  result_type target_name##_select(VTB_UNPAREN input_arg_defs, const OVRD_FLAG & flag)     \
  {                                                                                        \
    (void)flag;                                                                            \
    return target_name##Ovrd_<OVRD_FLAG>::target_name##_raw(VTB_UNPAREN input_args);       \
  }                                                                                        \
                                                                                           \
  result_type target_name(VTB_UNPAREN input_arg_defs)                                      \
  {                                                                                        \
    return target_name##_select(VTB_UNPAREN input_args, vtb::ovrd_::OvrdFlag_{});          \
  }

#define VTB_MAKE_BASIC_TX(target_name, template_arg_defs, template_args, result_type, impl_func) \
  template <VTB_UNPAREN template_arg_defs, typename OVRD_FLAG>                                   \
  struct target_name##Basic_                                                                     \
  {                                                                                              \
    static result_type target_name##_raw() { return impl_func<VTB_UNPAREN template_args>(); }    \
  };                                                                                             \
                                                                                                 \
  template <VTB_UNPAREN template_arg_defs, typename OVRD_FLAG>                                   \
  struct target_name##Ovrd_ : target_name##Basic_<VTB_UNPAREN template_args, OVRD_FLAG>          \
  {                                                                                              \
  };                                                                                             \
                                                                                                 \
  template <VTB_UNPAREN template_arg_defs, typename OVRD_FLAG>                                   \
  result_type target_name##_select(const OVRD_FLAG & flag)                                       \
  {                                                                                              \
    (void)flag;                                                                                  \
    return target_name##Ovrd_<VTB_UNPAREN template_args, OVRD_FLAG>::target_name##_raw();        \
  }                                                                                              \
                                                                                                 \
  template <VTB_UNPAREN template_arg_defs>                                                       \
  result_type target_name()                                                                      \
  {                                                                                              \
    return target_name##_select<template_args>(vtb::ovrd_::OvrdFlag_{});                         \
  }

#define VTB_MAKE_BASIC_XX(target_name, result_type, impl_func)                                \
  template <typename OVRD_FLAG>                                                               \
  struct target_name##Basic_                                                                  \
  {                                                                                           \
    static result_type target_name##_raw() { return impl_func<VTB_UNPAREN template_args>(); } \
  };                                                                                          \
                                                                                              \
  template <typename OVRD_FLAG>                                                               \
  struct target_name##Ovrd_ : target_name##Basic_<OVRD_FLAG>                                  \
  {                                                                                           \
  };                                                                                          \
                                                                                              \
  template <typename OVRD_FLAG>                                                               \
  result_type target_name##_select(const OVRD_FLAG & flag)                                    \
  {                                                                                           \
    (void)flag;                                                                               \
    return target_name##Ovrd_<OVRD_FLAG>::target_name##_raw();                                \
  }                                                                                           \
                                                                                              \
  result_type target_name() { return target_name##_select(vtb::ovrd_::OvrdFlag_{}); }

#define VTB_MAKE_OVRD_TB(                                                                          \
  target_name, template_arg_defs, template_args, basic_template_args, result_type, input_arg_defs, \
  input_args, impl_func)                                                                           \
  template <VTB_UNPAREN template_arg_defs>                                                         \
  struct target_name##Ovrd_                                                                        \
  : target_name##Basic_<VTB_UNPAREN basic_template_args, vtb::ovrd_::OvrdFlag_>                    \
  {                                                                                                \
    static result_type target_name##_raw(VTB_UNPAREN input_arg_defs)                               \
    {                                                                                              \
      return impl_func<VTB_UNPAREN template_args>                                                  \
        <VTB_UNPAREN template_args>(VTB_UNPAREN input_args);                                       \
    }                                                                                              \
  };

#define VTB_MAKE_OVRD_XB(                                                               \
  target_name, basic_template_args, result_type, input_arg_defs, input_args, impl_func) \
  template <>                                                                           \
  struct target_name##Ovrd_                                                             \
  : target_name##Basic_<VTB_UNPAREN basic_template_args, vtb::ovrd_::OvrdFlag_>         \
  {                                                                                     \
    static result_type target_name##_raw(VTB_UNPAREN input_arg_defs)                    \
    {                                                                                   \
      return impl_func<VTB_UNPAREN template_args>(VTB_UNPAREN input_args);              \
    }                                                                                   \
  };

#define VTB_MAKE_OVRD_XX(target_name, result_type, input_arg_defs, input_args, impl_func) \
  struct target_name##Ovrd_ : target_name##Basic_<vtb::ovrd_::OvrdFlag_>                  \
  {                                                                                       \
    static result_type target_name##_raw(VTB_UNPAREN input_arg_defs)                      \
    {                                                                                     \
      return impl_func<VTB_UNPAREN template_args>(VTB_UNPAREN input_args);                \
    }                                                                                     \
  };
