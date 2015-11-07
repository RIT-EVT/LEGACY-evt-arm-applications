
from collections import defaultdict

class Device():
    """
    A device found on the CAN bus during the bus initialization sequence.
    """

    def __init__(self, device_id, name):
        self.id = device_id
        self.name = name
        self.version = None
        self.data_types = defaultdict(dict)

    def set_version(self, version):
        self.version = version

    def add_data_name(self, position, name):
        self.data_types[position].name = name

    def add_data_unit(self, position, unit):
        self.data_types[position].unit = unit

    def __str__(self):
        return "Device: ID=%s, Name=%s, Version=%s, Data Types=%s" % (
            self.id, self.name, self.version, self.data_types
        )
