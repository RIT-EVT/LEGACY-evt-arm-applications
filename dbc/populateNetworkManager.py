#! python3
"""
    File:    populateNetworkManager.py
    Created: 4/2/2017
"""

import dbcParser


def generateStructDefinition(message):
    """
    Generates a string containing information on the organization of the
    signals as members of a packed bitfield struct.

    Arguments:
     - message: A CANMessage object to generate a struct from.

    Returns:
    A string to be inserted into the network manager files.
    """
    pass


def generatePackagingFunction(message):
    """
    Generates a function definition and declaration from a CAN message for
    packing data into a CAN data frame.
    """
    pass


def main():
    """
    Calls the DBC parser and then uses the resulting CANDatabase object to
    generate sections of the Network Manager firmware.
    """
    pass

if __name__ == "__main__":
    main()
