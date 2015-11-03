#!/usr/bin/env python3

"""
This is the main entry file for the Gateway. It performs all initialization
required and begins the application.
"""

import os
import sys

import bus_initializer
import c_header_parser
import dev_can
import logger

from collections import defaultdict

from message_constants import *

def init_can(gtw_device_id):
    return dev_can.DeviceCan(gtw_device_id)

def init_bus(can, header):
    """
    https://wiki.rit.edu/display/EVT/CAN+Bus#CANBus-Exampleflow:
    """

    devices = bus_initializer.bus_initialization_sequence(can, header)

    for dev in devices.itervalues():
        print(dev)
    return devices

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
