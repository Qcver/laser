# generated from rosidl_generator_py/resource/_idl.py.em
# with input from tr_dt35_pointlio:msg/CalibStatus.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import math  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_CalibStatus(type):
    """Metaclass of message 'CalibStatus'."""

    _CREATE_ROS_MESSAGE = None
    _CONVERT_FROM_PY = None
    _CONVERT_TO_PY = None
    _DESTROY_ROS_MESSAGE = None
    _TYPE_SUPPORT = None

    __constants = {
    }

    @classmethod
    def __import_type_support__(cls):
        try:
            from rosidl_generator_py import import_type_support
            module = import_type_support('tr_dt35_pointlio')
        except ImportError:
            import logging
            import traceback
            logger = logging.getLogger(
                'tr_dt35_pointlio.msg.CalibStatus')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__calib_status
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__calib_status
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__calib_status
            cls._TYPE_SUPPORT = module.type_support_msg__msg__calib_status
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__calib_status

            from std_msgs.msg import Header
            if Header.__class__._TYPE_SUPPORT is None:
                Header.__class__.__import_type_support__()

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class CalibStatus(metaclass=Metaclass_CalibStatus):
    """Message class 'CalibStatus'."""

    __slots__ = [
        '_header',
        '_calibrated',
        '_event_active',
        '_region',
        '_trigger',
        '_dt35_valid',
        '_dt35_x',
        '_dt35_y',
        '_dt35_yaw_deg',
        '_dt35_rms',
        '_dt35_inliers',
        '_before_x',
        '_before_y',
        '_before_z',
        '_before_roll_deg',
        '_before_pitch_deg',
        '_before_yaw_deg',
        '_after_x',
        '_after_y',
        '_after_z',
        '_after_roll_deg',
        '_after_pitch_deg',
        '_after_yaw_deg',
        '_offset_x',
        '_offset_y',
        '_offset_yaw_deg',
    ]

    _fields_and_field_types = {
        'header': 'std_msgs/Header',
        'calibrated': 'boolean',
        'event_active': 'boolean',
        'region': 'string',
        'trigger': 'string',
        'dt35_valid': 'boolean',
        'dt35_x': 'float',
        'dt35_y': 'float',
        'dt35_yaw_deg': 'float',
        'dt35_rms': 'float',
        'dt35_inliers': 'int32',
        'before_x': 'float',
        'before_y': 'float',
        'before_z': 'float',
        'before_roll_deg': 'float',
        'before_pitch_deg': 'float',
        'before_yaw_deg': 'float',
        'after_x': 'float',
        'after_y': 'float',
        'after_z': 'float',
        'after_roll_deg': 'float',
        'after_pitch_deg': 'float',
        'after_yaw_deg': 'float',
        'offset_x': 'float',
        'offset_y': 'float',
        'offset_yaw_deg': 'float',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.NamespacedType(['std_msgs', 'msg'], 'Header'),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('int32'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        from std_msgs.msg import Header
        self.header = kwargs.get('header', Header())
        self.calibrated = kwargs.get('calibrated', bool())
        self.event_active = kwargs.get('event_active', bool())
        self.region = kwargs.get('region', str())
        self.trigger = kwargs.get('trigger', str())
        self.dt35_valid = kwargs.get('dt35_valid', bool())
        self.dt35_x = kwargs.get('dt35_x', float())
        self.dt35_y = kwargs.get('dt35_y', float())
        self.dt35_yaw_deg = kwargs.get('dt35_yaw_deg', float())
        self.dt35_rms = kwargs.get('dt35_rms', float())
        self.dt35_inliers = kwargs.get('dt35_inliers', int())
        self.before_x = kwargs.get('before_x', float())
        self.before_y = kwargs.get('before_y', float())
        self.before_z = kwargs.get('before_z', float())
        self.before_roll_deg = kwargs.get('before_roll_deg', float())
        self.before_pitch_deg = kwargs.get('before_pitch_deg', float())
        self.before_yaw_deg = kwargs.get('before_yaw_deg', float())
        self.after_x = kwargs.get('after_x', float())
        self.after_y = kwargs.get('after_y', float())
        self.after_z = kwargs.get('after_z', float())
        self.after_roll_deg = kwargs.get('after_roll_deg', float())
        self.after_pitch_deg = kwargs.get('after_pitch_deg', float())
        self.after_yaw_deg = kwargs.get('after_yaw_deg', float())
        self.offset_x = kwargs.get('offset_x', float())
        self.offset_y = kwargs.get('offset_y', float())
        self.offset_yaw_deg = kwargs.get('offset_yaw_deg', float())

    def __repr__(self):
        typename = self.__class__.__module__.split('.')
        typename.pop()
        typename.append(self.__class__.__name__)
        args = []
        for s, t in zip(self.__slots__, self.SLOT_TYPES):
            field = getattr(self, s)
            fieldstr = repr(field)
            # We use Python array type for fields that can be directly stored
            # in them, and "normal" sequences for everything else.  If it is
            # a type that we store in an array, strip off the 'array' portion.
            if (
                isinstance(t, rosidl_parser.definition.AbstractSequence) and
                isinstance(t.value_type, rosidl_parser.definition.BasicType) and
                t.value_type.typename in ['float', 'double', 'int8', 'uint8', 'int16', 'uint16', 'int32', 'uint32', 'int64', 'uint64']
            ):
                if len(field) == 0:
                    fieldstr = '[]'
                else:
                    assert fieldstr.startswith('array(')
                    prefix = "array('X', "
                    suffix = ')'
                    fieldstr = fieldstr[len(prefix):-len(suffix)]
            args.append(s[1:] + '=' + fieldstr)
        return '%s(%s)' % ('.'.join(typename), ', '.join(args))

    def __eq__(self, other):
        if not isinstance(other, self.__class__):
            return False
        if self.header != other.header:
            return False
        if self.calibrated != other.calibrated:
            return False
        if self.event_active != other.event_active:
            return False
        if self.region != other.region:
            return False
        if self.trigger != other.trigger:
            return False
        if self.dt35_valid != other.dt35_valid:
            return False
        if self.dt35_x != other.dt35_x:
            return False
        if self.dt35_y != other.dt35_y:
            return False
        if self.dt35_yaw_deg != other.dt35_yaw_deg:
            return False
        if self.dt35_rms != other.dt35_rms:
            return False
        if self.dt35_inliers != other.dt35_inliers:
            return False
        if self.before_x != other.before_x:
            return False
        if self.before_y != other.before_y:
            return False
        if self.before_z != other.before_z:
            return False
        if self.before_roll_deg != other.before_roll_deg:
            return False
        if self.before_pitch_deg != other.before_pitch_deg:
            return False
        if self.before_yaw_deg != other.before_yaw_deg:
            return False
        if self.after_x != other.after_x:
            return False
        if self.after_y != other.after_y:
            return False
        if self.after_z != other.after_z:
            return False
        if self.after_roll_deg != other.after_roll_deg:
            return False
        if self.after_pitch_deg != other.after_pitch_deg:
            return False
        if self.after_yaw_deg != other.after_yaw_deg:
            return False
        if self.offset_x != other.offset_x:
            return False
        if self.offset_y != other.offset_y:
            return False
        if self.offset_yaw_deg != other.offset_yaw_deg:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def header(self):
        """Message field 'header'."""
        return self._header

    @header.setter
    def header(self, value):
        if __debug__:
            from std_msgs.msg import Header
            assert \
                isinstance(value, Header), \
                "The 'header' field must be a sub message of type 'Header'"
        self._header = value

    @builtins.property
    def calibrated(self):
        """Message field 'calibrated'."""
        return self._calibrated

    @calibrated.setter
    def calibrated(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'calibrated' field must be of type 'bool'"
        self._calibrated = value

    @builtins.property
    def event_active(self):
        """Message field 'event_active'."""
        return self._event_active

    @event_active.setter
    def event_active(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'event_active' field must be of type 'bool'"
        self._event_active = value

    @builtins.property
    def region(self):
        """Message field 'region'."""
        return self._region

    @region.setter
    def region(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'region' field must be of type 'str'"
        self._region = value

    @builtins.property
    def trigger(self):
        """Message field 'trigger'."""
        return self._trigger

    @trigger.setter
    def trigger(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'trigger' field must be of type 'str'"
        self._trigger = value

    @builtins.property
    def dt35_valid(self):
        """Message field 'dt35_valid'."""
        return self._dt35_valid

    @dt35_valid.setter
    def dt35_valid(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'dt35_valid' field must be of type 'bool'"
        self._dt35_valid = value

    @builtins.property
    def dt35_x(self):
        """Message field 'dt35_x'."""
        return self._dt35_x

    @dt35_x.setter
    def dt35_x(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'dt35_x' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'dt35_x' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._dt35_x = value

    @builtins.property
    def dt35_y(self):
        """Message field 'dt35_y'."""
        return self._dt35_y

    @dt35_y.setter
    def dt35_y(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'dt35_y' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'dt35_y' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._dt35_y = value

    @builtins.property
    def dt35_yaw_deg(self):
        """Message field 'dt35_yaw_deg'."""
        return self._dt35_yaw_deg

    @dt35_yaw_deg.setter
    def dt35_yaw_deg(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'dt35_yaw_deg' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'dt35_yaw_deg' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._dt35_yaw_deg = value

    @builtins.property
    def dt35_rms(self):
        """Message field 'dt35_rms'."""
        return self._dt35_rms

    @dt35_rms.setter
    def dt35_rms(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'dt35_rms' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'dt35_rms' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._dt35_rms = value

    @builtins.property
    def dt35_inliers(self):
        """Message field 'dt35_inliers'."""
        return self._dt35_inliers

    @dt35_inliers.setter
    def dt35_inliers(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'dt35_inliers' field must be of type 'int'"
            assert value >= -2147483648 and value < 2147483648, \
                "The 'dt35_inliers' field must be an integer in [-2147483648, 2147483647]"
        self._dt35_inliers = value

    @builtins.property
    def before_x(self):
        """Message field 'before_x'."""
        return self._before_x

    @before_x.setter
    def before_x(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'before_x' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'before_x' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._before_x = value

    @builtins.property
    def before_y(self):
        """Message field 'before_y'."""
        return self._before_y

    @before_y.setter
    def before_y(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'before_y' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'before_y' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._before_y = value

    @builtins.property
    def before_z(self):
        """Message field 'before_z'."""
        return self._before_z

    @before_z.setter
    def before_z(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'before_z' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'before_z' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._before_z = value

    @builtins.property
    def before_roll_deg(self):
        """Message field 'before_roll_deg'."""
        return self._before_roll_deg

    @before_roll_deg.setter
    def before_roll_deg(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'before_roll_deg' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'before_roll_deg' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._before_roll_deg = value

    @builtins.property
    def before_pitch_deg(self):
        """Message field 'before_pitch_deg'."""
        return self._before_pitch_deg

    @before_pitch_deg.setter
    def before_pitch_deg(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'before_pitch_deg' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'before_pitch_deg' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._before_pitch_deg = value

    @builtins.property
    def before_yaw_deg(self):
        """Message field 'before_yaw_deg'."""
        return self._before_yaw_deg

    @before_yaw_deg.setter
    def before_yaw_deg(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'before_yaw_deg' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'before_yaw_deg' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._before_yaw_deg = value

    @builtins.property
    def after_x(self):
        """Message field 'after_x'."""
        return self._after_x

    @after_x.setter
    def after_x(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'after_x' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'after_x' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._after_x = value

    @builtins.property
    def after_y(self):
        """Message field 'after_y'."""
        return self._after_y

    @after_y.setter
    def after_y(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'after_y' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'after_y' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._after_y = value

    @builtins.property
    def after_z(self):
        """Message field 'after_z'."""
        return self._after_z

    @after_z.setter
    def after_z(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'after_z' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'after_z' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._after_z = value

    @builtins.property
    def after_roll_deg(self):
        """Message field 'after_roll_deg'."""
        return self._after_roll_deg

    @after_roll_deg.setter
    def after_roll_deg(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'after_roll_deg' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'after_roll_deg' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._after_roll_deg = value

    @builtins.property
    def after_pitch_deg(self):
        """Message field 'after_pitch_deg'."""
        return self._after_pitch_deg

    @after_pitch_deg.setter
    def after_pitch_deg(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'after_pitch_deg' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'after_pitch_deg' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._after_pitch_deg = value

    @builtins.property
    def after_yaw_deg(self):
        """Message field 'after_yaw_deg'."""
        return self._after_yaw_deg

    @after_yaw_deg.setter
    def after_yaw_deg(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'after_yaw_deg' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'after_yaw_deg' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._after_yaw_deg = value

    @builtins.property
    def offset_x(self):
        """Message field 'offset_x'."""
        return self._offset_x

    @offset_x.setter
    def offset_x(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'offset_x' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'offset_x' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._offset_x = value

    @builtins.property
    def offset_y(self):
        """Message field 'offset_y'."""
        return self._offset_y

    @offset_y.setter
    def offset_y(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'offset_y' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'offset_y' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._offset_y = value

    @builtins.property
    def offset_yaw_deg(self):
        """Message field 'offset_yaw_deg'."""
        return self._offset_yaw_deg

    @offset_yaw_deg.setter
    def offset_yaw_deg(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'offset_yaw_deg' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'offset_yaw_deg' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._offset_yaw_deg = value
