#include "app_st_balance_pid.h"

#include <float.h>
#include <stddef.h>

static float APP_ST_BALANCE_PID_Clamp(
    float value,
    float minimum,
    float maximum)
{
    if (value < minimum)
    {
        return minimum;
    }

    if (value > maximum)
    {
        return maximum;
    }

    return value;
}

static uint8_t APP_ST_BALANCE_PID_IsFinite(float value)
{
    return (value == value) &&
           (value <= FLT_MAX) &&
           (value >= -FLT_MAX);
}

HAL_StatusTypeDef APP_ST_BALANCE_PID_Init(
    APP_ST_BALANCE_PID *pid,
    float kp,
    float ki,
    float kd,
    float max_integral,
    float max_output)
{
    if ((pid == NULL) ||
        !APP_ST_BALANCE_PID_IsFinite(kp) ||
        !APP_ST_BALANCE_PID_IsFinite(ki) ||
        !APP_ST_BALANCE_PID_IsFinite(kd) ||
        !APP_ST_BALANCE_PID_IsFinite(max_integral) ||
        !APP_ST_BALANCE_PID_IsFinite(max_output) ||
        (max_integral < 0.0f) ||
        (max_output < 0.0f))
    {
        return HAL_ERROR;
    }

    pid->kp = kp;
    pid->ki = ki;
    pid->kd = kd;
    pid->max_integral = max_integral;
    pid->max_output = max_output;
    pid->integral = 0.0f;

    return HAL_OK;
}

HAL_StatusTypeDef APP_ST_BALANCE_PID_Reset(APP_ST_BALANCE_PID *pid)
{
    if (pid == NULL)
    {
        return HAL_ERROR;
    }

    pid->integral = 0.0f;
    return HAL_OK;
}

HAL_StatusTypeDef APP_ST_BALANCE_PID_Calculate(
    APP_ST_BALANCE_PID *pid,
    float error,
    float derivative_input,
    float dt_seconds,
    float *output)
{
    float next_integral;
    float result;

    if ((pid == NULL) || (output == NULL) ||
        !APP_ST_BALANCE_PID_IsFinite(error) ||
        !APP_ST_BALANCE_PID_IsFinite(derivative_input) ||
        !APP_ST_BALANCE_PID_IsFinite(dt_seconds) ||
        (dt_seconds <= 0.0f))
    {
        return HAL_ERROR;
    }

    next_integral = APP_ST_BALANCE_PID_Clamp(
        pid->integral + (error * dt_seconds),
        -pid->max_integral,
        pid->max_integral);
    result = (pid->kp * error) +
             (pid->ki * next_integral) +
             (pid->kd * derivative_input);
    if (!APP_ST_BALANCE_PID_IsFinite(result))
    {
        return HAL_ERROR;
    }

    *output = APP_ST_BALANCE_PID_Clamp(
        result,
        -pid->max_output,
        pid->max_output);
    pid->integral = next_integral;

    return HAL_OK;
}

HAL_StatusTypeDef APP_ST_BALANCE_PID_SetKp(APP_ST_BALANCE_PID *pid, float kp)
{
    if ((pid == NULL) || !APP_ST_BALANCE_PID_IsFinite(kp))
    {
        return HAL_ERROR;
    }

    pid->kp = kp;
    return HAL_OK;
}

HAL_StatusTypeDef APP_ST_BALANCE_PID_SetKi(APP_ST_BALANCE_PID *pid, float ki)
{
    if ((pid == NULL) || !APP_ST_BALANCE_PID_IsFinite(ki))
    {
        return HAL_ERROR;
    }

    pid->ki = ki;
    return HAL_OK;
}

HAL_StatusTypeDef APP_ST_BALANCE_PID_SetKd(APP_ST_BALANCE_PID *pid, float kd)
{
    if ((pid == NULL) || !APP_ST_BALANCE_PID_IsFinite(kd))
    {
        return HAL_ERROR;
    }

    pid->kd = kd;
    return HAL_OK;
}
