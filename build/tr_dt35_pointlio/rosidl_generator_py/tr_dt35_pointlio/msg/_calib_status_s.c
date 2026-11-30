// generated from rosidl_generator_py/resource/_idl_support.c.em
// with input from tr_dt35_pointlio:msg/CalibStatus.idl
// generated code does not contain a copyright notice
#define NPY_NO_DEPRECATED_API NPY_1_7_API_VERSION
#include <Python.h>
#include <stdbool.h>
#ifndef _WIN32
# pragma GCC diagnostic push
# pragma GCC diagnostic ignored "-Wunused-function"
#endif
#include "numpy/ndarrayobject.h"
#ifndef _WIN32
# pragma GCC diagnostic pop
#endif
#include "rosidl_runtime_c/visibility_control.h"
#include "tr_dt35_pointlio/msg/detail/calib_status__struct.h"
#include "tr_dt35_pointlio/msg/detail/calib_status__functions.h"

#include "rosidl_runtime_c/string.h"
#include "rosidl_runtime_c/string_functions.h"

ROSIDL_GENERATOR_C_IMPORT
bool std_msgs__msg__header__convert_from_py(PyObject * _pymsg, void * _ros_message);
ROSIDL_GENERATOR_C_IMPORT
PyObject * std_msgs__msg__header__convert_to_py(void * raw_ros_message);

