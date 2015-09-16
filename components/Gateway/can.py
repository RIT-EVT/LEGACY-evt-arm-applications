#!/usr/bin/env python

import socket
import struct
import sys

#from encoder import convert_to_bytes

# Hardware CAN interface defaults to can0
DEFAULT_CAN_IFACE = "can0"

# Default buffer size for receiving a message
DEFAULT_RECV_BUFSIZE = 16

# CAN frame packing/unpacking (see `struct can_frame` in <linux/can.h>)
# https://docs.python.org/3/library/struct.html#format-characters
CAN_FRAME_FMT = "=IB3x8s"

class CanDriver:
    """
    Abstracts away the IO layer of CAN on the BeagleBone Black.
    Currently this only supports the standard frame format (11 bit ID).
    """

    def __init__(self, iface=DEFAULT_CAN_IFACE, sock=None):
        """
        Create a raw socket and bind it to the given CAN interface.
        """
        if not sock:
            self.sock = socket.socket(socket.AF_CAN, socket.SOCK_RAW, socket.CAN_RAW)
            self.sock.bind((iface,))
        else:
            self.sock = sock

    def send(self, id, data):
        """
        Construct a CAN frame out of the id and data and send it.
        """
        #TODO ensure that all data has been sent and redeliver if not (see https://docs.python.org/2/howto/sockets.html#socket-howto)
        #  or use sendall but that doesn't let us know how much was sent on error
        #TODO incorporate build_message after that is working???
        bytes_sent = self.sock.send(build_can_frame(id, data))

    def receive(self, bufsize=DEFAULT_RECV_BUFSIZE):
        """
        Blocks execution until a message is received over the CAN interface.
        This message is then dissected into its id, data length, and data.
        """
        cf = self.sock.recv(bufsize)
        # TODO test for can frame receiving nothing, meaning other end closed
        can_id, can_dlc, data = dissect_can_frame(cf)
        return (can_id, can_dlc, data)


# TODO this is unused, what was Kevin doing with it? example only receives and repacks same data
# it needs to be tested to see what is happening, completed, and tested again
def build_message(msgId):
    """
    CAN message contains 11 bit ID, 4 bit data length code, 8 bytes data
    """
    can_id = ['0'] * 11 # array of size 11 full of '0'
    bin_msg_id_list = [str(x) for x in bin(msgId)[2:]] # convert msgId to binary and put each char into array
    can_id[10-len(bin_msg_id_list):] = bin_msg_id_list # set end of can_id as bin_msg_id_list
    can_id[3] = '1' # fourth character is always 1
    result = "".join(can_id) # turn into string
    return build_can_frame(result, b'\x01')

def build_can_frame(can_id, data):
    """
    Pack strings into C struct binary data.
    """
    #data_bytes = convert_to_bytes(data)
    data_bytes = data
    can_dlc = len(data_bytes)
    return struct.pack(CAN_FRAME_FMT, can_id, can_dlc, data_bytes)

def dissect_can_frame(frame):
    """
    Unpack C struct binary data into strings.
    """
    can_id, can_dlc, data = struct.unpack(CAN_FRAME_FMT, frame)
    return (can_id, can_dlc, data[:can_dlc])

def main():
    """
    Sample program to test send and receive.
    """
    can_interface = None
    if len(sys.argv) == 2:
        can_interface = sys.argv[1]
    else:
        can_interface =  DEFAULT_CAN_IFACE
        print('CAN device name (can0, slcan0, etc.) not provided, default is %s' %
            DEFAULT_CAN_IFACE)

    can = CanDriver(can_interface)

    while True:
        print('Waiting to receive CAN frame')
        cf = can.sock.recv(16)
        print('CAN frame: %s' % cf)
        can_id, can_dlc, data = dissect_can_frame(cf)
        print('can id: %s; hex: %s' % (can_id, hex(can_id)))
        devId = can_id
        devId = devId >> 7
        msgId = can_id & int(127)
        print('device id: %s; hex: %s' % (devId, hex(devId)))
        print('message id: %s; hex: %s' % (msgId, hex(msgId)))
        print('data length: %s; hex: %s' % (can_dlc, hex(can_dlc)))
        print('data: %s; decimal: %s' % (data, list(data)))

        # Parse C Header to get msg dictionary
        # import cHeaderParser
        # devToHex, hexToDev, msgToHex, hexToMsg = cHeaderParser.parse(
        #     '../../shared/CANInterface/CANMessages.h')
        #
        # plainTextDev = hexToDev[devId]
        # plainTextMsg = hexToMsg[msgId]
        # print('Received: %s from %s', plainTextMsg, plainTextDev)
        # print('Received: can_id=%x, can_dlc=%x, data=%s' % dissect_can_frame(cf))

        try:
            print('Forwarding received CAN frame')
            can.sock.send(cf)
        except socket.error:
            print('Error forwarding CAN frame')

        try:
            print("Sending new CAN frame")
            can.sock.send(build_can_frame(0x01, b'F\x02\x03\x04\x05'))
        except socket.error:
            print('Error sending CAN frame')


if __name__ == "__main__":
    sys.exit(main())
