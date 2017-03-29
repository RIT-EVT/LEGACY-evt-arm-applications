#!python3

"""
"""

import re

__regex_pattern__ = re.compile(r""" SG_ (?P<name>.*) : (?P<start_bit>.*)\|(?P<length>.*)@(?P<format>[0-1])(?P<type>[+-]) \((?P<factor>.*),(?P<offset>.*)\) \[(?P<min>.*)\|(?P<max>.*)\] "(?P<unit>.*) Vector_XXX""")


class CANDatabase():
    """
    Object to hold all CAN messages in a network as defined by the DBC file.
    """

    # Private Properties
    _name = ""
    _dbcPath = ""
    _comment = ""
    _messages = list()
    _txNodes = list()
    _extended = False
    _attributes = list()


    def __init__(self, dbcPath):
        """
        Constructor for the CAN Database.

        Arguments:
         - dbcPath: The filepath to .dbc file.
        """
        self._dbcPath = dbcPath

        return self

    def Load(self):
        """
        Opens the DBC file and parses its contents.
        """
        try:
            file = open(_dbcPath)
        except OSError:
            print("Invalid filepath specified.")
            return

        building_message = False

        for line in file:
            if line[0:4] == "BU_:":
                _parseTransmittingNodes(line)
            elif line[0:3] == "BO_":
                can_msg = _parseMessageHeader(line)
                building_message = True
            elif line[0:4] == " SG_" and building_message:
                can_msg.AddSignal(_parseSignalEntry(line))
            elif line == "":
                if building_message:
                    building_message = False
                    self._messages += [can_msg]
                    can_msg = None
            elif line[0:3] == "CM_":
                _parseComment(line)
            # elif line[0:4] == "VAL_":
            # add attribute related lines

        return self

    def Name(self):
        """
        Gets the CAN Database's name.
        """
        return _name

    def Messages(self):
        """
        Gets the list of CANMessage objects.
        """
        return _messages

    def _parseTransmittingNodes(self, line):
        """
        Takes a string and parses the name of transmitting nodes in the CAN bus
        from it.
        """
        items = line.split(' ')
        for each in items:
            if each == "BU_:":
                pass
            else:
                self._txNodes += [each]

        return

    def _parseMessageHeader(self, line):
        """
        Creates a signal-less CANMessage object from the header line.
        """
        items = line.split(' ')
        # converts to an integer from the hexadecimal number
        msg_id = int(items[1], 16)
        msg_name = items[2][:-1] # splices off the last character which is a ':'
        msg_dlc = int(items[3])
        msg_tx = items[4]

        return CANMessage(msg_id, msg_name, msg_dlc, msg_tx)

    def _parseSignalEntry(self, line):
        """
        Creates a CANSignal object from DBC file information.

        The Regex used is compiled once in order to save time for the numerous
        signals being parsed.
        """
        result = __regex_pattern__.match(line)
