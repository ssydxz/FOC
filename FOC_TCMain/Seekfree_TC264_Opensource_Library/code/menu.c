#include"menu.h"
#include "menu_func.h"
#include "rotary_encoder.h"
#include"zf_common_headfile.h"
#include "uart_data.h"

EDIT_ITEM_INT(switch_all,is_MotorStart , 1);
EDIT_ITEM_INT(mode,Motor_Mode , 1);
EDIT_ITEM_FLOAT(angle,target_angle,10.0);
EDIT_ITEM_FLOAT(speed,target_speed,10.0);







MenuState_TypeDef menu_Key_state = MENU_IDLE;
static menu_state_t s_menu_stack[MENU_MAX_ITEMS]; // 历史状态栈
static int s_stack_ptr = 0;                       // 栈顶指针 (0表示根目录)


static menu_item_t s_root_menu[] = {
    {"Switch All", NULL, menu_intEdit_Function,&switch_all},
    {"Mode",NULL,menu_intEdit_Function,&mode},
    {"Angle",NULL,menu_floatEdit_Function,&angle},
    {"Speed",NULL,menu_floatEdit_Function,&speed},




    {0}
};
/**
 * @brief 计算菜单项数量
 * @param menu 菜单项数组
 * @return 菜单项数量
 */
static int menu_count(const menu_item_t *menu)
{
    int count = 0;
    if (menu == NULL)
    {
        return 0;
    }
    while (menu[count].name != NULL)
    {
        count++;
    }
    return count;
}

void menu_init(void)
{
    ips200_set_font(IPS200_8X16_FONT);
    s_stack_ptr = 0;
    s_menu_stack[0].menu_list = s_root_menu;
    s_menu_stack[0].count = menu_count(s_root_menu);
    s_menu_stack[0].cursor = 0;
}
void menu_run(void)
{
    static uint8 is_task_execute=0;
    if(!is_task_execute)
    {    
        menu_key_behavior(); // 获取按键动作
        switch (menu_Key_state)
        {
            case MENU_UP:
                if (s_menu_stack[s_stack_ptr].cursor > 0)
                {
                    s_menu_stack[s_stack_ptr].cursor--;
                }
                menu_Key_state = MENU_IDLE; // 重置按键状态
                system_delay_ms(50); 
                break;
            case MENU_DOWN:
                if (s_menu_stack[s_stack_ptr].cursor < s_menu_stack[s_stack_ptr].count - 1)
                {
                    s_menu_stack[s_stack_ptr].cursor++;
               
                }
                menu_Key_state = MENU_IDLE; // 重置按键状态
                system_delay_ms(50);
                break;
            case MENU_CONFIRM:
                menu_Key_state = MENU_IDLE; // 重置按键状态
                system_delay_ms(50);
                if (s_menu_stack[s_stack_ptr].count <= 0 ||
                    s_menu_stack[s_stack_ptr].cursor < 0 ||
                    s_menu_stack[s_stack_ptr].cursor >= s_menu_stack[s_stack_ptr].count)
                {
                break;
                }
                if (s_menu_stack[s_stack_ptr].menu_list[s_menu_stack[s_stack_ptr].cursor].children != NULL)
                {
                    // 进入子菜单前检查历史状态栈空间
                    if (s_stack_ptr >= MENU_MAX_ITEMS - 1)
                    {
                        break;
                    }
                    menu_item_t *children = s_menu_stack[s_stack_ptr].menu_list[s_menu_stack[s_stack_ptr].cursor].children;
                    int count = menu_count(children);
                    if (count == 0)
                    {
                        break;
                    }
                    s_stack_ptr++;
                    s_menu_stack[s_stack_ptr].menu_list = children;
                    s_menu_stack[s_stack_ptr].count = count;
                    s_menu_stack[s_stack_ptr].cursor = 0;
                }
                else if (s_menu_stack[s_stack_ptr].menu_list[s_menu_stack[s_stack_ptr].cursor].action != NULL)
                {
                    // 执行功能项动作
                    is_task_execute=1;
                    ips200_clear(); // 清屏
                }
                menu_Key_state = MENU_IDLE; // 重置按键状态
                system_delay_ms(50);
                break;
            case MENU_BACK:
                if (s_stack_ptr > 0)
                {
                    s_stack_ptr--;
                }
                menu_Key_state = MENU_IDLE; // 重置按键状态
                system_delay_ms(50);
            default:
                break;
        }
        menu_Display(0); // 显示当前菜单
    }
    else
    {
        is_task_execute=s_menu_stack[s_stack_ptr].menu_list[s_menu_stack[s_stack_ptr].cursor].action(s_menu_stack[s_stack_ptr].menu_list[s_menu_stack[s_stack_ptr].cursor].arg);
        if(!is_task_execute)//功能函数退出 强制刷新一次屏幕
        {
            menu_Display(1);
        }
    }
}


