#ifndef APP_VOFA_CONFIG_H
#define APP_VOFA_CONFIG_H

#define APP_VOFA_RX_FRAME_START_CHAR        '['
#define APP_VOFA_RX_FRAME_END_CHAR          ']'
#define APP_VOFA_RX_KEY_VALUE_SEPARATOR     ':'
#define APP_VOFA_RX_FRAME_BUFFER_SIZE       32U
#define APP_VOFA_RX_KEY_BUFFER_SIZE         16U
#define APP_VOFA_RX_VALUE_COUNT             8U

#if APP_VOFA_RX_FRAME_BUFFER_SIZE < 2U
#error APP_VOFA_RX_FRAME_BUFFER_SIZE must be at least 2
#endif

#if APP_VOFA_RX_KEY_BUFFER_SIZE < 2U
#error APP_VOFA_RX_KEY_BUFFER_SIZE must be at least 2
#endif

#if APP_VOFA_RX_VALUE_COUNT < 1U
#error APP_VOFA_RX_VALUE_COUNT must be at least 1
#endif

#endif /* APP_VOFA_CONFIG_H */
