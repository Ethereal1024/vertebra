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

#define VTB_MAKE_BASIC(...) VTB_CAT(VTB_MAKE_BASIC_, VTB_ARG_9(__VA_ARGS__, ID, NONE))(__VA_ARGS__)

#define VTB_MAKE_BASIC_NONE(                                                               \
  target_name, impl_func, template_arg_defs, template_args, result_type, input_arg_defs,   \
  input_args)                                                                              \
  VTB_MAKE_BASIC_ID(                                                                       \
    target_name, impl_func, template_arg_defs, template_args, result_type, input_arg_defs, \
    input_args, 5cfc90)

#define VTB_MAKE_BASIC_ID(                                                                 \
  target_name, impl_func, template_arg_defs, template_args, result_type, input_arg_defs,   \
  input_args, id)                                                                          \
  VTB_CAT(                                                                                 \
    I_VTB_MAKE_BASIC_DISPATCH_,                                                            \
    VTB_CAT(VTB_IS_EMPTY_TUPLE(template_arg_defs), VTB_IS_EMPTY_TUPLE(input_arg_defs)))(   \
    target_name, impl_func, template_arg_defs, template_args, result_type, input_arg_defs, \
    input_args, id)

#define I_VTB_MAKE_BASIC_DISPATCH_00(                                                      \
  target_name, impl_func, template_arg_defs, template_args, result_type, input_arg_defs,   \
  input_args, id)                                                                          \
  VTB_MAKE_BASIC_TI(                                                                       \
    target_name, impl_func, template_arg_defs, template_args, result_type, input_arg_defs, \
    input_args, id)

#define I_VTB_MAKE_BASIC_DISPATCH_01(                                                    \
  target_name, impl_func, template_arg_defs, template_args, result_type, input_arg_defs, \
  input_args, id)                                                                        \
  VTB_MAKE_BASIC_TX(target_name, impl_func, template_arg_defs, template_args, result_type, id)

#define I_VTB_MAKE_BASIC_DISPATCH_10(                                                    \
  target_name, impl_func, template_arg_defs, template_args, result_type, input_arg_defs, \
  input_args, id)                                                                        \
  VTB_MAKE_BASIC_XI(target_name, impl_func, result_type, input_arg_defs, input_args, id)

#define I_VTB_MAKE_BASIC_DISPATCH_11(                                                    \
  target_name, impl_func, template_arg_defs, template_args, result_type, input_arg_defs, \
  input_args, id)                                                                        \
  VTB_MAKE_BASIC_XX(target_name, impl_func, result_type, id)

#define VTB_MAKE_OVRD(...) VTB_CAT(VTB_MAKE_OVRD_, VTB_ARG_10(__VA_ARGS__, ID, NONE))(__VA_ARGS__)

#define VTB_MAKE_OVRD_NONE(                                                                     \
  target_name, impl_func, template_arg_defs, template_args, basic_template_args, result_type,   \
  input_arg_defs, input_args)                                                                   \
  VTB_MAKE_OVRD_ID(                                                                             \
    target_name, impl_func, template_arg_defs, template_args, basic_template_args, result_type, \
    input_arg_defs, input_args, 5cfc90)

#define VTB_MAKE_OVRD_ID(                                                                       \
  target_name, impl_func, template_arg_defs, template_args, basic_template_args, result_type,   \
  input_arg_defs, input_args, id)                                                               \
  VTB_CAT(                                                                                      \
    I_VTB_MAKE_OVRD_DISPATCH_,                                                                  \
    VTB_CAT(VTB_IS_EMPTY_TUPLE(template_arg_defs), VTB_IS_EMPTY_TUPLE(basic_template_args)))(   \
    target_name, impl_func, template_arg_defs, template_args, basic_template_args, result_type, \
    input_arg_defs, input_args, id)

#define I_VTB_MAKE_OVRD_DISPATCH_00(                                                            \
  target_name, impl_func, template_arg_defs, template_args, basic_template_args, result_type,   \
  input_arg_defs, input_args, id)                                                               \
  VTB_MAKE_OVRD_TB(                                                                             \
    target_name, impl_func, template_arg_defs, template_args, basic_template_args, result_type, \
    input_arg_defs, input_args, id)

#define I_VTB_MAKE_OVRD_DISPATCH_01(                                                          \
  target_name, impl_func, template_arg_defs, template_args, basic_template_args, result_type, \
  input_arg_defs, input_args, id)                                                             \
  VTB_MAKE_OVRD_XX(target_name, impl_func, result_type, input_arg_defs, input_args, id)

