/*********************************************************************************************************************
* TC264 Opensourec Library 即（TC264 开源库）是一个基于官方 SDK 接口的第三方开源库
* Copyright (c) 2022 SEEKFREE 逐飞科技
*
* 本文件是 TC264 开源库的一部分
*
* TC264 开源库 是免费软件
* 您可以根据自由软件基金会发布的 GPL（GNU General Public License，即 GNU通用公共许可证）的条款
* 即 GPL 的第3版（即 GPL3.0）或（您选择的）任何后来的版本，重新发布和/或修改它
*
* 本开源库的发布是希望它能发挥作用，但并未对其作任何的保证
* 甚至没有隐含的适销性或适合特定用途的保证
* 更多细节请参见 GPL
*
* 您应该在收到本开源库的同时收到一份 GPL 的副本
* 如果没有，请参阅<https://www.gnu.org/licenses/>
*
* 额外注明：
* 本开源库使用 GPL3.0 开源许可证协议 以上许可申明为译文版本
* 许可申明英文版在 libraries/doc 文件夹下的 GPL3_permission_statement.txt 文件中
* 许可证副本在 libraries 文件夹下 即该文件夹下的 LICENSE 文件
* 欢迎各位使用并传播本程序 但修改内容时必须保留逐飞科技的版权声明（即本声明）
*
* 文件名称          zf_driver_uart
* 公司名称          成都逐飞科技有限公司
* 版本信息          查看 libraries/doc 文件夹内 version 文件 版本说明
* 开发环境          ADS v1.10.2
* 适用平台          TC264D
* 店铺链接          https://seekfree.taobao.com/
*
* 修改记录
* 日期              作者                备注
* 2022-09-15       pudding            first version
* 2023-10-07       pudding            新增统一回调函数指针
********************************************************************************************************************/

#ifndef _zf_driver_uart_h_
#define _zf_driver_uart_h_

#include "ifxAsclin_Asc.h"
#include "zf_common_typedef.h"

typedef enum            // 枚举串口引脚 此枚举定义不允许用户修改
{
    UART0_TX_P14_0,     // 串口0 发送引脚可选范围
    UART0_TX_P14_1,
    UART0_TX_P15_2,
    UART0_TX_P15_3,

    UART1_TX_P02_2,     // 串口1 发送引脚可选范围
    UART1_TX_P11_12,
    UART1_TX_P15_0,
    UART1_TX_P15_1,
    UART1_TX_P15_4,
    UART1_TX_P15_5,
    UART1_TX_P20_10,
    UART1_TX_P33_12,
    UART1_TX_P33_13,

    UART2_TX_P02_0,     // 串口2 发送引脚可选范围
    UART2_TX_P10_5,
    UART2_TX_P14_2,
    UART2_TX_P14_3,
    UART2_TX_P33_8,
    UART2_TX_P33_9,

    UART3_TX_P00_0,     // 串口3 发送引脚可选范围
    UART3_TX_P00_1,
    UART3_TX_P15_6,
    UART3_TX_P15_7,
    UART3_TX_P20_0,
    UART3_TX_P20_3,
    UART3_TX_P21_7,
}uart_tx_pin_enum;


typedef enum            // 枚举串口引脚 此枚举定义不允许用户修改
{

    UART0_RX_P14_1,     // 串口0 接收引脚可选范围
    UART0_RX_P15_3,

    UART1_RX_P02_3,     // 串口1 接收引脚可选范围
    UART1_RX_P11_10,
    UART1_RX_P15_1,
    UART1_RX_P15_5,
    UART1_RX_P20_9,
    UART1_RX_P33_13,

    UART2_RX_P02_0,     // 串口2 接收引脚可选范围
    UART2_RX_P02_1,
    UART2_RX_P10_6,
    UART2_RX_P14_3,
    UART2_RX_P33_8,

    UART3_RX_P00_1,     // 串口3 接收引脚可选范围
    UART3_RX_P15_7,
    UART3_RX_P20_3,
    UART3_RX_P21_6,
}uart_rx_pin_enum;


typedef enum            // 枚举串口号 此枚举定义不允许用户修改
{
    UART_0,
    UART_1,
    UART_2,
    UART_3,
}uart_index_enum;

//创建串口handle变量
extern IfxAsclin_Asc uart0_handle;
extern IfxAsclin_Asc uart1_handle;
extern IfxAsclin_Asc uart2_handle;
extern IfxAsclin_Asc uart3_handle;

//====================================================串口 基础函数====================================================
//-------------------------------------------------------------------------------------------------------------------
// 函数简介       串口发送单个字节
// 参数说明       uartn           串口号 参照 uart_index_enum 枚举体定义
// 参数说明       dat             要发送的字节
// 返回参数       void
// 使用示例       uart_write_byte(UART_1, 0x5A);
// 备注信息       底层写入发送 FIFO 后立即返回
//-------------------------------------------------------------------------------------------------------------------
void    uart_write_byte                     (uart_index_enum uartn, const uint8 dat);
//-------------------------------------------------------------------------------------------------------------------
// 函数简介       串口发送数组
// 参数说明       uartn           串口号 参照 uart_index_enum 枚举体定义
// 参数说明       *buff           要发送的数组首地址
// 参数说明       len             发送字节数
// 返回参数       void
// 使用示例       uart_write_buffer(UART_1, buf, 7);
// 备注信息       按字节原样发送 二进制帧(如 0xA5 协议包)用此函数
//-------------------------------------------------------------------------------------------------------------------
void    uart_write_buffer                   (uart_index_enum uartn, const uint8 *buff, uint32 len);
//-------------------------------------------------------------------------------------------------------------------
// 函数简介       串口发送字符串
// 参数说明       uartn           串口号 参照 uart_index_enum 枚举体定义
// 参数说明       *str            以 0 结尾的字符串首地址
// 返回参数       void
// 使用示例       uart_write_string(UART_1, "SET-DUTY,1000,500\r\n");
// 备注信息       内部逐字节调用 uart_write_byte 直到字符串结束符
//-------------------------------------------------------------------------------------------------------------------
void    uart_write_string                   (uart_index_enum uartn, const char *str);

