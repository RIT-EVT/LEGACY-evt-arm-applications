#!/usr/bin/env python3

"""
A mock CAN device to test the Gateway while connected to loopback. It responds
to the Gateway's initialization sequence then continuously transmits data.

To test, firsts run this, then run the main Gateway file.
"""

import random
import os
import sys
import time

PARENT_FOLDER = os.path.join(
    os.path.dirname(os.path.realpath(__file__)),
    "..",
)
sys.path.append(PARENT_FOLDER)

import dev_can
import c_header_parser

from message_constants import *

MOCK_DEVICE_ID = 0xF
MOCK_NAME = "MOCK_DEV"
MOCK_VERSION = "1.00"
MOCK_DATA_NAME = b'\x01\x01test0'
MOCK_DATA_UNIT = b'\x01\x00testmV'
DATA_MESSAGE_NAME = "DS_DATA_START"

def init_can(device_id):
    return dev_can.DeviceCan(device_id)

def init_bus(can, header):
    """
    https://wiki.rit.edu/display/EVT/CAN+Bus#CANBus-Exampleflow:
    """

    # Send name and firmware version of this device.
    send_name_firmware_version(can, header)

    # Send name and units of data for this device.
    send_data_types(can, header)

    # Continuously transmit data.
    transmit_data(can, header)

def send_name_firmware_version(can, header):
    """
    After receiving a request for the device name and firmware version, sends
    the name and version of this device.
    """

    request_message_id = header.get_message_id(REQUEST_NAME_FIRMWARE_VERSION_MSG)

    name_id = header.get_message_id(NAME_MSG)
    version_id = header.get_message_id(FIRMWARE_VERSION_MSG)

    while True:
        _, message_id, _, _ = can.receive()

        if message_id != request_message_id:
            continue

        print("Sending name")
        can.send(name_id, MOCK_NAME)
        print("Sending version")
        can.send(version_id, MOCK_VERSION)
        return

def send_data_types(can, header):
    """
    Sends data types after receiving the request for them.
    """

    request_message_id = header.get_message_id(REQUEST_DEVICE_DATA_TYPES_MSG)

    data_type_id = header.get_message_id(DATA_TYPE_MSG)

    while True:
        _, message_id, _, _ = can.receive()

        if message_id != request_message_id:
            continue

        print("Sending data name")
        can.send(data_type_id, MOCK_DATA_NAME)
        print("Sending data unit")
        can.send(data_type_id, MOCK_DATA_UNIT)
        return

def transmit_data(can, header):
    """
    Wait until there is a request to start transmitting data, then transmit
    random test data from this device continuously.
    """

    request_message_id = header.get_message_id(REQUEST_TRANSMIT_DATA_MSG)

    while True:
        _, incoming_message_id, _, _ = can.receive()

        if incoming_message_id == request_message_id:
            break

    message_id = header.get_message_id(DATA_MESSAGE_NAME)

    while True:
        data = random.randint(0, 511)

        print("Sending data: %d" % data)
        can.send(message_id, data)
        time.sleep(1) # 1 second

def main():
    header = c_header_parser.CHeader()
    header.parse(CAN_MESSAGES_HEADER_PATH)
    can = init_can(MOCK_DEVICE_ID)
    can.io.sock.settimeout(None)
    init_bus(can, header)
    return 0

if __name__ == '__main__':
    main()
