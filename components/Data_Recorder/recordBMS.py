import Adafruit_BBIO.UART as UART
import getopt
import serial
import sys
from time import sleep

BAUDRATE = 57600
SERIALPORT = "/dev/ttyO1"

"""
Gets and builds the expected data from each device
The first value is the device ID and the rest are the schema names
"""
def BuildSchema(ser, data, numDevices):
	ser.write("init devices")
	line = ""
	for i in range(numDevices):
		line = ser.readline()
		line = line.split(" ")
		data[line[0]] = []
		for j in range(1, len(line)):
			data[line[0]].append([line[j]])


"""
Adds serial input to the data storage
The first value is the device ID and the rest are the actual values
"""
def ParseSerial(data, line):
	line = line.split()
	for i in range(1, len(line)):
		data[line[0]][i].append(line[i])

def main(argv=None):
	# Parse command line arguments
	if argv = None:
		argv = sys.argv
	try:
		argv = sys.argv[1:] # test
	except getopt.error, msg:
		print msg
		return 2

	# Configuration
	UART.setup("UART1")
	ser = serial.Serial(port = SERIALPORT, baudrate=BAUDRATE)

	numDevices = argv[1] # get from cmd line input
	filename = argv[2] # get from cmd line input
	log = open(filename, 'w')
	# data is a dictionary of deviceId keys
	# each value is a 2d array with the first index
	# of each array as the value type and the restare the values that come in
	data = {}

	# Open serial port
	ser.close()
	ser.open()
	if ser.isOpen():
		print("Serial connection opened")
	else:
		print("Unable to open serial connection")
		return 1

	BuildSchema(ser, data)

	# Main loop
	while ser.isOpen():
		ser.write("req")
		line = ser.readline()
		ParseSerial(data, line)
		print line
		log.write(line + '\n')
		sleep(10)

	ser.close()

	# Eventually, you'll want to clean up, but leave this commented for now, 
	# as it doesn't work yet
	#UART.cleanup()
	return 0

if __name__ == "__main__":
	sys.exit(main())