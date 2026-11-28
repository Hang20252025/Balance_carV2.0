#ifndef APP_ST_BALANCE_PID_H
#define APP_ST_BALANCE_PID_H

#include "main.h"

typedef struct
{
    float kp;
    float ki;
    float kd;
    float max_integral;
    float max_output;
    float integral;
} APP_ST_BALANCE_PID;

#define APP_ST_BALANCE_PID_DEFAULT_KP             35.0f
#define APP_ST_BALANCE_PID_DEFAULT_KI             0.0f
#define APP_ST_BALANCE_PID_DEFAULT_KD             0.9f
#define APP_ST_BALANCE_PID_DEFAULT_MAX_INTEGRAL   10.0f
#define APP_ST_BALANCE_PID_DEFAULT_MAX_OUTPUT     500.0f

HAL_StatusTypeDef APP_ST_BALANCE_PID_Init(
    APP_ST_BALANCE_PID *pid,
    float kp,
    float ki,
    float kd,
    float max_integral,
    float max_output);
HAL_StatusTypeDef APP_ST_BALANCE_PID_Reset(APP_ST_BALANCE_PID *pid);
HAL_StatusTypeDef APP_ST_BALANCE_PID_Calculate(
    APP_ST_BALANCE_PID *pid,
    float error,
    float derivative_input,
    float dt_seconds,
    float *output);
HAL_StatusTypeDef APP_ST_BALANCE_PID_SetKp(APP_ST_BALANCE_PID *pid, float kp);
HAL_StatusTypeDef APP_ST_BALANCE_PID_SetKi(APP_ST_BALANCE_PID *pid, float ki);
HAL_StatusTypeDef APP_ST_BALANCE_PID_SetKd(APP_ST_BALANCE_PID *pid, float kd);

#endif /* APP_ST_BALANCE_PID_H */
