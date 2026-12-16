/**
 * @file Servo.h
 * @brief Header file for the Servo driver.
 *
 * This file contains the function definitions for controlling the HS-485HB Servo using Timer A2 PWM.
 *
 * @author
 *
 */

#ifndef INC_SERVO_H_
#define INC_SERVO_H_

#include <stdint.h>
#include "msp.h"
#include "../inc/Timer_A2_PWM.h"

/**
 * @brief Initializes the Servo and Timer A2 PWM.
 *
 * @param None
 *
 * @return None
 */
void Servo_Init();

/**
 * @brief Moves servo clockwise and counter clockwise.
 *
 * @param None
 *
 * @return None
 */
void Servo_Move(int16_t direction);

/**
 * @brief Checks which direction has been set.
 *
 * @param None
 *
 * @return None
 */
void Servo_SetDirection(int16_t direction);

/**
 * @brief Updates servo movements.
 *
 * @param None
 *
 * @return None
 */
void Servo_Update();

#endif /* INC_SERVO_H_ */
