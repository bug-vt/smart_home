# -*- coding: utf-8 -*-
"""
Created on Sat Sep 26 21:07:38 2020

@author: Bug Lee
"""
import pylab as plt
import numpy as np
import math
"""
Impedance Kohm in 25 celsius degree
"""

#Relative humidity (RH)
RH_DataSheet = [30, 40, 50, 60, 70, 80, 90]
#Impedance
Z_DataSheet = [20, 80, 150, 23, 10, 4.7, 2.4]

plt.plot(RH_DataSheet, Z_DataSheet, 'ro', label='Value from datasheet')


Z = []
RH = []
for i in range(30, 50):
    Z.append(-780*math.log(i-29)/math.log(20) + 840)
    RH.append(i)
for i in range(50, 70):
    Z.append(-50*math.log(i-49)/math.log(20) + 60)
    RH.append(i)
for i in range(70, 91):
    Z.append(-7.6*math.log(i-69)/math.log(20) + 10)
    RH.append(i)
    
#plt.plot(RH, Z, label='Approximate equation')
#plt.yscale("log", basey=10)
plt.title('HS12SP characteristics')
plt.xlabel('Humidity[%RH]')
plt.ylabel('Impedance [K ohm]')

plt.legend()


