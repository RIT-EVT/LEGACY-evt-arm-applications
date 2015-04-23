import cHeaderParser
import socket
import struct
import sys
 
# CAN frame packing/unpacking (see `struct can_frame` in <linux/can.h>)
can_frame_fmt = "=IB3x8s"
 
def build_can_frame(can_id, data):
        can_dlc = len(data)
        data = data.ljust(8, b'\x00')
        return struct.pack(can_frame_fmt, can_id, can_dlc, data)
 
def dissect_can_frame(frame):
        can_id, can_dlc, data = struct.unpack(can_frame_fmt, frame)
        return (can_id, can_dlc, data[:can_dlc])
 
if len(sys.argv) != 2:
        print('Provide CAN device name (can0, slcan0 etc.)')
        sys.exit(0)
 
# create a raw socket and bind it to the given CAN interface
s = socket.socket(socket.AF_CAN, socket.SOCK_RAW, socket.CAN_RAW)
s.bind((sys.argv[1],))

# Parse C Header to get msg dictionary
devToHex, hexToDev, msgToHex, hexToMsg = cHeaderParser.parse('CANMessageHeader.h') 
while True:
        print('gonna wait to receive shit')
        cf, addr = s.recvfrom(16)
        print('fdefsfe')
        print('%s %s', cf, addr)
        print('Addr=%s' % str(addr)) #This is the device on the BB
        can_id, can_dlc, data = dissect_can_frame(cf)
        print(hex(can_id))
        devId = can_id
        devId = devId >> 7
        msgId = can_id & int(127)
        print (hex(devId))
        print (hex(msgId))
        plainTextDev = hexToDev[devId]
        plainTextMsg = hexToMsg[msgId]
        print('Recived: %s from %s', plainTextMsg, plainTextDev) 
        print('Received: can_id=%x, can_dlc=%x, data=%s' % dissect_can_frame(cf))
 
        try:
                print('sending cf')
                s.send(cf)
        except socket.error:
                print('Error sending CAN frame')
 
        try:
                s.send(build_can_frame(0x01, b'\x01\x02\x03\x04\x05'))
        except socket.error:
                print('Error sending CAN frame')
