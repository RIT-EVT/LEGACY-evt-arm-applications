
import io_can

# 11 bit CAN ID field composed of 4 bit Device ID and 7 bit Message ID
CAN_ID_BITS = 11
DEVICE_ID_BITS = 4
MESSAGE_ID_BITS = 7

# Message ID mask, AND to erase all but least 7 bits 00001111111
MESSAGE_ID_MASK = 127

class DeviceCan():
    """
    Abstracts away the Device layer of CAN for the Gateway.
    """

    def __init__(self, device_id, io_layer = None):
        self.device_id = device_id
        self.io = io_layer if io_layer else io_can.IOCan()

    def send(self, message_id, data = 0):
        # TODO split messages that are too large for one frame
        can_id = build_can_id(self.device_id, message_id)
        self.io.send(can_id, data)

    def receive(self):
        can_id, dlc, data = self.io.receive()
        dev_id, msg_id = dissect_can_id(can_id)
        return dev_id, msg_id, dlc, data


def build_can_id(dev_id, msg_id):
    """
    Merges a 4 bit device ID with the 7 bit message ID to create an 11 bit ID.
    Message bits are in format: DDDDMMMMMMM

    Works by shifting the device bits into place then bit OR the message bits.

    Returns the 11 bit can ID.
    """
    can_id = dev_id << MESSAGE_ID_BITS
    can_id = can_id | msg_id

    return can_id

def dissect_can_id(can_id):
    """
    Splits an 11 bit CAN ID into a 4 bit device ID and 7 bit message ID.
    Message bits are in format: DDDDMMMMMMM

    Message ID retrieved by masking away the first 4 bits. Device ID retrieved
    by shifting away to the right the message ID bits.

    Returns tuple of 4 bit device ID and 7 bit message ID as numbers.
    """
    msg_id = can_id & MESSAGE_ID_MASK
    dev_id = can_id >> MESSAGE_ID_BITS

    return dev_id, msg_id
