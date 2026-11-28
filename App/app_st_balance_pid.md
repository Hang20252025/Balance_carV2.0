# `app_st_balance_pid` usage

This module only calculates a PID output. It does not read the IMU, access a timer, or control a motor. Each `APP_ST_BALANCE_PID` object stores its own gains, limits, and integral state, so multiple controllers can be used independently.

## Initialize and calculate

```c
APP_ST_BALANCE_PID pitch_pid;
float output;

if (APP_ST_BALANCE_PID_Init(
        &pitch_pid,
        35.0f,
        0.0f,
        0.9f,
        10.0f,
        500.0f) != HAL_OK)
{
    Error_Handler();
}

if (APP_ST_BALANCE_PID_Calculate(
        &pitch_pid,
        error,
        derivative_input,
        dt_seconds,
        &output) != HAL_OK)
{
    Error_Handler();
}
```

`error` is the current setpoint error. `derivative_input` is the value multiplied by `Kd` (for example, angular velocity from a gyroscope). `dt_seconds` is the elapsed time in seconds. The integral and final output are clamped to the limits supplied during initialization.

To create another independent controller, initialize another object. Call `APP_ST_BALANCE_PID_Reset()` to clear only that object's integral, or use the `SetKp/SetKi/SetKd` functions with that object to change its gains.

The current main loop calculates and stores the output in `s_balance_pid_output`, but intentionally does not send it to a motor.
