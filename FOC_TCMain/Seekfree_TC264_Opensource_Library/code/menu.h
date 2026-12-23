#ifndef __MENU_H
#define __MENU_H

#include <stdint.h>
#include "zf_common_headfile.h"
#include "rotary_encoder.h"

#define MENU_MAX_ITEMS                                 10//暂时没有在使用呢 包括行数也没有
#define MENU_MAX_DISPLAY                               10//一共20行 十行用来显示一些图像什么的
#define MENU_WORD_SIZE                                 16
#define MENU_STRING_LENTH                              MENU_WORD_SIZE*32
#define MENU_HIGHLIGHT_COLOR                           RGB565_RED
#define MENU_NORMAL_COLOR                              RGB565_BLACK
#define MENU_SCREEN_WIDTH                              240
#define MENU_SCREEN_HEIGHT                             320
/**
 * @brief 菜单按键状态枚举
 */
typedef enum
{
   MENU_IDLE = 0,
   MENU_UP,
   MENU_DOWN,
   MENU_UP_CONTINUOUS,
   MENU_DOWN_CONTINUOUS,
   MENU_CONFIRM,
   MENU_BACK
} MenuState_TypeDef;

/**
 * @brief 菜单动作函数指针类型
 */
typedef uint8 (*menu_action_t)(void *arg);
/**
 * @brief 菜单项结构体
 */
typedef struct menu_item {
    const char *name;              // 菜单显示名称
    struct menu_item *children;    // 子菜单指针 (如果为NULL，则说明是功能项)
    menu_action_t action;          // 具体执行的动作 (如果是文件夹，此项为NULL)
    void *arg;                      // 动作函数的参数 (如果是文件夹，此项为NULL)
} menu_item_t;
/**
 * @brief 菜单状态结构体
 */
typedef struct {
    menu_item_t *menu_list;        // 当前层级的菜单表
    int count;                     // 当前层级总数
    int cursor;                    // 当前光标位置
} menu_state_t;

extern MenuState_TypeDef menu_Key_state;
extern int16 Motor_PWM;




extern float test1;
extern float test2;








void menu_init(void);
void menu_run(void);
void menu_Display(uint8_t forse_flag);
void menu_key_behavior(void);
#endif