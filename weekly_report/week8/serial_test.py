# -*- coding: utf-8 -*-
"""
Created on Sat Oct 17 13:00:50 2020

@author: thefr
"""

import serial
ser = serial.Serial(port = 'COM8')
s = ""
if ser.isOpen():
    print('Connection success. PORT:COM5')
    #print(ser.readline())
    temperature = ser.readline().decode('ascii')[:-2]
    humidity = ser.readline().decode('ascii')[:-2]
    #print('Temperature: ' + temperature + ' F')
    #print('Relative Humidity: ' + humidity + ' %')
    
ser.close()

