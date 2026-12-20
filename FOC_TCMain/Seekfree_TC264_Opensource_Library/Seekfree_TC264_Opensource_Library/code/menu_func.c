#include "menu_func.h"
#include "menu.h"
/*万物皆函数功能 所有功能设置函数 参数传入arg*/

/** \brief 整数编辑功能
  * \param arg 参数指针
  * \return 无
  */
void menu_intEdit_Function(void *arg)
{
    menu_intEdit_t *item = (menu_intEdit_t *)arg;
    ips200_set_color(MENU_NORMAL_COLOR, RGB565_WHITE); ips200_clear(); // 清屏
    ips200_set_color(MENU_NORMAL_COLOR, RGB565_WHITE); ips200_show_string(0, 0, item->name); // 显示菜单项名称
    ips200_set_color(MENU_NORMAL_COLOR, RGB565_WHITE); ips200_show_string(0, MENU_WORD_SIZE*2, "Step: "); // 提示信息
    ips200_set_color(MENU_NORMAL_COLOR, RGB565_WHITE); ips200_show_string(0, MENU_WORD_SIZE, "Value: "); // 提示信息
    int value_backup = *(item->value); // 保存进入编辑前的值
    while(1)
    {
        ips200_set_color(MENU_HIGHLIGHT_COLOR, RGB565_WHITE); ips200_show_int(128, MENU_WORD_SIZE, *(item->value), 10); // 显示当前值
        ips200_set_color(MENU_HIGHLIGHT_COLOR, RGB565_WHITE); ips200_show_int(128, MENU_WORD_SIZE*2, item->step, 10); // 显示步长
        menu_key_behavior(); // 获取按键动作
        switch (menu_Key_state)
        {
            case MENU_UP:
                *(item->value) -= item->step;
                menu_Key_state = MENU_IDLE; // 重置按键状态
                system_delay_ms(50); 
                break;
            case MENU_DOWN:
                *(item->value) += item->step;
                menu_Key_state = MENU_IDLE; // 重置按键状态
                system_delay_ms(50);
                break;
            case MENU_CONFIRM:
                return; // 确认后退出编辑
            case MENU_BACK:
                *(item->value) = value_backup; // 恢复到之前的值
                return; // 返回后退出编辑
            default:
                system_delay_ms(20);//什么都不做就20毫秒后刷
                break;
        }
    }
}


/** \brief 浮点数编辑功能
  * \param arg 参数指针
  * \return 无
  */
void menu_floatEdit_Function(void *arg)
{
    menu_floatEdit_t *item = (menu_floatEdit_t *)arg;
    ips200_set_color(MENU_NORMAL_COLOR, RGB565_WHITE); ips200_clear(); // 清屏
    ips200_set_color(MENU_NORMAL_COLOR, RGB565_WHITE); ips200_show_string(0, 0, item->name); // 显示菜单项名称
    ips200_set_color(MENU_NORMAL_COLOR, RGB565_WHITE); ips200_show_string(0, MENU_WORD_SIZE*2, "Step: "); // 提示信息
    ips200_set_color(MENU_NORMAL_COLOR, RGB565_WHITE); ips200_show_string(0, MENU_WORD_SIZE, "Value: "); // 提示信息
    float value_backup = *(item->value); // 保存进入编辑前的值
    while(1)
    {
        ips200_set_color(MENU_HIGHLIGHT_COLOR, RGB565_WHITE); ips200_show_float(128, MENU_WORD_SIZE, *(item->value), 5, 5); // 显示当前值
        ips200_set_color(MENU_HIGHLIGHT_COLOR, RGB565_WHITE); ips200_show_float(128, MENU_WORD_SIZE*2, item->step, 5, 5); // 显示步长
        menu_key_behavior(); // 获取按键动作
        switch (menu_Key_state)
        {
            case MENU_UP:
                *(item->value) += item->step;
                menu_Key_state = MENU_IDLE; // 重置按键状态
                system_delay_ms(50); 
                break;
            case MENU_DOWN:
                *(item->value) -= item->step;
                menu_Key_state = MENU_IDLE; // 重置按键状态
                system_delay_ms(50);
                break;
            case MENU_CONFIRM:
                return; // 确认后退出编辑
            case MENU_BACK:
                *(item->value) = value_backup; // 恢复到之前的值
                return; // 返回后退出编辑
            default:
                break;
        }    
    }
}

