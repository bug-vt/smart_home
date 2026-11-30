# -*- coding: utf-8 -*-
"""
Created on Thu Oct  1 16:19:11 2020

@author: thefr
"""
import math

B   =3380
R0  =10000
R2  =10000
T0  =298.15
Vin =5
HOT =78.0
T_FRZ = 273.15

def temp(voltage):
    kelvin = (B*T0) / (T0*math.log((-R2*voltage)/((voltage-Vin)*R0))+B)
    fahrenheit = (kelvin - T_FRZ) * 9/5 + 32
    
    return fahrenheit
