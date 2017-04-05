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
    spaces_for_tab = "    "  # 4 spaces instead of tab character

    # start with the top line, easy peasy
    type_name = "io_network_" + message.Name() + "_S"
    typedef_str = "typedef enum " + type_name + "\n{\n"


    for signal in message:
        member_str = spaces_for_tab
        # figure out the type required
        if signal.SignType() == '+' and signal.Length() <= 8:
            member_str += "int8_t "
        elif signal.SignType() == '+' and signal.Length() <= 16:
            member_str += "int16_t "
        elif signal.SignType() == '+':
            member_str += "int32_t "
        elif signal.SignType() == '-' and signal.Length() <= 8:
            member_str += "uint8_t "
        elif signal.SignType() == '-' and signal.Length() <= 16:
            member_str += "uint16_t "
        elif signal.SignType() == '-':
            member_str += "uint32_t "
        else:
            print("The sign of the signal {0} is unknown.", signal.Name())
        # add signal name, colon, length, semicolon
        member_str += (signal.Name().lower() + ":" + str(signal.Length()) + ";\n")
        typedef_str += member_str

    typedef_str += "} " + type_name + ";"

    return (typedef_str, type_name)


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
        if '.dbc' in arg:
            dbc_file_path = arg
            break

    if dbc_file_path == '':
        print("No file path for the DBC file specified.")
        return

    candb = CANDatabase(dbc_file_path).Load()

    for message in candb:
        generateStructDefinition(message)
        # make dem processing fcns

    # insert into appropriate positions in files


if __name__ == "__main__":
    main(sys.argv[1:])
