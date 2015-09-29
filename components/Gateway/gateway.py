#!/usr/bin/env python

"""
This is the main entry file for the Gateway. It performs all initialization
required and begins the program loop.
"""

import os
import sys

import can_driver
import cHeaderParser
import logger

from collections import defaultdict

# File path of C header containing message definitions relative to this file
CAN_MESSAGES_HEADER_PATH = os.path.join(
    os.path.dirname(os.path.realpath(__file__)),
    "../../shared/CANInterface/",
    'CANMessages.h'
)

# Required device and message names for dictionary lookups
GTW_DEV = "GTW"
REQUEST_TRANSMIT_DATA_MSG = "REQUEST_TRANSMIT_DATA"
REQUEST_NAME_FIRMWARE_VERSION_MSG = "REQUEST_NAME_FIRMWARE_VERSION"
REQUEST_DEVICE_DATA_TYPES_MSG = "REQUEST_DEVICE_DATA_TYPES"
NAME_MSG = "NAME"
FIRMWARE_VERSION_MSG = "FIRMWARE_VERSION"
DATA_TYPE_MSG = "DATA_TYPE"

def init_can():
    return can_driver.CanDriver()

def init_bus(can, dev_dict, msg_dict):
    """
    https://wiki.rit.edu/display/EVT/CAN+Bus#CANBus-Exampleflow:
    """
    # TODO move these to separate file, either bus_initializer or bus_master, or both

    gtw_device_id = dev_dict[GTW_DEV]

    # Request name and firmware version of devices on bus.
    (
        device_names,
        device_versions
    ) = request_name_firmware_version(can, gtw_device_id, msg_dict)

    # Request name and units of data of devices on bus.
    device_data_types = request_data_types(can, gtw_device_id, msg_dict)

    # Tell devices they can start transmitting.
    request_transmit_data(can, gtw_device_id, msg_dict)

def request_name_firmware_version(can, gtw_device_id, msg_dict):
    """
    Sends a request for device names and firmware versions and waits for the
    responses from every device on the bus.

    Returns tuple of dicts of device IDs to names and IDs to versions
    """
    # TODO should we make a device class[] instead of dictionaries?
    device_names = {}
    device_versions = {}

    message_id = msg_dict[REQUEST_NAME_FIRMWARE_VERSION_MSG]
    version_id = msg_dict[FIRMWARE_VERSION_MSG]
    name_id = msg_dict[NAME_MSG]

    can_id = can_driver.build_can_id(gtw_device_id, message_id)
    can.send(can_id)

    try:
        while True:
            can_id, dlc, data = can.receive()
            device_id, message_id = can_driver.dissect_can_id(can_id)

            if message_id == name_id:
                device_names[device_id] = data
            elif message_id == version_id:
                device_versions[device_id] = data

    except:
        # Break out of while loop on timeout, no more devices sending on bus.
        pass

    # TODO error checking on unequal length of both dicts
    # thoughts: name required, version isn't. special request to device missing info.
    # if len(device_names) != len(device_versions):
    #     log_error()

    return device_names, device_versions

def request_data_types(can, gtw_device_id, msg_dict):
    """
    Sends a request for device data types and waits for the responses from every
    device on the bus. Data types include name and unit for each position.

    Returns dict of device id to dict of position with list of name, value
    """
    device_data_types = defaultdict(dict)

    message_id = msg_dict[REQUEST_DEVICE_DATA_TYPES_MSG]
    data_type_id = msg_dict[DATA_TYPE_MSG]

    can_id = can_driver.build_can_id(gtw_device_id, message_id)
    can.send(can_id)

    try:
        while True:
            can_id, data_length_code, data = can.receive()
            device_id, message_id = can_driver.dissect_can_id(can_id)

            if message_id != data_type_id:
                continue

            # 1st byte is position, 2nd is name (1) or unit (0), 3-8 are value.
            data_bytes = list(data)
            position = data_bytes[0]
            name_vs_unit = data_bytes[1]
            value = data_bytes[2:]

            # True for name, false for unit.
            # Name will always come before the corresponding unit.
            if name_vs_unit:
                device_data_types[device_id][position] = [value]
            else:
                device_data_types[device_id][position].append(value)

    except:
        # Break out of while loop on timeout, no more devices sending on bus.
        pass

    return device_data_types

def request_transmit_data(can, gtw_device_id, msg_dict):
    """
    Send a message telling all devices to begin transmitting their data.
    """
    message_id = msg_dict[REQUEST_TRANSMIT_DATA_MSG]

    can_id = can_driver.build_can_id(gtw_device_id, message_id)
    can.send(can_id)

def poll_can(can, inv_dev_dict, inv_msg_dict):
    can.sock.settimeout(None)
    local_logger = logger.LocalLogger("./log.csv")
    while True:
        can_id, _, data = can.receive()
        device_id, message_id = can_driver.dissect_can_id(can_id)
        device = inv_dev_dict[device_id]
        message_name = inv_msg_dict[message_id]
        message = "%s,%s,%s" % (device, message_name, list(data))
        local_logger.log_message(message)

def main():
    header_parser = cHeaderParser.CHeaderParser()
    (
        dev_dict,
        inv_dev_dict,
        msg_dict,
        inv_msg_dict,
    ) = header_parser.parse(CAN_MESSAGES_HEADER_PATH)
    can = init_can()
    init_bus(can, dev_dict, msg_dict)
    poll_can(can, inv_dev_dict, inv_msg_dict)
    return 0

if __name__ == '__main__':
    sys.exit(main())
