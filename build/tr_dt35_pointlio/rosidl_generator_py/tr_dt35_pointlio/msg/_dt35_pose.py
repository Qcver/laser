# generated from rosidl_generator_py/resource/_idl.py.em
# with input from tr_dt35_pointlio:msg/Dt35Pose.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import math  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_Dt35Pose(type):
    """Metaclass of message 'Dt35Pose'."""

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
                'tr_dt35_pointlio.msg.Dt35Pose')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__dt35_pose
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__dt35_pose
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__dt35_pose
            cls._TYPE_SUPPORT = module.type_support_msg__msg__dt35_pose
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__dt35_pose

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


class Dt35Pose(metaclass=Metaclass_Dt35Pose):
    """Message class 'Dt35Pose'."""

    __slots__ = [
        '_header',
        '_valid',
        '_reason',
        '_yaw_fixed',
        '_x',
        '_y',
        '_yaw_deg',
        '_rms',
        '_inliers',
        '_lambda_min',
        '_region',
    ]

    _fields_and_field_types = {
        'header': 'std_msgs/Header',
        'valid': 'boolean',
        'reason': 'string',
        'yaw_fixed': 'boolean',
        'x': 'double',
        'y': 'double',
        'yaw_deg': 'double',
        'rms': 'double',
        'inliers': 'int32',
        'lambda_min': 'double',
        'region': 'string',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.NamespacedType(['std_msgs', 'msg'], 'Header'),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('int32'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        from std_msgs.msg import Header
        self.header = kwargs.get('header', Header())
        self.valid = kwargs.get('valid', bool())
        self.reason = kwargs.get('reason', str())
        self.yaw_fixed = kwargs.get('yaw_fixed', bool())
        self.x = kwargs.get('x', float())
        self.y = kwargs.get('y', float())
        self.yaw_deg = kwargs.get('yaw_deg', float())
        self.rms = kwargs.get('rms', float())
        self.inliers = kwargs.get('inliers', int())
        self.lambda_min = kwargs.get('lambda_min', float())
        self.region = kwargs.get('region', str())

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
        if self.valid != other.valid:
            return False
        if self.reason != other.reason:
            return False
        if self.yaw_fixed != other.yaw_fixed:
            return False
        if self.x != other.x:
            return False
        if self.y != other.y:
            return False
        if self.yaw_deg != other.yaw_deg:
            return False
        if self.rms != other.rms:
            return False
        if self.inliers != other.inliers:
            return False
        if self.lambda_min != other.lambda_min:
            return False
        if self.region != other.region:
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
    def valid(self):
        """Message field 'valid'."""
        return self._valid

    @valid.setter
    def valid(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'valid' field must be of type 'bool'"
        self._valid = value

    @builtins.property
    def reason(self):
        """Message field 'reason'."""
        return self._reason

    @reason.setter
    def reason(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'reason' field must be of type 'str'"
        self._reason = value

    @builtins.property
    def yaw_fixed(self):
        """Message field 'yaw_fixed'."""
        return self._yaw_fixed

    @yaw_fixed.setter
    def yaw_fixed(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'yaw_fixed' field must be of type 'bool'"
        self._yaw_fixed = value

    @builtins.property
    def x(self):
        """Message field 'x'."""
        return self._x

    @x.setter
    def x(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'x' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'x' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._x = value

    @builtins.property
    def y(self):
        """Message field 'y'."""
        return self._y

    @y.setter
    def y(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'y' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'y' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._y = value

    @builtins.property
    def yaw_deg(self):
        """Message field 'yaw_deg'."""
        return self._yaw_deg

    @yaw_deg.setter
    def yaw_deg(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'yaw_deg' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'yaw_deg' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._yaw_deg = value

    @builtins.property
    def rms(self):
        """Message field 'rms'."""
        return self._rms

    @rms.setter
    def rms(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'rms' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'rms' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._rms = value

    @builtins.property
    def inliers(self):
        """Message field 'inliers'."""
        return self._inliers

    @inliers.setter
    def inliers(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'inliers' field must be of type 'int'"
            assert value >= -2147483648 and value < 2147483648, \
                "The 'inliers' field must be an integer in [-2147483648, 2147483647]"
        self._inliers = value

    @builtins.property
    def lambda_min(self):
        """Message field 'lambda_min'."""
        return self._lambda_min

    @lambda_min.setter
    def lambda_min(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'lambda_min' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'lambda_min' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._lambda_min = value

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
