// generated from rosidl_generator_cpp/resource/rosidl_generator_cpp__visibility_control.hpp.in
// generated code does not contain a copyright notice

#ifndef TR_DT35_POINTLIO__MSG__ROSIDL_GENERATOR_CPP__VISIBILITY_CONTROL_HPP_
#define TR_DT35_POINTLIO__MSG__ROSIDL_GENERATOR_CPP__VISIBILITY_CONTROL_HPP_

#ifdef __cplusplus
extern "C"
{
#endif

// This logic was borrowed (then namespaced) from the examples on the gcc wiki:
//     https://gcc.gnu.org/wiki/Visibility

#if defined _WIN32 || defined __CYGWIN__
  #ifdef __GNUC__
    #define ROSIDL_GENERATOR_CPP_EXPORT_tr_dt35_pointlio __attribute__ ((dllexport))
    #define ROSIDL_GENERATOR_CPP_IMPORT_tr_dt35_pointlio __attribute__ ((dllimport))
  #else
    #define ROSIDL_GENERATOR_CPP_EXPORT_tr_dt35_pointlio __declspec(dllexport)
    #define ROSIDL_GENERATOR_CPP_IMPORT_tr_dt35_pointlio __declspec(dllimport)
  #endif
  #ifdef ROSIDL_GENERATOR_CPP_BUILDING_DLL_tr_dt35_pointlio
    #define ROSIDL_GENERATOR_CPP_PUBLIC_tr_dt35_pointlio ROSIDL_GENERATOR_CPP_EXPORT_tr_dt35_pointlio
  #else
    #define ROSIDL_GENERATOR_CPP_PUBLIC_tr_dt35_pointlio ROSIDL_GENERATOR_CPP_IMPORT_tr_dt35_pointlio
  #endif
#else
  #define ROSIDL_GENERATOR_CPP_EXPORT_tr_dt35_pointlio __attribute__ ((visibility("default")))
  #define ROSIDL_GENERATOR_CPP_IMPORT_tr_dt35_pointlio
  #if __GNUC__ >= 4
    #define ROSIDL_GENERATOR_CPP_PUBLIC_tr_dt35_pointlio __attribute__ ((visibility("default")))
  #else
    #define ROSIDL_GENERATOR_CPP_PUBLIC_tr_dt35_pointlio
  #endif
#endif

#ifdef __cplusplus
}
#endif

#endif  // TR_DT35_POINTLIO__MSG__ROSIDL_GENERATOR_CPP__VISIBILITY_CONTROL_HPP_
