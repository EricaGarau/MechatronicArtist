# Arduino Mechatronic Artist

This project implements a simple robotic arm to draw arcs using an Arduino Uno R4 wifi and components from the Arduino Starter Kit.

![Circuit sketch](media/MechatronicArtist\_3DSketch.png)
![Circuit photo](media/MechatronicArtist\_Photo.jpg)



## Overview

The aim of this project was to design a simple drawing machine using only the components available in the Arduino Starter Kit.
The system combines a DC motor and a servo motor to generate arcs on a paper. 
Besides implementing the control logic, the main challenges were limiting cable twisting during repeated rotations, and finding a suitable DC motor speed and its regulation method to allow a safe operation.



## How it works

1. Manually adjust the DC motor speed with a first potentiometer
2. Move the brush on the paper using a second potentiometer connected to the servo motor
3. Press the push button. The controller starts the DC motor and changes its direction after each activation to reduce cable twisting
4. The DC motor rotates for 1.5 seconds to draw an arc or can be stopped also by pressing the push button



## How to build it

Included in the Arduino Starter Kit:
- Arduino Uno R4 wifi
- DC motor - quantity: 1
- H-Bridge - quantity: 1
- 10kOhm potentiometers - quantity: 2
- servo motor - quantity: 1
- 100 uF capacitors - quantity: 2
- push button - quantity: 1
- 10 kOhm resistor - quantity: 1

Not included in the Starter Kit:
- 9V battery - quantity: 1
- crane-shape structure (can be built using recycled boxes and a counterweight)



## Arduino circuit

![Circuit sketch](media/MechatronicArtist\_CircuitSketch.png)
![Circuit photo](media/MechatronicArtist\_CircuitPhoto.jpg)



## Code structure

1. Read the DC motor's potentiometer value and calculate the DC motor speed
2. Read the servo's potentiometer value and rotate the servo accordingly
3. Read the switch button state
4. If HIGH change the status of the DC motor
5. If the DC motor was enabled, change its direction and store the time
6. If the DC motor status is enabled,
- if the time passed is lower than the limit, the DC motor rotates
- if the time passed is ecceding the limit, the DC motor is off, and the status is changed as not enabled
7. If the DC motor status is not enabled, the DC motor is off (branch useful when the stop command comes from the switch)



## Design challenges

1. Limitations given by the Starter Kit material, as the DC motor is not ideal for this use
- its speed can be dangerous, tuning was neccessary for both speed and operating time
- the DC motor is operating at a speed close to the minimum to move, not ideal operating conditions for this type of motor
- to avoid an eccessive speed (too low or too high), the motor speed can be adjusted with the potentiometer only within a limited range
2. The rotation of the system servo+brush is limited by the length of the servo's cables connecting to the breadboard. To mitigate cable twisting, the DC motor changes automatically direction after every use, so to twist and untwist



## Future improvements

1. Replace the DC motor with a servo motor for higher position accuracy (preferably a 360° servo to draw a complete circle)
2. Increase the length of the servo motor cables to decrease the limitations given by cable twisting

