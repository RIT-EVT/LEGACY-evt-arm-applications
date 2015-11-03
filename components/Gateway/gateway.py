#!/usr/bin/env python3

"""
This is the main entry file for the Gateway. It performs all initialization
required and begins the application.
"""

import os
import sys

import c_header_parser
import dev_can
import logger

from collections import defaultdict

from device import Device
from message_constants import *

def init_can(gtw_device_id):
    return dev_can.DeviceCan(gtw_device_id)

def init_bus(can, header):
    """
    https://wiki.rit.edu/display/EVT/CAN+Bus#CANBus-Exampleflow:
    """
    # TODO move these to separate file, either bus_initializer or bus_master, or both

    # Request name and firmware version of devices on bus.
    devices = request_name_firmware_version(can, header)

    # Request name and units of data of devices on bus.
    device_data_types = request_data_types(can, header, devices)

    # Tell devices they can start transmitting.
    request_transmit_data(can, header)

    for dev in devices.itervalues():
        print(dev)
    return devices

def request_name_firmware_version(can, header):
    """
    Sends a request for device names and firmware versions and waits for the
    responses from every device on the bus.

    Returns dict of device objects.
    """

    devices = {}

    message_id = header.get_message_id(REQUEST_NAME_FIRMWARE_VERSION_MSG)
    version_id = header.get_message_id(FIRMWARE_VERSION_MSG)
    name_id = header.get_message_id(NAME_MSG)

    can.send(message_id)

    try:
        while True:
            device_id, message_id, _, data = can.receive()

            if message_id == name_id:
                devices[device_id] = Device(device_id, data)
            elif message_id == version_id:
                devices[device_id].set_version(data)

    except:
        # Break out of while loop on timeout, no more devices sending on bus.
        pass

    # TODO error checking on unequal length of both dicts
    # thoughts: name required, version isn't. special request to device missing info.
    # if len(device_names) != len(device_versions):
    #     log_error()

    return devices

def request_data_types(can, header, devices):
    """
    Sends a request for device data types and waits for the responses from every
    device on the bus. Data types include name and unit for each position.

    Updates the devices dictionary.
    """

    # Send the request
    message_id = header.get_message_id(REQUEST_DEVICE_DATA_TYPES_MSG)
    data_type_id = header.get_message_id(DATA_TYPE_MSG)

    can.send(message_id)

    try:
        # Wait for a response from all devices
        while True:
            device_id, message_id, _, data = can.receive()

            if message_id != data_type_id:
                continue

            # 1st byte is position, 2nd is name (1) or unit (0), 3-8 are value.
            data_bytes = list(data)
            position = data_bytes[0]
            name_vs_unit = data_bytes[1]
            value = data_bytes[2:]

            # True for name, false for unit.
            # Name should always come before the corresponding unit.
            if name_vs_unit:
                devices[device_id].add_data_name(value)
            else:
                devices[device_id].add_unit_name(value)

    except:
        # Break out of while loop on timeout, no more devices sending on bus.
        pass

    return

def request_transmit_data(can, header):
    """
    Send a message telling all devices to begin transmitting their data.
    """
    message_id = header.get_message_id(REQUEST_TRANSMIT_DATA_MSG)
    can.send(message_id)

def poll_can(can, header):
    # TODO Don't break the encapsulation of these layers with the timeout
    can.io.sock.settimeout(None)
    local_logger = logger.LocalLogger("./log.csv")
    while True:
        device_id, message_id, _, data = can.receive()
        device_name = header.get_device_name(device_id)
        message_name = header.get_message_name(message_id)
        message = "%s,%s,%s" % (device_name, message_name, list(data))
        print(message)
        local_logger.log_message(message)

def main():
    header = c_header_parser.CHeader()
    header.parse(CAN_MESSAGES_HEADER_PATH)
    can = init_can(header.get_device_id(GTW_DEV))
    devices = init_bus(can, header)
    poll_can(can, header)
    return 0

if __name__ == '__main__':
    sys.exit(main())