ROSIDL_GENERATOR_C_EXPORT
bool tr_dt35_pointlio__msg__calib_status__convert_from_py(PyObject * _pymsg, void * _ros_message)
{
  // check that the passed message is of the expected Python class
  {
    char full_classname_dest[47];
    {
      char * class_name = NULL;
      char * module_name = NULL;
      {
        PyObject * class_attr = PyObject_GetAttrString(_pymsg, "__class__");
        if (class_attr) {
          PyObject * name_attr = PyObject_GetAttrString(class_attr, "__name__");
          if (name_attr) {
            class_name = (char *)PyUnicode_1BYTE_DATA(name_attr);
            Py_DECREF(name_attr);
          }
          PyObject * module_attr = PyObject_GetAttrString(class_attr, "__module__");
          if (module_attr) {
            module_name = (char *)PyUnicode_1BYTE_DATA(module_attr);
            Py_DECREF(module_attr);
          }
          Py_DECREF(class_attr);
        }
      }
      if (!class_name || !module_name) {
        return false;
      }
      snprintf(full_classname_dest, sizeof(full_classname_dest), "%s.%s", module_name, class_name);
    }
    assert(strncmp("tr_dt35_pointlio.msg._calib_status.CalibStatus", full_classname_dest, 46) == 0);
  }
  tr_dt35_pointlio__msg__CalibStatus * ros_message = _ros_message;
  {  // header
    PyObject * field = PyObject_GetAttrString(_pymsg, "header");
    if (!field) {
      return false;
    }
    if (!std_msgs__msg__header__convert_from_py(field, &ros_message->header)) {
      Py_DECREF(field);
      return false;
    }
    Py_DECREF(field);
  }
  {  // calibrated
    PyObject * field = PyObject_GetAttrString(_pymsg, "calibrated");
    if (!field) {
      return false;
    }
    assert(PyBool_Check(field));
    ros_message->calibrated = (Py_True == field);
    Py_DECREF(field);
  }
  {  // event_active
    PyObject * field = PyObject_GetAttrString(_pymsg, "event_active");
    if (!field) {
      return false;
    }
    assert(PyBool_Check(field));
    ros_message->event_active = (Py_True == field);
    Py_DECREF(field);
  }
  {  // region
    PyObject * field = PyObject_GetAttrString(_pymsg, "region");
    if (!field) {
      return false;
    }
    assert(PyUnicode_Check(field));
    PyObject * encoded_field = PyUnicode_AsUTF8String(field);
    if (!encoded_field) {
      Py_DECREF(field);
      return false;
    }
    rosidl_runtime_c__String__assign(&ros_message->region, PyBytes_AS_STRING(encoded_field));
    Py_DECREF(encoded_field);
    Py_DECREF(field);
  }
  {  // trigger
    PyObject * field = PyObject_GetAttrString(_pymsg, "trigger");
    if (!field) {
      return false;
    }
    assert(PyUnicode_Check(field));
    PyObject * encoded_field = PyUnicode_AsUTF8String(field);
    if (!encoded_field) {
      Py_DECREF(field);
      return false;
    }
    rosidl_runtime_c__String__assign(&ros_message->trigger, PyBytes_AS_STRING(encoded_field));
    Py_DECREF(encoded_field);
    Py_DECREF(field);
  }
  {  // dt35_valid
    PyObject * field = PyObject_GetAttrString(_pymsg, "dt35_valid");
    if (!field) {
      return false;
    }
    assert(PyBool_Check(field));
    ros_message->dt35_valid = (Py_True == field);
    Py_DECREF(field);
  }
  {  // dt35_x
    PyObject * field = PyObject_GetAttrString(_pymsg, "dt35_x");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->dt35_x = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // dt35_y
    PyObject * field = PyObject_GetAttrString(_pymsg, "dt35_y");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->dt35_y = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // dt35_yaw_deg
    PyObject * field = PyObject_GetAttrString(_pymsg, "dt35_yaw_deg");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->dt35_yaw_deg = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // dt35_rms
    PyObject * field = PyObject_GetAttrString(_pymsg, "dt35_rms");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->dt35_rms = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // dt35_inliers
    PyObject * field = PyObject_GetAttrString(_pymsg, "dt35_inliers");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->dt35_inliers = (int32_t)PyLong_AsLong(field);
    Py_DECREF(field);
  }
  {  // before_x
    PyObject * field = PyObject_GetAttrString(_pymsg, "before_x");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->before_x = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // before_y
    PyObject * field = PyObject_GetAttrString(_pymsg, "before_y");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->before_y = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // before_z
    PyObject * field = PyObject_GetAttrString(_pymsg, "before_z");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->before_z = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // before_roll_deg
    PyObject * field = PyObject_GetAttrString(_pymsg, "before_roll_deg");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->before_roll_deg = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // before_pitch_deg
    PyObject * field = PyObject_GetAttrString(_pymsg, "before_pitch_deg");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->before_pitch_deg = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // before_yaw_deg
    PyObject * field = PyObject_GetAttrString(_pymsg, "before_yaw_deg");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->before_yaw_deg = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // after_x
    PyObject * field = PyObject_GetAttrString(_pymsg, "after_x");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->after_x = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // after_y
    PyObject * field = PyObject_GetAttrString(_pymsg, "after_y");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->after_y = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // after_z
    PyObject * field = PyObject_GetAttrString(_pymsg, "after_z");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->after_z = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // after_roll_deg
    PyObject * field = PyObject_GetAttrString(_pymsg, "after_roll_deg");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->after_roll_deg = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // after_pitch_deg
    PyObject * field = PyObject_GetAttrString(_pymsg, "after_pitch_deg");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->after_pitch_deg = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // after_yaw_deg
    PyObject * field = PyObject_GetAttrString(_pymsg, "after_yaw_deg");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->after_yaw_deg = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // offset_x
    PyObject * field = PyObject_GetAttrString(_pymsg, "offset_x");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->offset_x = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // offset_y
    PyObject * field = PyObject_GetAttrString(_pymsg, "offset_y");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->offset_y = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // offset_yaw_deg
    PyObject * field = PyObject_GetAttrString(_pymsg, "offset_yaw_deg");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->offset_yaw_deg = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }

  return true;
}

