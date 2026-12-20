#ifndef __UART_WITHMAIN_H
#define __UART_WITHMAIN_H

#include "zf_common_headfile.h"

#define UART_WITHMAIN_BAUDRATE 460800

#define UART_WITHMAIN_UART     (UART_0)            // 指定 debug uart 所使用的的串口 UART0 已分配给电调通讯
#define UART_WITHMAIN_TX_PIN   (UART0_TX_P14_0)
#define UART_WITHMAIN_RX_PIN   (UART0_RX_P14_1)
#define FIFO_UART_WITHMAIN_TX_BUFFER_SIZE  4096
//#define Command_Number 8
#define Data_Number 254

typedef enum
{
    NONE=0,
    Send_Data,
    Receive_Data,
    Send_Command,
    Receive_Command

}uart_withmain_mode_enum;
typedef enum
{
    Command_1=0,
    Command_Number
}uart_withmain_command_enum;//总共支持8个命令
// typedef enum
// {
//     Data_1=0,
//     Data_Number
// }uart_withmain_data_enum;//总共支持254个数据 因为FF让给命令了
typedef enum
{
    Uint8,
    Uint16,
    Uint32,
    Float,
    Int8,
    Int16,
    Int32
}Data_TypeEnum;
typedef struct
{
    void* data;
    Data_TypeEnum Type;
}DataMap_t;
void Uart_WithMain_Init(void);
void Rx_Parse(void);
void Rx_CallBack(void);
void Data_SendAll(void);


// extern uint8 test_dataget_1;
// extern uint8 test_datasend_1;
#endif
