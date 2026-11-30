# -*- coding: utf-8 -*-
"""
Created on Thu Oct  1 18:02:24 2020

@author: thefr
"""

V_OFFSET = 2.5
Z2 = 33000
Vin = 1
C1 = 780000
C2 = 50000
C3 = 7600

def humidity(voltage):
    if voltage >= 0.645+V_OFFSET and voltage <= 1+V_OFFSET :
        rel_humidity = 25.183 * pow(20, (Z2*(voltage-V_OFFSET))/((voltage-V_OFFSET-Vin)*C1)) + 29
    
    elif voltage >= 0.233+V_OFFSET and voltage < 0.645+V_OFFSET :
        rel_humidity = 36.411 * pow(20, (Z2*(voltage-V_OFFSET))/((voltage-V_OFFSET-Vin)*C2)) + 49
    
    elif voltage >= 0.04+V_OFFSET and voltage < 0.233+V_OFFSET :
        rel_humidity = 51.509 * pow(20, (Z2*(voltage-V_OFFSET))/((voltage-V_OFFSET-Vin)*C3)) + 69
    
    return rel_humidity;
