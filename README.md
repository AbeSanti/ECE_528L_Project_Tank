# ECE_528L_Project_Tank
**Abraham Santiago-Velasco**

The Project interfaces with the following:
* Polou Gearmotor with Encoder - [Product Link] (https://www.pololu.com/product/3675)
* HS-485HB Servo-Stock Rotation - [Product Link] (https://www.servocity.com/hs-485hb-servo/)
* SG90 9g Micro Servo - [Product Link] (https://www.friendlywire.com/projects/ne555-servo-safe/SG90-datasheet.pdf)
* Adafruit Bluefruit LE UART Friend - Bluetooth Low Energy (BLE) Module - [Product Link] (https://www.adafruit.com/product/2479)

## Overview
The goal of the project was to create a robotic Tank that uses the knowlege gain during the ECE-528/L-Robotics and Embedded Systems with Lab course. The project will demonstrat movement control using components used during the course, so no extra parts had to be bought that could turn out to be inompatible or need additional hardware to function. The Tank is controlled wirelessly by sending commands from the Adafruit Bluefruit Connect app to the BLE Module. In addition to the Tank being able to drive it is also able to control the Terret with horizontal motion and the Berrel with vertical motion.

The original plan was to have the barrel configured to use a gel blaster to fire on command using an NMOS taransistor switch. Before buying anything I tested the switch. I found out that it could not deliver enough current, so the firing mechanism was replaced with the second servo that controls the barrel's vertical movements.

<img width="2329" height="2000" alt="Printed_Tank_Assembled" src="https://github.com/user-attachments/assets/52ef635f-c7ee-44f5-a001-3a98e585fd1f" />
<img width="685" height="480" alt="Tank" src="https://github.com/user-attachments/assets/ec4c0a6c-11cf-4b2a-9344-31a960734704" />

## Block Diagram
The design functions by sending commands through the Bluefruit Connect app to the BLE Module which handles wireless communication that transmits and receives data. The BLE module is connected over UART to the MSP432 Microcontroller. The MSP432 decodes the contoller packet and depending on which button was pressed, it either tells the Motors or Servos to move. PWM is used to determine how fast the Motors should move and for the Servos it determines the angle the Servos should move to.

<img width="627" height="380" alt="Block_Diagram" src="https://github.com/user-attachments/assets/23a11421-5c98-4caf-ad8a-e7571b4f5ab0" />

## Components
<b>Description</b> | <b>Quantity</b> | <b>Manufacture</b>
--- | --- | ---
MSP432 LaunchPad | 1 | Texas Instruments
USB-A to Micro-USB Cable | 1 | N/A
TI-RSLK MAX Chassis | 1 | Pololu
DC motors | 2 | Part of TI-RSLK Kit
HS-48HB Servo | 1 | ServoCity
SG90 9g Micro Servo | 1 | DFRobot
Adafruit BLE UART Module | 1 | Adafruit
CD4007UB CMOS Transistor | 1| Texas Instruments\
LED | 1 | N/A
Windows Laptop | 1 | ASUSTek Computer Inc.
A1 Mini 3D Printer | 1 | Bambu Lab

## System Architecture

<b>Files</b>

* main.c: It initializes all the modules, reads controller packets, decodes them, and calls the motor or servo functions.
* BLE_UART.c: eUSCI_A3 UART driver for the Bluefruit module and reads the 5 byte controller packets.
* Motor.c: Drives the two DC motors (forward, backward, rotate left, rotate right, stop).
* Servo.c: Tracks each servo's position, direction, and steps.
* Timer_A0_PWM.c: Motor PWM signals for P2.6 & P2.7.
* Timer_A2_PWM.c: Servo's PWM signals on P5.6 & P6.6.
* SysTick_Interrupt.c: SysTick periodic interrupt driver.
* Clock.c: Sets the system clock and provides delay functions.

<b>File Flow</b>

1) Disable Interrupts and Initialize the 48 MHz clock, BLEUART, Motors, & Servos.
2) Enable Interrupts, wait 1 sec, then reset the BLE module by switching it to command mode.
3) Main loop:
    - Wait for 5 byte packet
    - Decode the packet and if pressed start motion (motor or servos) and if released stop motion
        * Arrow Buttons 5,6,7,8 pressed: moves motor and doesn't stop until Arrow Buttons are released
        * Buttons 1,2,3,4 pressed: moves servos counterclockwise/clockwise to a certain amount so not constant motion.
    - Update Servo

<b>Byte</b> | <b>Packet</b> | <b>Character</b>
--- | --- | ---
0 | Header | !
1 | Type (Button) | B
2 | Button Number | 1-8
3 | State (Pressed/Released) | 1/0
4 | Sum of Bytes 0-3 | 

<b>Button</b> | <b>Function</b>
--- | ---
1 | Turret Servo Counterclockwise
2 | Turret Servo Clockwise
3 | Barrel Servo Down
4 | Barrel Servo Up
5 | Drive Forward
6 | Drive Backward
7 | Rotate Left
8 | Rotate Right

## Interfaces and Peripherals

<b>Peripherals</b>

* GPIO: enables pins, sets direction, and sets modes
* UART (eUSCI): sets baud rate, data bits, clock source, and stop bits
* TimerA: sets up/down mode, clock source, and configures duty cycle
* Interrupts: Disables during initialization and enables after modules are set up

<b>Connections</b> | <b>MSP432 LaunchPad Pins</b>
--- | ---
HS-485HB Servo 1 | P5.6
Servo 1 VCC (Red Wire) | 5V 
Servo 1 GND (Black Wire) | GND
SG90 Servo 2 | P6.6
Servo 1 VCC (Red Wire) | 5V 
Servo 1 GND (Black Wire) | GND
Right Motor Direction | P5.5 
Right Motor Sleep | P3.6
Right Motor PWM | P2.6
Left Motor Direction | P5.4
Left Motor Sleep | P3.7
Left Motor PWM | P2.7
Adafruit BLE (MOD) | P1.6
Adafruit BLE (CTS) | GND
Adafruit BLE (TX0) | P9.6
Adafruit BLE (RXI) | P9.7
Adafruit BLE (VIN) | 3.3V
Adafruit BLE (GND) | GND

## Verification and Testing
When testing making sure the BLE connection functions was important because it would need to reliably read the contoller packets especially if it was going to read the different button presses. The first test was making sure the it reads all the button presses and releases so I made sure all the buttons displayed in the serial terminal correctly and they did. After checking that it was able to identify all the button presses, I moved on to check if the motors functioned to move the tank. I then tested Buttons 1 and 2 for the Turret servo to turn the Turret counterclockwise and clockwise and that functioned properly and to have 6 different positions I set the PWM to move by 883 and the servo's limits was 1700 to 7000.
This is when I started testing my initial idea for the barrel to use a gel blaster and use a pin to provide a logic high/low to turn the switch ON/OFF. For the CD4007UB I used Pin 3 as the Gate, Pin 4 as the Source, Pin 5 as the Drain, Pin 9 to GND, and Pin 14 to VDD. I used an LED to test the circuit it functioned, however not to well because the LED was dim. So it was not getting enought current, and this will be an issue because a gel blaster will need a lot more current to be passing through the source and drain if it was to complete the circit for the firing mechanism. 

<img width="551" height="323" alt="CD4007UB" src="https://github.com/user-attachments/assets/42f949fe-4780-4f53-a7e0-496be9f01e4e" />
<img width="264" height="290" alt="NMOS_Switch" src="https://github.com/user-attachments/assets/cf0bea7b-a035-4527-9ab8-6a7351d71e2e" />
<img width="4032" height="3024" alt="NMOS_Switch_LED" src="https://github.com/user-attachments/assets/b15260d3-5e59-430b-a358-4dc01983b269" />

Due to not having enough time to find a solution and do more extensive testing on various circuit configurations. I decided to make the Barrel have vertical movements so it would function similar to the Turret servo but with a different range of movement. This is where I ran into another issue. The issue was that P5.7 was not functioning to move the servo and it wasn't an issue of the packet not being able to read the button presses. I then changed the pin so I used P6.6 and that was functioning for a bit, however for some uknown reason it stoped functioning. The final result only had the Tank move foward, backwards, left, right, and the Turret move counterclockwise and clockwise and that was it for the movements.
I did not only test the software and hardware connections. I also designed the casing so it can look like a Tank. That required various iterations because I had to print several parts and test if they fit and allow for the requried movements. 

The first Image shows the bottom part with the HS-485HB Servo 1 to distinguish between the printed parts in red and hardware yellow.

<img width="705" height="475" alt="Tank_Base_Assembly" src="https://github.com/user-attachments/assets/7c034071-1b0c-405d-9c84-14ef082e515b" />

The second Image shows the Turret and Barrel. The SG90 Servo 2 is shown in yellow and if I didn't run into issues it would have moved the Barrel.

<img width="697" height="417" alt="Tank_Top_Assembly" src="https://github.com/user-attachments/assets/f7a5fa53-38b5-419d-a6a0-3d9fc593830a" />

## Conclusion
The project partially worked. The TI-RSLK MAX chassis was able to drive forward, backward, and turn. The Turret was able to rotate and it was all able to be controlled through bluetooth using the BLE UART module. The project combined the main topics from the course by using GPIO for motor direction, UART for the BLE module, and TimerA to set the PWM to allow for movement. I was able to expand my knowledge on embedded systems and especially on transitors because it is necessary to know your component requirements so they can function properly or know which components can be used in conjuction to achieve the desired goal.

## References

[MSP432P401R SimpleLink Microcontroller LaunchPad Development Kit User's Guide](https://docs.rs-online.com/3934/A700000006811369.pdf)

[MSP432P401R Datasheet](https://www.ti.com/lit/ds/slas826e/slas826e.pdf)

[Robot Systems Learning Kit (TI-RSLK) User Guide](https://www.ti.com/lit/pdf/sekp166)

[CD4007UB CMOS Dual Complementary Pair Plus Inverter Datasheet](https://www.ti.com/lit/ds/symlink/cd4007ub.pdf?ts=1797628346925&ref_url=https%253A%252F%252Fwww.google.com%252F)

