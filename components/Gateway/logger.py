import shutil
import socket
import sys

fpath = 'log.txt'

def storeToFlash(sdfname):
	sdfname = '/media/card/' + sdfname
	shutil.copy(fpath, sdfname)
	return

def initLogger(fpath,s)
	print("Intializing Logger")
	global fname = argv[1]
	return

def send(s, msg):
	print("sending")
	return s.send(msg)

def receive(s, buf_size):
	print("receiving")
	msg, addr = s.recvfrom(buf_size)
	return msg, addr