#define I_VTB_MAKE_OVRD_DISPATCH_10(                                                          \
  target_name, impl_func, template_arg_defs, template_args, basic_template_args, result_type, \
  input_arg_defs, input_args, id)                                                             \
  VTB_MAKE_OVRD_XB(                                                                           \
    target_name, impl_func, basic_template_args, result_type, input_arg_defs, input_args, id)

#define I_VTB_MAKE_OVRD_DISPATCH_11(                                                          \
  target_name, impl_func, template_arg_defs, template_args, basic_template_args, result_type, \
  input_arg_defs, input_args, id)                                                             \
  VTB_MAKE_OVRD_XX(target_name, impl_func, result_type, input_arg_defs, input_args, id)

#define VTB_MAKE_BASIC_TI(                                                                        \
  target_name, impl_func, template_arg_defs, template_args, result_type, input_arg_defs,          \
  input_args, id)                                                                                 \
  template <VTB_UNPAREN template_arg_defs, typename OVRD_FLAG>                                    \
  struct Gbr##id##target_name##Basic_                                                             \
  {                                                                                               \
    static result_type Gbr##id##target_name##_impl(VTB_UNPAREN input_arg_defs)                    \
    {                                                                                             \
      return impl_func<VTB_UNPAREN template_args>(VTB_UNPAREN input_args);                        \
    }                                                                                             \
  };                                                                                              \
                                                                                                  \
  template <VTB_UNPAREN template_arg_defs, typename OVRD_FLAG>                                    \
  struct Gbr##id##target_name##Ovrd_                                                              \
  : Gbr##id##target_name##Basic_<VTB_UNPAREN template_args, OVRD_FLAG>                            \
  {                                                                                               \
  };                                                                                              \
                                                                                                  \
  template <VTB_UNPAREN template_arg_defs, typename OVRD_FLAG>                                    \
  result_type Gbr##id##target_name##_select(VTB_UNPAREN input_arg_defs, const OVRD_FLAG & flag)   \
  {                                                                                               \
    (void)flag;                                                                                   \
    return Gbr##id##target_name##Ovrd_<                                                           \
      VTB_UNPAREN template_args, OVRD_FLAG>::Gbr##id##target_name##_impl(VTB_UNPAREN input_args); \
  }                                                                                               \
                                                                                                  \
  template <VTB_UNPAREN template_arg_defs>                                                        \
  result_type target_name(VTB_UNPAREN input_arg_defs)                                             \
  {                                                                                               \
    return Gbr##id##target_name##_select<VTB_UNPAREN template_args>(                              \
      VTB_UNPAREN input_args, vtb::ovrd_::OvrdFlag_{});                                           \
  }

#define VTB_MAKE_BASIC_XI(target_name, impl_func, result_type, input_arg_defs, input_args, id)  \
  template <typename OVRD_FLAG>                                                                 \
  struct Gbr##id##target_name##Basic_                                                           \
  {                                                                                             \
    static result_type Gbr##id##target_name##_impl(VTB_UNPAREN input_arg_defs)                  \
    {                                                                                           \
      return impl_func(VTB_UNPAREN input_args);                                                 \
    }                                                                                           \
  };                                                                                            \
                                                                                                \
  template <typename OVRD_FLAG>                                                                 \
  struct Gbr##id##target_name##Ovrd_ : Gbr##id##target_name##Basic_<OVRD_FLAG>                  \
  {                                                                                             \
  };                                                                                            \
                                                                                                \
  template <typename OVRD_FLAG>                                                                 \
  result_type Gbr##id##target_name##_select(VTB_UNPAREN input_arg_defs, const OVRD_FLAG & flag) \
  {                                                                                             \
    (void)flag;                                                                                 \
    return Gbr##id##target_name##Ovrd_<OVRD_FLAG>::Gbr##id##target_name##_impl(                 \
      VTB_UNPAREN input_args);                                                                  \
  }                                                                                             \
                                                                                                \
  inline result_type target_name(VTB_UNPAREN input_arg_defs)                                           \
  {                                                                                             \
    return Gbr##id##target_name##_select(VTB_UNPAREN input_args, vtb::ovrd_::OvrdFlag_{});      \
  }

