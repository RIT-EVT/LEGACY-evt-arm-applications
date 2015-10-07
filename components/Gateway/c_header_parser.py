import sys
import re

# Regex pattern to find the end of Device ID section
END_DEV_ID_PATTERN = "^//end DEVIDs"

# Regex pattern to find #define macros
DEFINE_MACRO_PATTERN = "^#define\s+([A-Z0-9_]+)\s+([a-zA-Z0-9_]+)"

class CHeaderParser:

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
                        self.dev_dict[name] = int(value, 16);
                    else:
                        self.msg_dict[name] = int(value, 16);

        self.inv_dev_dict = {v: k for k, v in self.dev_dict.items()}
        self.inv_msg_dict = {v: k for k, v in self.msg_dict.items()}

        return self.get_results()

    def reset(self):
        self.dev_dict = {}
        self.msg_dict = {}
        self.inv_dev_dict = {}
        self.inv_msg_dict = {}

    def get_results(self):
        return self.dev_dict, self.inv_dev_dict, self.msg_dict, self.inv_msg_dict


def main():
    header_filename = None
    if len(sys.argv) == 2:
        header_filename = sys.argv[1]
    else:
        header_filename = "../../shared/CANInterface/CANMessages.h"
        print('Header file not provided, default is %s' % header_filename)

    parser = CHeaderParser()
    parser.parse(header_filename)

    for k,v in parser.dev_dict.items():
        print(k, v)
    for k,v in parser.msg_dict.items():
        print(k, v)
    for k,v in parser.inv_dev_dict.items():
        print(k, v)
    for k,v in parser.inv_msg_dict.items():
        print(k, v)

if __name__ == "__main__":
    sys.exit(main())
