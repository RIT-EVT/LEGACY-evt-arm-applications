#!/usr/bin/env python

import can
import cHeaderParser
import datetime
import sys
import threading

# BMS_1 Device ID
BMS_1 = 0x6
# Cell_01 Message ID
DATA_01 = 0x11
# Buffer flush frequency
FLUSH_RATE = 50
# Log file name
LOG_NAME = "log.csv"

# Store the messages received over CAN
data_buffer = []
# Row count for the data buffer
rows = 0

def store_message(line, buffer, rows):
    """
    Record the CAN message in memory and trigger a flush if needed
    """
    buffer.append(line)

    rows += 1
    if(rows >= FLUSH_RATE):
        copy = list(buffer)
        buffer = []
        thread = threading.Thread(
            target = flush_buffer,
            args = (copy,)
        )
        thread.daemon = True
        thread.start()
    return buffer

def flush_buffer(buffer):
    """
    Write contents of the message buffer to disk
    """
    print(buffer)
    # TODO keep file handle open during program execution
    file = open(LOG_NAME, 'a')
    for line in buffer:
        file.write(line + "\n")
    file.close()

can_interface = None
if len(sys.argv) == 2:
    can_interface = sys.argv[1]
else:
    can_interface =  can.DEFAULT_CAN_IFACE
    print('CAN device name (can0, slcan0, etc.) not provided, default is %s' %
        can_interface)

driver = CanDriver(can_interface)

# Parse C Header to get message dictionary
devToHex, hexToDev, msgToHex, hexToMsg = cHeaderParser.parse('../../shared/CANInterface/CANMessages.h')

# Main loop to recieve messages over CAN
line = ["timestamp", "devId", "msgId", "data"]
while True:
    print('Waiting for next device message')
    cf, addr = driver.sock.recvfrom(16)
    print("Received frame: {0} from address: {1}".format(cf, addr))
    can_id, can_dlc, data = can.dissect_can_frame(cf)
    print("CAN_Id_hex: {0}".format(hex(can_id)))
    devId = can_id
    devId = devId >> 7
    msgId = can_id & int(127)
    print("Dev_Id_hex: {0}".format(hex(devId)))
    print("Msg_Id_hex: {0}".format(hex(msgId)))
    print("Dev_Id_txt: {0}".format(hexToDev[devId]))
    print("Msg_Id_txt: {0}".format(hexToMsg[msgId]))

    assert(devId is BMS_1) # Only talking to BoS BMS for the race

    # The messages come in order starting with DATA_01 and use the same time
    if msgId is DATA_01:
        data_buffer = store_message(",".join(line), data_buffer, rows)
        rows += 1
        timestamp = str(datetime.datetime.now())
        line = [timestamp]
    # DEREK CHECK HERE FOR DATA OUTPUT
    if True:
        line.append(str(int.from_bytes(data, byteorder='big')))
    else:
        line.append(hexToDev[devId])
        line.append(str(msgId))
        line.append(str(data))