//-------------------------------------------------------------------------------------------------------------------
// 函数简介       读取串口接收数据 阻塞等待
// 参数说明       uartn           串口号 参照 uart_index_enum 枚举体定义
// 返回参数       uint8           接收到的字节
// 使用示例       uint8 dat = uart_read_byte(UART_1);
// 备注信息       接收 FIFO 为空时会一直死等 主循环中慎用 非阻塞场景请用 uart_query_byte
//-------------------------------------------------------------------------------------------------------------------
uint8   uart_read_byte                      (uart_index_enum uartn);
//-------------------------------------------------------------------------------------------------------------------
// 函数简介       查询式读取串口数据 非阻塞
// 参数说明       uartn           串口号 参照 uart_index_enum 枚举体定义
// 参数说明       *dat            存放接收到字节的地址
// 返回参数       uint8           1=读到一字节 0=当前无数据
// 使用示例       uint8 dat; if(uart_query_byte(UART_1, &dat)) { ... }
// 备注信息       典型用法是在接收中断里 while 循环配合 FIFO 把数据全部取出
//-------------------------------------------------------------------------------------------------------------------
uint8   uart_query_byte                     (uart_index_enum uartn, uint8 *dat);

//-------------------------------------------------------------------------------------------------------------------
// 函数简介       串口发送中断 打开或关闭
// 参数说明       uartn           串口号 参照 uart_index_enum 枚举体定义
// 参数说明       status          1=打开中断 0=关闭中断
// 返回参数       void
// 使用示例       uart_tx_interrupt(UART_2, 1);
// 备注信息       初始化默认关闭 使用发送中断前需先打开 并注册对应中断服务函数
//-------------------------------------------------------------------------------------------------------------------
void    uart_tx_interrupt                   (uart_index_enum uartn, uint32 status);
//-------------------------------------------------------------------------------------------------------------------
// 函数简介       串口接收中断 打开或关闭
// 参数说明       uartn           串口号 参照 uart_index_enum 枚举体定义
// 参数说明       status          1=打开中断 0=关闭中断
// 返回参数       void
// 使用示例       uart_rx_interrupt(UART_2, 1);
// 备注信息       电调通信需在 uart_init 之后手动打开接收中断 才能在中断里收到字节
//-------------------------------------------------------------------------------------------------------------------
void    uart_rx_interrupt                   (uart_index_enum uartn, uint32 status);

//-------------------------------------------------------------------------------------------------------------------
// 函数简介       SBUS 接收专用初始化 8 数据位 + 偶校验 + 2 停止位
// 参数说明       uartn           串口号 参照 uart_index_enum 枚举体定义
// 参数说明       baud            波特率 SBUS 常用 100000
// 参数说明       tx_pin          发送引脚 参照 uart_tx_pin_enum 枚举体定义
// 参数说明       rx_pin          接收引脚 参照 uart_rx_pin_enum 枚举体定义
// 返回参数       void
// 使用示例       uart_sbus_init(UART_1, 100000, UART1_TX_P02_2, UART1_RX_P02_3);
// 备注信息       与 uart_init 的区别 带偶校验和 2 停止位 且默认开接收中断 关发送中断
//-------------------------------------------------------------------------------------------------------------------
void    uart_sbus_init                      (uart_index_enum uartn, uint32 baud, uart_tx_pin_enum tx_pin, uart_rx_pin_enum rx_pin);
//-------------------------------------------------------------------------------------------------------------------
// 函数简介       串口常规初始化
// 参数说明       uartn           串口号 参照 uart_index_enum 枚举体定义
// 参数说明       baud            波特率 如 115200 460800
// 参数说明       tx_pin          发送引脚 参照 uart_tx_pin_enum 枚举体定义
// 参数说明       rx_pin          接收引脚 参照 uart_rx_pin_enum 枚举体定义
// 返回参数       void
// 使用示例       uart_init(UART_0, 115200, UART0_TX_P14_0, UART0_RX_P14_1);
// 备注信息       使用默认帧格式 收发中断默认均关闭 需要中断方式收发时再单独打开
//-------------------------------------------------------------------------------------------------------------------
void    uart_init                           (uart_index_enum uartn, uint32 baud, uart_tx_pin_enum tx_pin, uart_rx_pin_enum rx_pin);
//====================================================串口 基础函数====================================================

//=================================================兼容旧版本开源库接口名称=================================================
#ifdef  COMPATIBLE_WITH_OLDER_VERSIONS
#define uart_putchar(uart_n, dat)           (uart_write_byte((uart_n), (dat)))
#define uart_putbuff(uart_n, buff, len)     (uart_write_buffer((uart_n), (buff), (len)))
#define uart_putstr(uart_n, str)            (uart_write_string((uart_n), (str)))

#define uart_getchar(uart_n, dat)           (*(dat) = uart_read_byte((uart_n)))
#define uart_query(uart_n, dat)             (uart_query_byte((uart_n), (dat)))

#define uart_tx_irq(uart_n, status)         (uart_tx_interrupt((uart_n), (status)))
#define uart_rx_irq(uart_n, status)         (uart_rx_interrupt((uart_n), (status)))
#endif
//=================================================兼容旧版本开源库接口名称=================================================

#endif
