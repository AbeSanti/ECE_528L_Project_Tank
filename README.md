# ECE_528L_Project_Tank
**Abraham Santiago-Velasco**

<details><summary>The Project interfaces with the following:</summary>

* Polou Gearmotor with Encoder - [Product Link] (https://www.pololu.com/product/3675)
* HS-485HB Servo-Stock Rotation - [Product Link] (https://www.servocity.com/hs-485hb-servo/)
* SG90 9g Micro Servo - [Product Link] (https://www.friendlywire.com/projects/ne555-servo-safe/SG90-datasheet.pdf)
* Adafruit Bluefruit LE UART Friend - Bluetooth Low Energy (BLE) Module - [Product Link] (https://www.adafruit.com/product/2479)
</details>

<details>
<summary><h2>Overview</h2></summary>
My goal with the project was to create a Tank that uses the knowlege gain during the ECE-528/L-Robotics and Embedded Systems with Lab course. The project will demonstrat movement control using components used during the course to not buy extra components and later find out that the components are not compatible or need additional components for it to work properly. The Tank drives by sending commands to the BLE Module. In addition to the Tank being able to drive it is also able to control the Terret with horizontal motion and the Berrel with vertical motion.
</details>

<details>
<summary><h2>Block Diagram</h2></summary>
The design functions by sending commands through the app Bluefruit Connect to the BLE Module which allows for wireless communication to transfer and receive data. It is connected over UART to the MSP432 Microcontroller which decodes the data and depending on the data received it either tells the Motors or Servos to move. PWM is used to determine how fast the Motors should move and for the Servos it determines the angle the Servos should move to.
</details>

<details>
<summary><h2>Components</h2></summary>
<b>Description</b> | <b>Quantity</b> | <b>Manufacture</b>
--- | --- | ---
MSP432 LaunchPad | 1 | Texas Instruments
USB-A to Micro-USB Cable | 1 | N/A
TI-RSLK MAX Chassis | 1 | Pololu
DC motors | 2 | Part of TI-RSLK Kit
HS-48HB Servo | 1 | ServoCity
9g Micro Servo | 1 | dfrobot
Adafruit BLE UART Module | 1 | Adafruit
Windows Laptop | 1 | ASUSTek Computer Inc.
A1 Mini 3D Printer | 1 | Bambu Lab
</details>

<details>
<summary><h2>System Architecture</h2></summary>
// edit
</details>

<details>
<summary><h2>Interfaces and Peripherals</h2></summary>
// edit
</details>

<details>
<summary><h2>Verification and Testing</h2></summary>
// edit
</details>


<details>
<summary><h2>Conclusion</h2></summary>
// edit
</details>


<details>
<summary><h2>References</h2></summary>

[MSP432P401R SimpleLink Microcontroller LaunchPad Development Kit User's Guide](https://docs.rs-online.com/3934/A700000006811369.pdf)

[MSP432P401R Datasheet](https://www.ti.com/lit/ds/slas826e/slas826e.pdf)

[Robot Systems Learning Kit (TI-RSLK) User Guide](https://www.ti.com/lit/pdf/sekp166)

</details>
