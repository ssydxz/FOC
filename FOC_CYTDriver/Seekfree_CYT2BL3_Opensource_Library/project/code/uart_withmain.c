#include "zf_common_headfile.h"
#include "zf_common_fifo.h"
#include "zf_driver_uart.h"
#include "uart_withmain.h"
#include "string.h"
#include "mag_encoder.h"
#include "current_process.h"
#include "control.h"
#include "zeropoint.h"

// uint8 test_dataget_1 = 0;
// uint8 test_datasend_1 = 12;
fifo_struct fifo_uart_withmain;
uint8 fifo_uart_withmain_buffer[FIFO_UART_WITHMAIN_TX_BUFFER_SIZE];
uint8 Get_Command_Flag[Command_Number]={0};
/*数据表
  内部存地址和数据类型 */
  
DataMap_t DataMap_Get[Data_Number]=
{
    //{&test_dataget_1,Uint8},
    {&Motor_Mode,Uint8},
    {&is_MotorStart,Uint8},
    {&target_angle,Float},
    {&target_speed,Float},
    {NULL,NULL}
};
DataMap_t DataMap_Send[Data_Number]=
{
    {&Mag_Encoder_Info.theta_deg,Float},//角度
    {&Mag_Encoder_Info.omega_deg,Float},//角速度
    {&Mag_Encoder_Info.theta_rad,Float},//角度
    {&Mag_Encoder_Info.omega_rad,Float},//角速度
    {&offset_a,Uint16},//电流环0偏
    {&offset_c,Uint16},//电流环0偏
    {&Phase3_Current.a,Float},//电流a
    {&Phase3_Current.b,Float},//电流b
    {&Phase3_Current.c,Float},//电流c
    {&Clarke2_Current.alpha,Float},
    {&Clarke2_Current.beta,Float},
    {&Park2_Current.d,Float},
    {&Park2_Current.q,Float},
    //指令反馈
    {&Motor_Mode,Uint8},
    {&is_MotorStart,Uint8},
    {&target_angle,Float},
    {&target_speed,Float},
    {&fail_reason,Uint8},
    {NULL,Uint8}
};





void Uart_WithMain_Init(void)
{
    uart_init(UART_WITHMAIN_UART, UART_WITHMAIN_BAUDRATE, UART_WITHMAIN_TX_PIN, UART_WITHMAIN_RX_PIN);
    fifo_init(&fifo_uart_withmain, FIFO_DATA_8BIT, fifo_uart_withmain_buffer,sizeof(fifo_uart_withmain_buffer));   
    uart_tx_interrupt                   (UART_WITHMAIN_UART, 0);
    uart_rx_interrupt                   (UART_WITHMAIN_UART, 1);
}



void Rx_Parse(void)
{
    
    bool is_data = false;//数据是否完整且正确
    bool is_byte=false;
    uint8 byte[7];
    uint32 length = sizeof(byte);
    uint8 retry_times=50;
    fifo_state_enum results[7]={FIFO_SUCCESS};
    for(uint8 i=0;i<retry_times;i++)
    {
        if(fifo_used(&fifo_uart_withmain)<7)continue;
        results[0]=fifo_read_element(&fifo_uart_withmain, &byte[0], FIFO_READ_AND_CLEAN);
        if(results[0]==FIFO_SUCCESS&&byte[0]==0xA5)
        {
            is_byte=true;
            for(uint8 j=1;j<7;j++)
            {
                results[j]=fifo_read_element(&fifo_uart_withmain,&byte[j],FIFO_READ_AND_CLEAN);
                if(results[j]!=FIFO_SUCCESS)
                {
                    is_byte=false;
                    break;
                }

            }
            if(is_byte==true)break;
            
        }
    }
    if(is_byte==true)
    {
        uint8 check_sum=byte[0]+byte[1]+byte[2]+byte[3]+byte[4]+byte[5];
        if(check_sum==byte[6])
        {
            is_data=true;
        }
    }
    if(is_data)
    {
        if(byte[1]==0xFF)//获得的是命令
        {
            //解析命令
            bool command = false;
                if(byte[3]==0x08)
                {
                    command = true;
                }
                else if(byte[3]==0x80)
                {
                    command = false;
                }
                else
                {
                    return;
                }
            for(uint8 i=0;i<Command_Number;i++)//第3位决定是哪一个命令 第四位决定是设置还是关闭
            {
                
                if(byte[2]==(0x01<<i))
                {
                    Get_Command_Flag[i] = command;
                    
                    break;
                }
            }
        }
        else
        {
            uint32 raw=((uint32)byte[2] << 24)
                      |((uint32)byte[3] << 16)
                      |((uint32)byte[4] << 8)
                      |(uint32)byte[5];
            for(uint8 i=0;i<Data_Number;i++)
            {
                if(byte[1]==i&&DataMap_Get[i].data!=NULL)
                {
                    switch(DataMap_Get[i].Type)
                    {
                        case Uint8:
                            *(uint8*)DataMap_Get[i].data = (uint8)raw;
                            break;
                        case Uint16:
                            *(uint16*)DataMap_Get[i].data = (uint16)raw;
                            break;
                        case Uint32:
                            *(uint32*)DataMap_Get[i].data = raw;
                            break;
                        case Int8:
                            *(int8*)DataMap_Get[i].data = (int8)raw;
                            break;
                        case Int16:
                            *(int16*)DataMap_Get[i].data = (int16)raw;
                            break;
                        case Int32:
                            *(int32*)DataMap_Get[i].data = (int32)raw;
                            break;
                        case Float:
                            memcpy(DataMap_Get[i].data, &raw, sizeof(raw));
                            break;
                        default:
                            break;
                    }
                    break;
                }
            }
        }
    }
}

void Rx_CallBack(void)
{
    uint8 byte;
    if(uart_query_byte(UART_WITHMAIN_UART, &byte))
    {
        fifo_write_element(&fifo_uart_withmain, byte);    // 处理接收到的字节
    }
}

static void Data_Send(void*data,Data_TypeEnum type)
{
    uint8 send_buffer[7]={0};
    uint32 raw = 0;
    send_buffer[0] = 0xA5;//帧头
    for(uint8 i=0;i<Data_Number;i++)//第二位数字确定
    {
        if(DataMap_Send[i].data==data)
        {
            send_buffer[1] = i;
            break;
        }
    }
    switch(type)
    {
        case Uint8:
            raw = *(const uint8 *)data;
            break;
        case Uint16:
            raw = *(const uint16 *)data;
            break;
        case Uint32:
            raw = *(const uint32 *)data;
            break;
        case Int8:
            raw = *(const int8 *)data;
            break;
        case Int16:
            raw = *(const int16 *)data;
            break;
        case Int32:
            raw = *(const int32 *)data;
            break;
        case Float:
            memcpy(&raw, data, sizeof(raw));
            break;
        default:
            break;

    }
    send_buffer[2] = (uint8)(raw >> 24);
    send_buffer[3] = (uint8)(raw >> 16);
    send_buffer[4] = (uint8)(raw >> 8);
    send_buffer[5] = (uint8)raw;
    send_buffer[6] = send_buffer[0]+send_buffer[1]+send_buffer[2]+send_buffer[3]+send_buffer[4]+send_buffer[5];//校验和
    for(uint8 i=0;i<sizeof(send_buffer);i++)
    {
        uart_write_byte(UART_WITHMAIN_UART, send_buffer[i]);
    }
}
void Data_SendAll(void)
{
    for(uint8 i=0;DataMap_Send[i].data!=NULL;i++)
    {
        Data_Send(DataMap_Send[i].data,DataMap_Send[i].Type);
    }
}