#!/usr/bin/python
import os

if (os.name == "posix"):
	os.system("/opt/microchip/mplabx/mplab_ide/bin/prjMakefilesGenerator.sh components/BMS")
	os.chdir("components/BMS")
	os.system("make")