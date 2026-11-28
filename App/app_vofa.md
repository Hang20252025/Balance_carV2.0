# `app_vofa` 使用说明

`app_vofa` 通过 USART1 使用 VOFA+ FireWater 文本协议发送数据，并接收键值数据。接收模块只负责解析和保存，不会直接修改 PID 或其他应用状态。接口定义在 [`app_vofa.h`](./app_vofa.h)，实现位于 [`app_vofa.c`](./app_vofa.c)。

## 串口初始化

当前 USART1 配置为 115200 波特率、8 数据位、无校验、1 停止位。`BSP_ST_UART_1_HANDLE` 映射到 `huart1`。初始化顺序为：先调用 CubeMX 生成的 `MX_USART1_UART_Init()`，再调用 `APP_VOFA_Init()`：

```c
MX_USART1_UART_Init();

if (APP_VOFA_Init() != HAL_OK)
{
    Error_Handler();
}
```

USART1 接收中断和 NVIC 必须启用。当前工程由 `USART1_IRQHandler()` 转调 HAL UART 中断处理。`APP_VOFA_Init()` 应在系统启动时调用一次。

## 向上位机发送

`APP_VOFA_Send()` 接受通道数组和数量。每个数据项由通道名和值构成，输出是逗号分隔的 `name:value`，数值保留 3 位小数，末尾为 CRLF。例如：

```text
speed:1.250,distance:3.500\r\n
```

只发送速度：

```c
APP_VOFA_Channel channels[1] =
{
    {"speed", speed}
};

if (APP_VOFA_Send(channels, 1U) != HAL_OK)
{
    Error_Handler();
}
```

同时发送速度和距离：

```c
APP_VOFA_Channel channels[2] =
{
    {"speed", speed},
    {"distance", distance}
};

if (APP_VOFA_Send(channels, 2U) != HAL_OK)
{
    Error_Handler();
}
```

通道名不能为空，也不能包含逗号、冒号、方括号或换行符；数值必须是有限浮点数。单帧发送缓存为 256 字节，所有通道必须能放入同一帧。

VOFA+ 中选择与 USART1 相同的串口号和 115200、8-N-1 参数，并选择 FireWater 协议。

## 接收、解析和读取结果

上位机每次发送一个方括号包裹的键值帧，格式为 `[键:数字]`：

```text
[kp:35.000]
[angle:5.0]
```

主循环应定期调用 `APP_VOFA_Receive()`。该函数从 UART 环形缓冲区取出数据、识别完整帧、提取键和值，并保存到通用解析列表。`kp`、`ki`、`kd` 也只是普通键名，不会自动更新 PID。没有新数据时也可以调用；每次最多处理当前可读的 32 字节，因此应持续调用。

解析结果保存在 `APP_VOFA_ParsedData.values[]` 中。调用 `APP_VOFA_GetParsedData()` 取得快照：

```c
APP_VOFA_ParsedData parsed;

while (1)
{
    if (APP_VOFA_Receive() != HAL_OK)
    {
        Error_Handler();
    }

    if (APP_VOFA_GetParsedData(&parsed) != HAL_OK)
    {
        Error_Handler();
    }

    for (size_t i = 0U; i < APP_VOFA_RX_VALUE_COUNT; i++)
    {
        if ((parsed.values[i].valid != 0U) &&
            (parsed.values[i].updated != 0U))
        {
            /* 使用 parsed.values[i].key 和 parsed.values[i].value */
        }
    }

    HAL_Delay(5U);
}
```

- `key` 和 `value` 分别是接收到的键名和值。
- `valid` 表示该槽位曾收到过数据；`updated` 表示自上次读取后有新数据。读取接口会清除内部的更新标记，但保留键和值。
- 同一键再次收到时会更新原来的槽位；不同键各自保存。

### 增加一个键值命令

只要新命令仍使用 `[键:数字]` 格式，就不需要修改接收器 `.c` 文件，也不需要预先在配置头文件里登记键名。例如上位机发送：

```text
[angle:5.0]
```

应用通过通用列表找到 `angle` 并读取它：

```c
size_t i;
APP_VOFA_ParsedData parsed;

if (APP_VOFA_GetParsedData(&parsed) != HAL_OK)
{
    Error_Handler();
}

for (i = 0U; i < APP_VOFA_RX_VALUE_COUNT; i++)
{
    if ((parsed.values[i].valid != 0U) &&
        (parsed.values[i].updated != 0U) &&
        (strcmp(parsed.values[i].key, "angle") == 0))
    {
        float angle = parsed.values[i].value;
        /* 在应用层使用 angle */
    }
}
```

使用 `strcmp` 时需要包含 `<string.h>`。接收器最多保存 `APP_VOFA_RX_VALUE_COUNT` 个不同的键，每个键最多 `APP_VOFA_RX_KEY_BUFFER_SIZE - 1` 个字符；容量可在 [`app_vofa_config.h`](./app_vofa_config.h) 调整。键名和值都受当前帧缓存长度限制。

这适用于新增键值命令，不适用于完全不同的帧结构。若新协议使用不同帧头、二进制字段或校验方式，仍需新增对应的组帧/解码逻辑。

例如，把最近更新的 `angle` 显示到 OLED，可以在上述循环中加入：

```c
if ((parsed.values[i].valid != 0U) &&
    (parsed.values[i].updated != 0U) &&
    (strcmp(parsed.values[i].key, "angle") == 0))
{
    OLED_ShowString(0, 16, "angle:", OLED_8X16);
    OLED_ShowFloatNum(48, 16, parsed.values[i].value, 3U, 3U, OLED_8X16);
    OLED_Update();
}
```

该示例需要在文件中包含 `drv_oled.h`。`APP_VOFA_Receive()` 不直接操作 OLED，应用可在读取解析结果后决定如何显示或使用数据。

未知参数、格式错误或非有限数值会被忽略，不会回复确认帧。接收帧最长为 31 个字符（不含起止符）；若长时间不调用接收函数，UART 环形缓冲区可能溢出。

## 修改接收格式

常用格式配置集中在 [`app_vofa_config.h`](./app_vofa_config.h)，修改这里后无需改 `app_vofa.c`：

| 配置项                              | 默认值  | 含义                                     |
| ----------------------------------- | ------- | ---------------------------------------- |
| `APP_VOFA_RX_FRAME_START_CHAR`    | `'['` | 一帧开始字符                             |
| `APP_VOFA_RX_FRAME_END_CHAR`      | `']'` | 一帧结束字符                             |
| `APP_VOFA_RX_KEY_VALUE_SEPARATOR` | `':'` | 参数名和值之间的分隔符                   |
| `APP_VOFA_RX_FRAME_BUFFER_SIZE`   | `32U` | 接收帧缓存大小，包含末尾字符串结束符     |
| `APP_VOFA_RX_KEY_BUFFER_SIZE`     | `16U` | 通用结果中键名缓存大小，包含字符串结束符 |
| `APP_VOFA_RX_VALUE_COUNT`         | `8U`  | 可记录的不同键值数量                     |

例如，将命令改为 `[kp=35.000]`，把分隔符改成 `'='` 后重新编译烧录即可。键名不需要预先配置。当前格式要求一帧只包含一个参数，且起止符和分隔符均为单个字符。
