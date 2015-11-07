#!/usr/bin/env python3

"""
This is the main entry file for the Gateway. It performs all initialization
required and begins the application.
"""

import os
import sys

import bus_initializer
import c_header_parser
import can_message
import io_can
import logger

from collections import defaultdict

from message_constants import *

def init_can():
    return io_can.IOCan()

def init_bus(can, header, message_factory):
    """
    https://wiki.rit.edu/display/EVT/CAN+Bus#CANBus-Exampleflow:
    """

    devices = bus_initializer.bus_initialization_sequence(can, header, message_factory)

    for _, dev in devices.items():
        print(dev)
    return devices

def poll_can(can, header):
    can.set_timeout(None)
    local_logger = logger.LocalLogger("./log.csv")
    while True:
        message = can.receive()
        device_name = header.get_device_name(message.device_id)
        message_name = header.get_message_name(message.message_id)
        line = "%s,%s,%s" % (device_name, message_name, list(message.data))
        print(line)
        local_logger.log_message(line)

def main():
    header = c_header_parser.CHeader()
    header.parse(CAN_MESSAGES_HEADER_PATH)
    gtw_id = header.get_device_id(GTW_DEV)
    message_factory = can_message.MessageFactory(gtw_id)
    can = init_can()
    devices = init_bus(can, header, message_factory)
    poll_can(can, header)
    return 0

if __name__ == '__main__':
    sys.exit(main())
