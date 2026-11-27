#ifndef APP_VOFA_TEST_H
#define APP_VOFA_TEST_H

#include "app_st_imu.h"

HAL_StatusTypeDef APP_VOFA_TEST_Init(void);
HAL_StatusTypeDef APP_VOFA_TEST_Send(const APP_ST_IMU_Data *imu_data);

#endif /* APP_VOFA_TEST_H */
