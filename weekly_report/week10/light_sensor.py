# -*- coding: utf-8 -*-
"""
Created on Sun Sep 27 14:26:07 2020

@author: thefr
"""
import math
import pylab as plt


light_DataSheet = [0.1, 1, 10, 100, 1000]
#Impedance
R_DataSheet = [600, 70, 10, 1.5, 0.3]
R = []
light = []


i = 0.1
while i < 1000:
    R.append(84*i**-0.83)
    light.append(i)
    i += i * 1.5

plt.loglog(light_DataSheet, R_DataSheet, 'ro', label='Value from datasheet')
plt.loglog(light, R, 'b', label='Approxmiate equation')
#plt.xscale("log", basex = 10)
#plt.yscale("log", basey = 10)
plt.title('Light vs Resistance')
plt.xlabel('Light intensity (lux)')
plt.ylabel('Resistance (K ohms)')
plt.legend()
#plt.grid()