/**
 * @brief 显示菜单
 * @param menu 要显示的菜单
 * @param forse_flag 强制刷新标志
 */
void menu_Display(uint8_t forse_flag)
{   
    if(!forse_flag)
    {
        static int s_stack_ptr_last = -1; 
        static int cursor_last = -1; 
        if(s_stack_ptr != s_stack_ptr_last || s_menu_stack[s_stack_ptr].cursor != cursor_last)
        {
            ips200_set_color(MENU_NORMAL_COLOR, RGB565_WHITE); ips200_clear(); // 清屏
            for (int i = 0; i < s_menu_stack[s_stack_ptr].count; i++)
            {
                if (i == s_menu_stack[s_stack_ptr].cursor)
                {
                    ips200_set_color(MENU_HIGHLIGHT_COLOR, RGB565_WHITE); ips200_show_string(0, i * MENU_WORD_SIZE, s_menu_stack[s_stack_ptr].menu_list[i].name); // 高亮显示当前光标位置
                }
                else
                {
                    ips200_set_color(MENU_NORMAL_COLOR, RGB565_WHITE); ips200_show_string(0, i * MENU_WORD_SIZE, s_menu_stack[s_stack_ptr].menu_list[i].name); // 显示其他菜单项
                }
            }
        }
        ips200_set_color(RGB565_BLACK, RGB565_WHITE); ips200_show_int(0, MENU_SCREEN_HEIGHT - MENU_WORD_SIZE, s_stack_ptr, 2); // 显示当前层级
        s_stack_ptr_last = s_stack_ptr;  // 保存上一次的栈顶指针
        cursor_last = s_menu_stack[s_stack_ptr].cursor; // 保存上一次的光标位置
    }
    else
    {
        ips200_set_color(MENU_NORMAL_COLOR, RGB565_WHITE); ips200_clear(); // 清屏
        for (int i = 0; i < s_menu_stack[s_stack_ptr].count; i++)
        {
            if (i == s_menu_stack[s_stack_ptr].cursor)
            {
                ips200_set_color(MENU_HIGHLIGHT_COLOR, RGB565_WHITE); ips200_show_string(0, i * MENU_WORD_SIZE, s_menu_stack[s_stack_ptr].menu_list[i].name); // 高亮显示当前光标位置
            }
            else
            {
                ips200_set_color(MENU_NORMAL_COLOR, RGB565_WHITE); ips200_show_string(0, i * MENU_WORD_SIZE, s_menu_stack[s_stack_ptr].menu_list[i].name); // 显示其他菜单项
            }
        }
        ips200_set_color(RGB565_BLACK, RGB565_WHITE); ips200_show_int(0, MENU_SCREEN_HEIGHT - MENU_WORD_SIZE, s_stack_ptr, 2); // 显示当前层级
    }
}
/* 将编码器输入转换为原菜单的按键状态。 */
void menu_key_behavior(void)
{
    static int32 pending_rotation = 0;
    rotary_key_event_t event;

    if (menu_Key_state != MENU_IDLE)
    {
        return;
    }
    /* 上一次累计的脉冲处理完后再读取，保留每个脉冲对应的一步。 */
    if (pending_rotation == 0)
    {
        pending_rotation = Rotary_Encoder_TakeDelta();
    }
    event = Rotary_Key_GetEvent();
    if (event == ROTARY_KEY_CLICK)
    {
        menu_Key_state = MENU_CONFIRM;
    }
    else if (event == ROTARY_KEY_DOUBLE_CLICK)
    {
        menu_Key_state = MENU_BACK;
    }
    else if (pending_rotation > 0)
    {
        --pending_rotation;
        menu_Key_state = MENU_UP;  // 顺时针向下
    }
    else if (pending_rotation < 0)
    {
        ++pending_rotation;
        menu_Key_state = MENU_DOWN;    // 逆时针向上
    }
}