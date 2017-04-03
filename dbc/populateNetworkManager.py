#! python3
"""
    File:    populateNetworkManager.py
    Created: 4/2/2017
"""

import sys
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


def main(args):
    """
    Calls the DBC parser and then uses the resulting CANDatabase object to
    generate sections of the Network Manager firmware.
    """
    dbc_file_path = ''

    for arg in args:
        if '.dbc' is in arg:
            dbc_file_path = arg
            break

    if dbc_file_path == '':
        print("No file path for the DBC file specified.")
        return

    candb = CANDatabase(dbc_file_path).Load()

    for message in candb:
        # make dem typedefs
        # make dem processing fcns

    # insert into appropriate positions in files
    

if __name__ == "__main__":
    main(sys.argv[1:])
