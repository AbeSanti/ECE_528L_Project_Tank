/**
 * @file main.c
 *
 * @brief Main source code for the BLE_UART program.
 *
 * This file contains the main entry point for the BLE_UART program,
 * which is used to demonstrate the BLE_UART driver.
 *
 * It interfaces with the Adafruit Bluefruit LE UART Friend Bluetooth Low Energy (BLE) module, which uses the UART communication protocol.
 *  - Product Link: https://www.adafruit.com/product/2479
 *
 * @note For more information regarding the Enhanced Universal Serial Communication Interface (eUSCI),
 * refer to the MSP432Pxx Microcontrollers Technical Reference Manual
 *
 * @author
 *
 */

#include <stdint.h>
#include <math.h>
#include "msp.h"

#include "inc/Clock.h"
#include "inc/CortexM.h"
#include "inc/GPIO.h"
#include "inc/EUSCI_A0_UART.h"
#include "inc/Motor.h"
#include "inc/Servo.h"
#include "inc/BLE_UART.h"

// Initialize constant PWM duty cycle values for the motors
#define PWM_NOMINAL 3000

void Process_BLE_UART_Data(char BLE_UART_Buffer[])
{
    if (Check_BLE_UART_Data(BLE_UART_Buffer, "RGB LED GREEN"))
    {
        LED2_Output(RGB_LED_GREEN);
    }

    else if (Check_BLE_UART_Data(BLE_UART_Buffer, "RGB LED OFF"))
    {
        LED2_Output(RGB_LED_OFF);
    }

    else
    {
        printf("BLE UART Command Not Found\n");
    }
}

// added function to decode controller packet
void Decode_Controller_Packet(char BLE_UART_Buffer[])
{
    // verify the packet header and packet type
    if ((BLE_UART_Buffer[0] != '!') || (BLE_UART_Buffer[1] != 'B'))
    {
        return;
    }

    // Decode the button state
    char button = BLE_UART_Buffer[2];
    char state = BLE_UART_Buffer[3];
    char value = BLE_UART_Buffer[4];

    // Check whether the button is pressed
    if (state == '1')
    {
        switch (button)
        {
        // Servo1 Counter Clockwise
        case '1':
            Servo_SetDirection(-1);
            break;

        // Servo1 Clockwise
        case '2':
            Servo_SetDirection(1);
            break;

        // Servo2 Counter Clockwise
        case '3':
            Servo_SetDirection(-2);
            break;

        // Servo2 Clockwise
        case '4':
            Servo_SetDirection(2);
            break;

        // Up - Move Forward
        case '5':
            Motor_Forward(PWM_NOMINAL, PWM_NOMINAL);
            break;

        // Down - Move Backward
        case '6':
            Motor_Backward(PWM_NOMINAL, PWM_NOMINAL);
            break;

        // Left - Rotate Left
        case '7':
            Motor_Left(PWM_NOMINAL, PWM_NOMINAL);
            break;

        // Right - Rotate Right
        case '8':
            Motor_Right(PWM_NOMINAL, PWM_NOMINAL);
            break;

        default:
            break;
        }
    }

    // Check whether the button is released
    else if (state == '0')
    {
        switch (button)
        {
            case '1':
            case '2':
            case '3':
            case '4':
                Servo_SetDirection(0);
                break;

            case '5':
            case '6':
            case '7':
            case '8':
                Motor_Stop();
                break;

            default:
                break;
        }
    }
}

int main(void)
{
    // Ensure that interrupts are disabled during initialization
    DisableInterrupts();

    // Initialize the 48 MHz Clock
    Clock_Init48MHz();

    // Initialize the RGB LED on the MSP432 microcontroller
    LED2_Init();

    // Initialize the EUSCI_A0_UART module
    EUSCI_A0_UART_Init_Printf();

    // Initialize the Adafruit Bluefruit LE UART Friend module
    BLE_UART_Init();

    // Initialize the DC motors
    Motor_Init();

    // Initialize the Servo
    Servo_Init();

    // Initialize a buffer that will be used to receive command string from the BLE module
    char BLE_UART_Buffer[BLE_UART_BUFFER_SIZE] = {0};

    // Enable the interrupts used by the modules
    EnableInterrupts();

    // Provide a short delay after initialization and reset the BLE module
    Clock_Delay1ms(1000);
    BLE_UART_Reset();

    // Send a message to the BLE module to check if the connection is stable
    BLE_UART_OutString("BLE UART Active\r\n");
    Clock_Delay1ms(1000);

    while(1)
    {
//        int string_size = BLE_UART_InString(BLE_UART_Buffer, BLE_UART_BUFFER_SIZE);
//
//        printf("BLE UART Data: ");
//
//        for (int i = 0; i < string_size; i++)
//        {
//            printf("%c", BLE_UART_Buffer[i]);
//        }
//
//        printf("\n");
//
//        Process_BLE_UART_Data(BLE_UART_Buffer);


        // Read one complete 5-byte BLE Controller packet
        int packet_size = BLE_UART_InPacket(BLE_UART_Buffer, BLE_UART_BUFFER_SIZE);

        // Display the received packet
        printf("BLE UART Packet: ");

        for (int i = 0; i < packet_size; i++)
        {
            printf("%c", BLE_UART_Buffer[i]);
        }

        printf("\n");


        // Decode the packet and control the motors
        Decode_Controller_Packet(BLE_UART_Buffer);

        // Updates both servos
        Servo_Update();
    }
}
