#!/usr/bin/env python3

import sys
import re

# Regex pattern to find the end of Device ID section
END_DEV_ID_PATTERN = "^//end DEVIDs"

# Regex pattern to find #define macros
DEFINE_MACRO_PATTERN = "^#define\s+([A-Z0-9_]+)\s+([a-zA-Z0-9_]+)"

class CHeader:

    def __init__(self):
        self.reset()

    def parse(self, fname):
        self.reset()

        # Start with Device IDs
        dev_id_section = True

        with open(fname, "r") as f:
            for line in f:
                # Check if Device ID section is over and switch to Message IDs
                end_dev_line = re.search(END_DEV_ID_PATTERN, line)
                if end_dev_line:
                    dev_id_section = False
                    continue

                # Check line for #define
                match = re.search(DEFINE_MACRO_PATTERN, line)
                if match:
                    _, name, value = match.group().split()
                    if dev_id_section:
                        self.dev_name_to_id[name] = int(value, 16);
                    else:
                        self.msg_name_to_id[name] = int(value, 16);

        self.dev_id_to_name = {v: k for k, v in self.dev_name_to_id.items()}
        self.msg_id_to_name = {v: k for k, v in self.msg_name_to_id.items()}

    def get_device_id(self, name):
        return self.dev_name_to_id[name]

    def get_device_name(self, number):
        return self.dev_id_to_name[number]

    def get_message_id(self, name):
        return self.msg_name_to_id[name]

    def get_message_name(self, number):
        return self.msg_id_to_name[number]

    def reset(self):
        self.dev_name_to_id = {}
        self.msg_name_to_id = {}
        self.dev_id_to_name = {}
        self.msg_id_to_name = {}


def main():
    header_filename = None
    if len(sys.argv) == 2:
        header_filename = sys.argv[1]
    else:
        header_filename = "../../shared/CANInterface/CANMessages.h"
        print('Header file not provided, default is %s' % header_filename)

    parser = CHeader()
    parser.parse(header_filename)

    for k,v in parser.dev_name_to_id.items():
        print(k, v)
    for k,v in parser.msg_name_to_id.items():
        print(k, v)
    for k,v in parser.dev_id_to_name.items():
        print(k, v)
    for k,v in parser.msg_id_to_name.items():
        print(k, v)

if __name__ == "__main__":
    sys.exit(main())
