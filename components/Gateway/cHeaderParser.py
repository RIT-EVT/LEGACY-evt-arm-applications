import sys
import re

def parse(fname):
        msgDict = {}
        devDict = {}
        endDevId = 0
        with open(fname) as f:
                for line in f:
                        edi = re.search('^//end DEVIDs', line, re.M|re.I)
                        if edi is not None:
                                endDevId = 1
                        match = re.search('^#define\s+([a-zA-Z0-9_])+\s+([a-zA-Z0-9_])+', line, re.M|re.I)
                        if match is not None:
                                pair = match.group().split()
                                if len(pair) == 3:
                                        if endDevId == 1:
                                                msgDict[pair[1]] = int(pair[2],16);
                                        else:
                                                devDict[pair[1]] = int(pair[2],16);
                inv_dev_map = {v: k for k, v in devDict.items()} 
                inv_msg_map = {v: k for k, v in msgDict.items()}
        for k,v in devDict.items():
                print(k, v)
        return devDict, inv_dev_map, msgDict, inv_msg_map	
