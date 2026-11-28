#ifndef APP_VOFA_H
#define APP_VOFA_H

#include <stddef.h>
#include <stdint.h>
#include "main.h"
#include "app_vofa_config.h"

typedef struct
{
    const char *name;
    float value;
} APP_VOFA_Channel;

typedef struct
{
    char key[APP_VOFA_RX_KEY_BUFFER_SIZE];
    float value;
    uint8_t valid;
    uint8_t updated;
} APP_VOFA_KeyValue;

typedef struct
{
    APP_VOFA_KeyValue values[APP_VOFA_RX_VALUE_COUNT];
} APP_VOFA_ParsedData;

HAL_StatusTypeDef APP_VOFA_Init(void);
/* Sends comma-separated name:value channels followed by CRLF. */
HAL_StatusTypeDef APP_VOFA_Send(
    const APP_VOFA_Channel *channels,
    size_t channel_count);
HAL_StatusTypeDef APP_VOFA_Receive(void);
HAL_StatusTypeDef APP_VOFA_GetParsedData(APP_VOFA_ParsedData *data);

#endif /* APP_VOFA_H */
