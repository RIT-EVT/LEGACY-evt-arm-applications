#! python3
"""
    File:    populateNetworkManager.py
    Created: 4/2/2017
"""

import sys
import dbcParser


spaces_for_tab = "    "  # 4 spaces instead of tab character


def generateStructDefinition(message):
    """
    Generates a string containing information on the organization of the
    signals as members of a packed bitfield struct.

    Arguments:
     - message: A CANMessage object to generate a struct from.

    Returns:
    A tuple containing a string to be inserted into the network manager files
    and a string of the newly created struct name.
    """

    # start with the top line, easy peasy
    type_name = "io_network_" + message.Name() + "_S"
    typedef_str = "typedef enum " + type_name + "\n{\n"


    for signal in message:
        member_str = spaces_for_tab
        # figure out the type required
        # In theory for our compiler the type may not matter since we're
        # the size directly. But... Just to be safe:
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
            member_str += "uint32_t "
        # add signal name, colon, length, semicolon
        member_str += (signal.Name().lower() + ":" + str(signal.Length()) + ";\n")
        typedef_str += member_str

    typedef_str += "} " + type_name + ";\n"

    return (typedef_str, type_name)


def generatePackagingFunction(message, function_header):
    """
    Generates a function definition and declaration from a CAN message for
    packing data into a CAN data frame.
    """

    func_str = function_header + "\n" + "{" + "\n"

    # let's deal with the message's DLC and ID first
    func_str += spaces_for_tab + "message->numBytes = " + str(message.DLC()) + ";\n"
    func_str += spaces_for_tab + "message->address = " + str(message.CANID()) + ";\n"
    func_str += "\n"

    # now onto the meat of the algorithm
    message.Signals().sort()  # sorts the messages from least to greatest by start bit
    signal_lst = message.Signals()

    bits_left_in_elem = 8
    bits_to_take = 0
    bits_taken = 0
    src_var_name = "*data"
    signal_number = 0
    current_signal = signals_lst[0]
    bits_left_in_signal = current_signal.Length()
    op_str = list()

    for i in range(0, message.DLC()):
        op_str = []
        line_str = spaces_for_tab + "message->data[" + str(i) + "] = "
        bits_left_in_elem = 8

        while(bits_left_in_elem > 0):
            if bits_left_in_signal <= bits_left_in_elem:
                op_str += ["((" + src_var_name + "." + current_signal.Name() + " & " +
                           getBitMaskString(bits_left_in_signal) + ") << " +
                           str(bits_left_in_elem - bits_left_in_signal)]
                bits_left_in_elem -= bits_left_in_signal
                signal_number += 1
                current_signal = signal_lst[signal_number]
                bits_left_in_signal = current_signal.Length()
            else:
                op_str = ["((" + src_var_name + "." + current_signal.Name() + " >> " +
                          str(bits_left_in_signal - bits_left_in_elem) + ") & 0xff)"]
                bits_left_in_signal -= bits_left_in_elem
                bits_left_in_elem = 0

        for j in range(0, len(op_str)):
            line_str += op_str[j]
            if j == len(op_str) - 1:
                line_str += ";\n"
            else:
                line_str += " | "

        func_str += line_str
        line_str = []

    func_str += "}\n"

    return func_str


def getBitMaskString(n):
    """
    Takes a number n and returns a hexadecimal bitmask to get n LSBs from a
    byte.
    
    Arguments:
     - n (Integer): The number of LSBs to mask off.

    Returns:
    A hexadecimal string for an 8-bit number.
    """
    number = (2 ** n) - 1
    temp_hex = hex(number).lstrip('0x')
    if len(temp_hex == 1):
        temp_hex = '0x0' + temp_hex
    else:
        temp_hex = '0x' + temp_hex

    return temp_hex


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
        (msg_typedef, msg_type_name) = generateStructDefinition(message)

        packFcn_name = "package_" + message.Name()
        msg_packFcn_declaration = "void " + packFcn_name + "(" + msg_type_name +
                                  " * data, " + can_msg_structPtr +
                                  " * message);\n"
        packFcn_header = msg_packFcn_declaration.rstrip(';\n')
        
        function_def = generatePackagingFunction(message, packFcn_header)

        # insert into appropriate positions in files
        


if __name__ == "__main__":
    main(sys.argv[1:])
