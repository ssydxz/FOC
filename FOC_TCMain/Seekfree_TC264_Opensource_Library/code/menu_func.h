#ifndef __MENU_FUNC_H
#define __MENU_FUNC_H
#include"zf_common_headfile.h"
/**
 * @brief 菜单功能函数头文件
 * 为配套的菜单系统提供功能函数的声明和宏定义
 * 菜单提供了传参入口和功能函数入口,本菜单的主题是万物皆插件 所有插件可以在本文件中编写并且在菜单主题调用
 * 当你设计的功能是无参函数 那么最好 你只需要结构体中void *arg = NULL,然后在功能函数中直接使用即可
 * 当你设计的功能是有参函数 那么你需要在结构体中定义void *arg = &your_struct,然后在功能函数中使用menu_intEdit_t *item = (menu_intEdit_t *)arg;来获取参数
 * 你可以在这里定义自己的功能函数,然后在菜单中调用,也可以直接调用你工程中的函数,只要你保证函数的参数和返回值符合要求即可
 *
 * typedef struct menu_item {
    const char *name;              // 菜单显示名称
    struct menu_item *children;    // 子菜单指针 (如果为NULL，则说明是功能项)
    menu_action_t action;          // 具体执行的动作 (如果是文件夹，此项为NULL)
    void *arg;                      // 动作函数的参数 (如果是文件夹，此项为NULL)
} menu_item_t;
 */


/**
 * @brief 编辑整数菜单项的函数
 * @param arg 指向menu_intEdit_t结构体的指针
 */

typedef struct menu_intEdit {
    const char *name;              // 菜单显示名称
    int *value;                    // 指向要编辑的整数变量
    int step;                       // 步长
} menu_intEdit_t;

uint8 menu_intEdit_Function(void *arg);
#define EDIT_ITEM_INT(name, var, step)                                       \
    menu_intEdit_t name = { #var, &var, step };                          \
    menu_intEdit_t *name##_ptr = &name






/**
 * @brief 编辑浮点数菜单项的函数
 * @param arg 指向menu_floatEdit_t结构体的指针
 */
typedef struct menu_floatEdit {
    const char *name;              // 菜单显示名称
    float *value;                  // 指向要编辑的浮点变量
    float step;                    // 步长
} menu_floatEdit_t;
uint8 menu_floatEdit_Function(void *arg);
#define EDIT_ITEM_FLOAT(name, var, step)                                 \
    menu_floatEdit_t name = { #var, &var, step };                        \
    menu_floatEdit_t *name##_ptr = &name


/*
 * @brief 显示菜单项的函数
 * @param arg 指向menu_show_item_t结构体的指针
 * 单页可以显示多组数据,尾行要写一个哨兵数组去判断停止
 */
typedef enum {
    MENU_SHOW_INT = 0,
    MENU_SHOW_FLOAT,
    MENU_SHOW_STRING,
    MENU_SHOW_INT16,             // int16，按真实宽度读取
    MENU_SHOW_INT32,             // int32
    MENU_SHOW_UINT8,             // uint8
    MENU_SHOW_UINT16,            // uint16
    MENU_SHOW_UINT32             // uint32，全量程无符号显示
} MenuShowType;

typedef struct menu_show_item{
    const char *name;              // 菜单显示名称
    void *value;             // 指向要显示的值
    MenuShowType type;         // 值的类型
} menu_show_item_t;
uint8 menu_show_Function(void *arg);


#endif
