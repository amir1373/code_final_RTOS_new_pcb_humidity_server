# https://www.thinksrs.com/downloads/programs/therm%20calc/ntccalibrator/ntccalculator.html
import math
import numpy as np
A = 0.7602144796 * (10**-3)
B = 2.738101398 * (10**-4)
C = 0.9274426173 * (10**-7)
while True:
    adc = input('Enter your adc: ')
    channel_voltage = 3.388 * ((int(adc))/4095)
    R = 10000 * (1/((3.3/(channel_voltage))-1))
    temp = 1/(A+(B*(math.log(R))+(C*((math.log(R))**3))))
    temp = temp - 273.15
    print("your Temperature is :",temp)
# x = np.zeros((50000,2), dtype=float)
# print(x)
# for i in range(50000,0):
#     x[i-1,0]=i
#     x[i-1,1] = 1/(A+(B*(math.log(int(i)))+(C*((math.log(int(i))**3)))))
# print(x)
