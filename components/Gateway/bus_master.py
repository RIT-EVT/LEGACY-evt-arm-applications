
import bus_initializer
import can_message
import io_can

class BusMaster:
    """
    Manages the CAN bus and all communications across it.
    """

    def __init__(self, id, header, logger = None):
        self.id = id
        self.header = header
        self.logger = logger

        self.can = io_can.IOCan()
        self.message_factory = can_message.MessageFactory(id)

    def init_bus(self):
        self.devices = bus_initializer.bus_initialization_sequence(
            self.can,
            self.header,
            self.message_factory
        )

        for _, device in self.devices.items():
            print(device)

    def listen(self):
        self.can.set_timeout(None)

        while True:
            message = self.can.receive()
            device_name = self.header.get_device_name(message.device_id)
            message_name = self.header.get_message_name(message.message_id, message.device_id)
            line = "%s,%s,%s" % (device_name, message_name, list(message.data))
            print(line)
            self.logger.log_message(line)