// 当前菜单固定8x16字体、240x320竖屏，数值区x=128可见14字符。
// 缓存按物理屏幕20行分配，不使用根菜单的MENU_MAX_ITEMS，也不申请堆内存。
#define MENU_SHOW_ROWS 20
#define MENU_SHOW_CHARS 14
typedef union {
    int32 signed_value;
    uint32 unsigned_value;
    float float_value;
    char text[MENU_SHOW_CHARS + 1];
} menu_show_snapshot_t;

void menu_show_Function(void *arg)
{
    menu_show_item_t *items = (menu_show_item_t *)arg;
    menu_show_snapshot_t previous[MENU_SHOW_ROWS] = {{0}};
    MenuShowType previous_type[MENU_SHOW_ROWS];
    uint8 previous_null[MENU_SHOW_ROWS] = {0};
    uint32 frequency = (uint32)IfxStm_getFrequency(&MODULE_STM0);
    uint32 interval = frequency / 50u + ((frequency % 50u) != 0u); // 向上取整，至少20ms
    uint32 last_draw = 0;
    uint8 first = 1;
    if(items == NULL) return;
    ips200_set_color(MENU_NORMAL_COLOR, RGB565_WHITE); ips200_clear();
    for(int i = 0; i < MENU_SHOW_ROWS && items[i].name != NULL; i++)
    {
        ips200_show_string(0, i * MENU_WORD_SIZE, items[i].name);
    }
    while(1)
    {
        uint32 now = IfxStm_getLower(&MODULE_STM0);
        if(first || (frequency != 0u && (uint32)(now - last_draw) >= interval))
        {
            uint8 drawn = 0;
            for(int i = 0; i < MENU_SHOW_ROWS && items[i].name != NULL; i++)
            {
                menu_show_snapshot_t current;
                MenuShowType type = items[i].type;
                void *source = items[i].value;
                uint8 is_null = (source == NULL);
                memset(&current, 0, sizeof(current));
                if(!is_null)
                {
                    switch(type)
                    {
                        case MENU_SHOW_INT: current.signed_value = *(volatile int *)source; break;
                        case MENU_SHOW_INT16: current.signed_value = *(volatile int16 *)source; break;
                        case MENU_SHOW_INT32: current.signed_value = *(volatile int32 *)source; break;
                        case MENU_SHOW_UINT8: current.unsigned_value = *(volatile uint8 *)source; break;
                        case MENU_SHOW_UINT16: current.unsigned_value = *(volatile uint16 *)source; break;
                        case MENU_SHOW_UINT32: current.unsigned_value = *(volatile uint32 *)source; break;
                        case MENU_SHOW_FLOAT: current.float_value = *(volatile float *)source; break;
                        case MENU_SHOW_STRING:
                            for(int j = 0; j < MENU_SHOW_CHARS; j++)
                            {
                                char ch = ((volatile const char *)source)[j];
                                current.text[j] = ch;
                                if(ch == '\0') break;
                            }
                            break;
                        default: break;
                    }
                }
                // 比较和显示同一份按真实宽度读取的快照；浮点按位比较可稳定处理NaN。
                if(first || type != previous_type[i] || is_null != previous_null[i] ||
                   memcmp(&current, &previous[i], sizeof(current)) != 0)
                {
                    ips200_set_color(MENU_HIGHLIGHT_COLOR, RGB565_WHITE);
                    ips200_show_string(128, i * MENU_WORD_SIZE, "              "); // 清旧值尾部
                    if(!is_null)
                    {
                        switch(type)
                        {
                            case MENU_SHOW_INT:
                            case MENU_SHOW_INT16:
                            case MENU_SHOW_INT32:
                                ips200_show_int(128, i * MENU_WORD_SIZE, current.signed_value, 10); break;
                            case MENU_SHOW_UINT8:
                            case MENU_SHOW_UINT16:
                            case MENU_SHOW_UINT32:
                                ips200_show_uint(128, i * MENU_WORD_SIZE, current.unsigned_value, 10); break;
                            case MENU_SHOW_FLOAT:
                                ips200_show_float(128, i * MENU_WORD_SIZE, current.float_value, 5, 5); break;
                            case MENU_SHOW_STRING:
                                ips200_show_string(128, i * MENU_WORD_SIZE, current.text); break;
                            default: break;
                        }
                    }
                    previous[i] = current;
                    previous_type[i] = type;
                    previous_null[i] = is_null;
                    drawn = 1;
                }
            }
            if(drawn) last_draw = IfxStm_getLower(&MODULE_STM0); // 从本次绘制完成计时
            first = 0;
        }
        menu_key_behavior(); // 无固定延时，每轮仍处理输入和返回
        if(menu_Key_state == MENU_BACK)
        {
            menu_Key_state = MENU_IDLE;
            return;
        }
        menu_Key_state = MENU_IDLE;
    }
}