#define VTB_MAKE_BASIC_TX(                                                                    \
  target_name, impl_func, template_arg_defs, template_args, result_type, id)                  \
  template <VTB_UNPAREN template_arg_defs, typename OVRD_FLAG>                                \
  struct Gbr##id##target_name##Basic_                                                         \
  {                                                                                           \
    static result_type Gbr##id##target_name##_impl()                                          \
    {                                                                                         \
      return impl_func<VTB_UNPAREN template_args>();                                          \
    }                                                                                         \
  };                                                                                          \
                                                                                              \
  template <VTB_UNPAREN template_arg_defs, typename OVRD_FLAG>                                \
  struct Gbr##id##target_name##Ovrd_                                                          \
  : Gbr##id##target_name##Basic_<VTB_UNPAREN template_args, OVRD_FLAG>                        \
  {                                                                                           \
  };                                                                                          \
                                                                                              \
  template <VTB_UNPAREN template_arg_defs, typename OVRD_FLAG>                                \
  result_type Gbr##id##target_name##_select(const OVRD_FLAG & flag)                           \
  {                                                                                           \
    (void)flag;                                                                               \
    return Gbr##id##target_name##Ovrd_<                                                       \
      VTB_UNPAREN template_args, OVRD_FLAG>::Gbr##id##target_name##_impl();                   \
  }                                                                                           \
                                                                                              \
  template <VTB_UNPAREN template_arg_defs>                                                    \
  result_type target_name()                                                                   \
  {                                                                                           \
    return Gbr##id##target_name##_select<VTB_UNPAREN template_args>(vtb::ovrd_::OvrdFlag_{}); \
  }

#define VTB_MAKE_BASIC_XX(target_name, impl_func, result_type, id)                \
  template <typename OVRD_FLAG>                                                   \
  struct Gbr##id##target_name##Basic_                                             \
  {                                                                               \
    static result_type Gbr##id##target_name##_impl() { return impl_func(); }      \
  };                                                                              \
                                                                                  \
  template <typename OVRD_FLAG>                                                   \
  struct Gbr##id##target_name##Ovrd_ : Gbr##id##target_name##Basic_<OVRD_FLAG>    \
  {                                                                               \
  };                                                                              \
                                                                                  \
  template <typename OVRD_FLAG>                                                   \
  result_type Gbr##id##target_name##_select(const OVRD_FLAG & flag)               \
  {                                                                               \
    (void)flag;                                                                   \
    return Gbr##id##target_name##Ovrd_<OVRD_FLAG>::Gbr##id##target_name##_impl(); \
  }                                                                               \
                                                                                  \
  inline result_type target_name() { return Gbr##id##target_name##_select(vtb::ovrd_::OvrdFlag_{}); }

#define VTB_MAKE_OVRD_TB(                                                                     \
  target_name, impl_func, template_arg_defs, template_args, basic_template_args, result_type, \
  input_arg_defs, input_args, id)                                                             \
  template <VTB_UNPAREN template_arg_defs>                                                    \
  struct Gbr##id##target_name##Ovrd_<VTB_UNPAREN basic_template_args, vtb::ovrd_::OvrdFlag_>  \
  : Gbr##id##target_name##Basic_<VTB_UNPAREN basic_template_args, vtb::ovrd_::OvrdFlag_>      \
  {                                                                                           \
    static result_type Gbr##id##target_name##_impl(VTB_UNPAREN input_arg_defs)                \
    {                                                                                         \
      return impl_func<VTB_UNPAREN template_args>(VTB_UNPAREN input_args);                    \
    }                                                                                         \
  };

#define VTB_MAKE_OVRD_XB(                                                                    \
  target_name, impl_func, basic_template_args, result_type, input_arg_defs, input_args, id)  \
  template <>                                                                                \
  struct Gbr##id##target_name##Ovrd_<VTB_UNPAREN basic_template_args, vtb::ovrd_::OvrdFlag_> \
  : Gbr##id##target_name##Basic_<VTB_UNPAREN basic_template_args, vtb::ovrd_::OvrdFlag_>     \
  {                                                                                          \
    static result_type Gbr##id##target_name##_impl(VTB_UNPAREN input_arg_defs)               \
    {                                                                                        \
      return impl_func(VTB_UNPAREN input_args);                                              \
    }                                                                                        \
  };

#define VTB_MAKE_OVRD_XX(target_name, impl_func, result_type, input_arg_defs, input_args, id) \
  template <>                                                                                 \
  struct Gbr##id##target_name##Ovrd_<vtb::ovrd_::OvrdFlag_>                                   \
  : Gbr##id##target_name##Basic_<vtb::ovrd_::OvrdFlag_>                                       \
  {                                                                                           \
    static result_type Gbr##id##target_name##_impl(VTB_UNPAREN input_arg_defs)                \
    {                                                                                         \
      return impl_func(VTB_UNPAREN input_args);                                               \
    }                                                                                         \
  };
