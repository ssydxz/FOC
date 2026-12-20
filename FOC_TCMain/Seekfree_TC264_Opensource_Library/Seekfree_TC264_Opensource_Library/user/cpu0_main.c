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
* 文件名称          cpu0_main
* 公司名称          成都逐飞科技有限公司
* 版本信息          查看 libraries/doc 文件夹内 version 文件 版本说明
* 开发环境          ADS v1.10.2
* 适用平台          TC264D
* 店铺链接          https://seekfree.taobao.com/
*
* 修改记录
* 日期              作者                备注
* 2022-09-15       pudding            first version
********************************************************************************************************************/
#include "zf_common_headfile.h"
#include "../code/rotary_encoder.h"
#include "../code/menu.h"
#include "uart_withmain.h"
#include "uart_data.h"
#pragma section all "cpu0_dsram"
// 将全局变量放在 CPU0 的 RAM 中



int core0_main(void)
{
    clock_init(); // 获取时钟频率，务必保留
    Rotary_Encoder_Init(); // 初始化旋转编码器和低电平按下的按键
    debug_init(); // 初始化默认调试串口
    Uart_WithMain_Init(); // 初始化串口
    ips200_init(IPS200_TYPE_SPI); // 按主板原理图使用 SPI1 驱动 IPS200
    menu_init(); // 初始化菜单
    pit_ms_init(CCU60_CH0, 1); // 每1ms采集旋转信号，按键在中断内20分频至20毫秒
    pit_us_init(CCU60_CH1, 100); // 每10毫秒解析电调回传的速度/角度数据



    cpu_wait_event_ready(); // 等待所有核心初始化完毕
    //system_delay_ms             (1000);
    while (TRUE)
    {
        // Driver_Uart_Process(); // 解析电调回传的速度/角度数据
        menu_run(); // 主循环处理菜单输入和屏幕显示
        Data_SendAll();
//         Rx_Parse();
        printf("%.5f,%.5f,%.5f,%.5f,%.5f,%.5f,%.5f,%.5f,%.5f,%.5f,%.5f,%d\r\n",Mag_Encoder_Info.theta_deg,
                                                                                    Mag_Encoder_Info.omega_deg,
                                                                                    Mag_Encoder_Info.theta_rad,
                                                                                    Mag_Encoder_Info.omega_rad,
                                                                                    Phase3_Current.a,
                                                                                    Phase3_Current.b,
                                                                                    Phase3_Current.c,
                                                                                    Clarke2_Current.alpha,
                                                                                    Clarke2_Current.beta,
                                                                                    Park2_Current.d,
                                                                                    Park2_Current.q,
                                                                                    fail_reason
                                                        ); // 打印接收到的数据
//         printf("%.5f\r\n",test2);
        
    }
       
}


#pragma section all restore
