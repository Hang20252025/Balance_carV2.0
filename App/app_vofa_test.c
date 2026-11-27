#include "app_vofa_test.h"

#include "app_vofa.h"

#define APP_VOFA_TEST_SEND_INTERVAL_MS 50U

static uint32_t s_last_send_tick;
static uint8_t s_send_frame_count;
static uint8_t s_initialized;

HAL_StatusTypeDef APP_VOFA_TEST_Init(void)
{
    s_last_send_tick = HAL_GetTick();
    s_send_frame_count = 0U;
    s_initialized = 1U;
    return HAL_OK;
}

HAL_StatusTypeDef APP_VOFA_TEST_Send(const APP_ST_IMU_Data *imu_data)
{
    uint32_t now_tick;
    APP_VOFA_Channel channels[2];
    size_t channel_count;
    HAL_StatusTypeDef status;

    if ((s_initialized == 0U) || (imu_data == NULL))
    {
        return HAL_ERROR;
    }

    now_tick = HAL_GetTick();
    if ((now_tick - s_last_send_tick) < APP_VOFA_TEST_SEND_INTERVAL_MS)
    {
        return HAL_OK;
    }

    channels[0].name = "pitch";
    channels[0].value = imu_data->pitch_deg;
    channel_count = 1U;

    s_send_frame_count++;
    if ((s_send_frame_count & 1U) == 0U)
    {
        channels[1].name = "gyro_y";
        channels[1].value = imu_data->gyro_y_deg_s;
        channel_count = 2U;
    }

    status = APP_VOFA_Send(channels, channel_count);
    if (status == HAL_OK)
    {
        s_last_send_tick = HAL_GetTick();
    }

    return status;
}
