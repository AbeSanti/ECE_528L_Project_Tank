/**
 * @file Servo.c
 * @brief Source code for the Servo driver.
 *
 * This file contains the function definitions for controlling the HS-485HB Servo using Timer A2 PWM.
 * It controls servo movement, for clockwise, counter clockwise, and stopping the servo.
 *
 * @author
 *
 */

#include "../inc/Servo.h"

// Initial servo PWM position limits
#define SERVO1_MIN_POSITION 1700
#define SERVO1_MAX_POSITION 7000

// Inital servo position
#define SERVO1_INITIAL_POSITION 4350

// PWM increment per update
#define SERVO1_STEP 883

// Initial servo PWM position limits
#define SERVO2_MIN_POSITION 1700
#define SERVO2_MAX_POSITION 2650

// Inital servo position
#define SERVO2_INITIAL_POSITION 1700

// PWM increment per update
#define SERVO2_STEP 833

// Servo Position tracking variable
static uint16_t servo1_position = SERVO1_INITIAL_POSITION;
static uint16_t servo2_position = SERVO2_INITIAL_POSITION;

// Servo direction
static int16_t servo1_direction = 0;
static int16_t servo2_direction = 0;

/*
 * @brief Initializes the servo and Timer A2 PWM.
 */
void Servo_Init()
{
    // Initialize Timer A2 PWM on P5.6
    Timer_A2_PWM_Init(TIMER_A2_PERIOD_CONSTANT, SERVO1_INITIAL_POSITION, SERVO2_INITIAL_POSITION);

    // Initialize servo position
    servo1_position = SERVO1_INITIAL_POSITION;
    servo2_position = SERVO2_INITIAL_POSITION;
    servo1_direction = 0;
    servo2_direction = 0;
}

/*
 * @brief Moves the servo clockwise or counterclockwise
 */
void Servo_Move(int16_t direction)
{
    // Servo1 Move Clockwise
    if (direction == 1)
    {
        if (servo1_position < SERVO1_MAX_POSITION)
        {
            servo1_position += SERVO1_STEP;
            if (servo1_position >= SERVO1_MAX_POSITION)
            {
                servo1_position = SERVO1_MAX_POSITION;
            }
        }
        Timer_A2_Update_Duty_Cycle_1(servo1_position);
    }
    // Servo1 Move Counter Clockwise
    else if (direction == -1)
    {
        if (servo1_position > SERVO1_MIN_POSITION)
        {
            servo1_position -= SERVO1_STEP;
            if (servo1_position <= SERVO1_MIN_POSITION)
            {
                servo1_position = SERVO1_MIN_POSITION;
            }
        }
        Timer_A2_Update_Duty_Cycle_1(servo1_position);
    }
    // Servo2 Move Clockwise
    else if (direction == 2)
    {
        if (servo2_position < SERVO2_MAX_POSITION)
        {
            servo2_position += SERVO2_STEP;
            if (servo2_position >= SERVO2_MAX_POSITION)
            {
                servo2_position = SERVO2_MAX_POSITION;
            }
        }
        Timer_A2_Update_Duty_Cycle_2(servo2_position);
    }
    // Servo1 Move Counter Clockwise
    else if (direction == -2)
    {
        if (servo2_position > SERVO2_MIN_POSITION)
        {
            servo2_position -= SERVO2_STEP;
            if (servo2_position <= SERVO2_MIN_POSITION)
            {
                servo2_position = SERVO2_MIN_POSITION;
            }
        }
        Timer_A2_Update_Duty_Cycle_2(servo2_position);
    }
}

/*
 * @brief Set servo direction
 */
void Servo_SetDirection(int16_t direction)
{
    if (direction == 1 || direction == -1)
    {
        servo1_direction = direction;
    }

    else if (direction == 2 || direction == -2)
    {
        servo2_direction = direction;
    }

    else if (direction == 0)
    {
        servo1_direction = direction;
        servo2_direction = direction;
    }
}

/*
 * @brief Updates servos direction
 */
void Servo_Update()
{
//    if (servo1_direction != 0)
//    {
//        Servo_Move(servo1_direction);
//    }
//
//    if (servo2_direction != 0)
//    {
//        Servo_Move(servo2_direction);
//    }

    if (servo1_direction == 1)
    {
        Servo_Move(1);
    }

    else if (servo1_direction == -1)
    {
        Servo_Move(-1);
    }

    else if (servo2_direction == 2)
    {
        Servo_Move(2);
    }

    else if (servo2_direction == -2)
    {
        Servo_Move(-2);
    }
}