ROSIDL_GENERATOR_C_EXPORT
PyObject * tr_dt35_pointlio__msg__calib_status__convert_to_py(void * raw_ros_message)
{
  /* NOTE(esteve): Call constructor of CalibStatus */
  PyObject * _pymessage = NULL;
  {
    PyObject * pymessage_module = PyImport_ImportModule("tr_dt35_pointlio.msg._calib_status");
    assert(pymessage_module);
    PyObject * pymessage_class = PyObject_GetAttrString(pymessage_module, "CalibStatus");
    assert(pymessage_class);
    Py_DECREF(pymessage_module);
    _pymessage = PyObject_CallObject(pymessage_class, NULL);
    Py_DECREF(pymessage_class);
    if (!_pymessage) {
      return NULL;
    }
  }
  tr_dt35_pointlio__msg__CalibStatus * ros_message = (tr_dt35_pointlio__msg__CalibStatus *)raw_ros_message;
  {  // header
    PyObject * field = NULL;
    field = std_msgs__msg__header__convert_to_py(&ros_message->header);
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "header", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // calibrated
    PyObject * field = NULL;
    field = PyBool_FromLong(ros_message->calibrated ? 1 : 0);
    {
      int rc = PyObject_SetAttrString(_pymessage, "calibrated", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // event_active
    PyObject * field = NULL;
    field = PyBool_FromLong(ros_message->event_active ? 1 : 0);
    {
      int rc = PyObject_SetAttrString(_pymessage, "event_active", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // region
    PyObject * field = NULL;
    field = PyUnicode_DecodeUTF8(
      ros_message->region.data,
      strlen(ros_message->region.data),
      "replace");
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "region", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // trigger
    PyObject * field = NULL;
    field = PyUnicode_DecodeUTF8(
      ros_message->trigger.data,
      strlen(ros_message->trigger.data),
      "replace");
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "trigger", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // dt35_valid
    PyObject * field = NULL;
    field = PyBool_FromLong(ros_message->dt35_valid ? 1 : 0);
    {
      int rc = PyObject_SetAttrString(_pymessage, "dt35_valid", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // dt35_x
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->dt35_x);
    {
      int rc = PyObject_SetAttrString(_pymessage, "dt35_x", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // dt35_y
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->dt35_y);
    {
      int rc = PyObject_SetAttrString(_pymessage, "dt35_y", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // dt35_yaw_deg
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->dt35_yaw_deg);
    {
      int rc = PyObject_SetAttrString(_pymessage, "dt35_yaw_deg", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // dt35_rms
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->dt35_rms);
    {
      int rc = PyObject_SetAttrString(_pymessage, "dt35_rms", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // dt35_inliers
    PyObject * field = NULL;
    field = PyLong_FromLong(ros_message->dt35_inliers);
    {
      int rc = PyObject_SetAttrString(_pymessage, "dt35_inliers", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // before_x
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->before_x);
    {
      int rc = PyObject_SetAttrString(_pymessage, "before_x", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // before_y
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->before_y);
    {
      int rc = PyObject_SetAttrString(_pymessage, "before_y", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // before_z
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->before_z);
    {
      int rc = PyObject_SetAttrString(_pymessage, "before_z", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // before_roll_deg
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->before_roll_deg);
    {
      int rc = PyObject_SetAttrString(_pymessage, "before_roll_deg", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // before_pitch_deg
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->before_pitch_deg);
    {
      int rc = PyObject_SetAttrString(_pymessage, "before_pitch_deg", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // before_yaw_deg
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->before_yaw_deg);
    {
      int rc = PyObject_SetAttrString(_pymessage, "before_yaw_deg", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // after_x
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->after_x);
    {
      int rc = PyObject_SetAttrString(_pymessage, "after_x", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // after_y
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->after_y);
    {
      int rc = PyObject_SetAttrString(_pymessage, "after_y", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // after_z
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->after_z);
    {
      int rc = PyObject_SetAttrString(_pymessage, "after_z", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // after_roll_deg
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->after_roll_deg);
    {
      int rc = PyObject_SetAttrString(_pymessage, "after_roll_deg", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // after_pitch_deg
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->after_pitch_deg);
    {
      int rc = PyObject_SetAttrString(_pymessage, "after_pitch_deg", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // after_yaw_deg
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->after_yaw_deg);
    {
      int rc = PyObject_SetAttrString(_pymessage, "after_yaw_deg", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // offset_x
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->offset_x);
    {
      int rc = PyObject_SetAttrString(_pymessage, "offset_x", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // offset_y
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->offset_y);
    {
      int rc = PyObject_SetAttrString(_pymessage, "offset_y", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // offset_yaw_deg
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->offset_yaw_deg);
    {
      int rc = PyObject_SetAttrString(_pymessage, "offset_yaw_deg", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }

  // ownership of _pymessage is transferred to the caller
  return _pymessage;
}
