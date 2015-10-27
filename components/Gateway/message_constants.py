
"""
Required device and message names for dictionary lookups
"""

import os

# File path of C header containing message definitions relative to this file
CAN_MESSAGES_HEADER_PATH = os.path.join(
    os.path.dirname(os.path.realpath(__file__)),
    "../../shared/CANInterface/",
    'CANMessages.h'
)

GTW_DEV = "GTW"
REQUEST_TRANSMIT_DATA_MSG = "REQUEST_TRANSMIT_DATA"
REQUEST_NAME_FIRMWARE_VERSION_MSG = "REQUEST_NAME_FIRMWARE_VERSION"
REQUEST_DEVICE_DATA_TYPES_MSG = "REQUEST_DEVICE_DATA_TYPES"
NAME_MSG = "NAME"
FIRMWARE_VERSION_MSG = "FIRMWARE_VERSION"
DATA_TYPE_MSG = "DATA_TYPE"
