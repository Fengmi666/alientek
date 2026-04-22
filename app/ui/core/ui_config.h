/**
 * @file ui_config.h
 * @brief UI系统配置头文件
 *
 * 定义UI系统的颜色、尺寸、样式等配置宏
 * 所有UI相关的可配置参数都集中在这里
 * 修改这些值可以快速调整整个UI的外观和布局
 *
 * 颜色格式说明：
 * 颜色使用RGB888格式，存储在32位uint32_t中
 * 格式为 0x00RRGGBB，其中：
 * - 最高字节 0x00 为Alpha通道（保留，未使用）
 * - 次高字节为Red（红色分量，0-255）
 * - 次低字节为Green（绿色分量，0-255）
 * - 最低字节为Blue（蓝色分量，0-255）
 *
 * 例如：0x0000A0FF 表示不透明蓝色（Alpha=0, R=0, G=160, B=255）
 */

#ifndef __UI_CONFIG_H__
#define __UI_CONFIG_H__

#include <stdint.h>

/**
 * @name UI颜色配置
 *
 * 定义UI系统使用的颜色常量
 * @{
 */

/**
 * @brief 背景颜色
 *
 * 主屏幕背景色，深蓝色调
 * RGB: R=34, G=51, B=68
 */
#define UI_COLOR_BG              0x00223344

/**
 * @brief 状态栏背景颜色
 *
 * 顶部状态栏的背景色，黑色系
 * RGB: R=17, G=17, B=17
 */
#define UI_COLOR_STATUS_BAR      0x00111111

/**
 * @brief 底部工具栏背景颜色
 *
 * 底部按钮栏的背景色，黑色系
 * RGB: R=34, G=34, B=34
 */
#define UI_COLOR_BOTTOM_BAR      0x00222222

/**
 * @brief 主色调/强调色
 *
 * 用于重要文字和元素，如当前选中的按钮文字
 * RGB: R=0, G=160, B=255 (纯蓝色)
 */
#define UI_COLOR_PRIMARY         0x0000A0FF

/**
 * @brief 常规文本颜色
 *
 * 普通文字显示的颜色，白色
 * RGB: R=255, G=255, B=255
 */
#define UI_COLOR_TEXT            0x00FFFFFF

/**
 * @brief 暗淡文本颜色
 *
 * 用于次要信息、提示文字等
 * RGB: R=170, G=170, B=170 (灰色)
 */
#define UI_COLOR_TEXT_DIM        0x00AAAAAA

/**
 * @brief 按钮默认背景颜色
 *
 * 可点击按钮的默认背景色
 * RGB: R=52, G=68, B=85
 */
#define UI_COLOR_BUTTON          0x00334455

/** @} */

/**
 * @name 状态栏尺寸配置
 *
 * 定义顶部状态栏的位置和高度
 * @{
 */

/**
 * @brief 状态栏高度
 *
 * 状态栏占用的垂直像素高度
 */
#define UI_STATUS_BAR_HEIGHT     25

/**
 * @brief 状态栏Y轴起始位置
 *
 * 状态栏左上角在屏幕上的Y坐标
 * 从屏幕顶部（Y=0）开始
 */
#define UI_STATUS_BAR_Y          0

/** @} */

/**
 * @name 返回按钮配置
 *
 * 定义非主页屏幕上返回按钮的位置和尺寸
 * @{
 */

/**
 * @brief 返回按钮X坐标
 *
 * 返回按钮左上角在屏幕上的X位置
 */
#define UI_BACK_BTN_X            5

/**
 * @brief 返回按钮Y坐标
 *
 * 返回按钮左上角在屏幕上的Y位置
 * 位于状态栏下方，留出一定间距
 */
#define UI_BACK_BTN_Y            30

/**
 * @brief 返回按钮宽度
 */
#define UI_BACK_BTN_W            65

/**
 * @brief 返回按钮高度
 */
#define UI_BACK_BTN_H            30

/** @} */

/**
 * @name 底部工具栏配置
 *
 * 定义底部固定工具栏的位置和按钮尺寸
 * @{
 */

/**
 * @brief 底部工具栏高度
 *
 * 底部工具栏的整体高度
 */
#define UI_BOTTOM_BAR_HEIGHT      35

/**
 * @brief 底部工具栏Y偏移
 *
 * 底部工具栏距离屏幕底部的距离
 * 即工具栏下边缘距屏幕底边的像素数
 */
#define UI_BOTTOM_BAR_Y_OFFSET   45

/**
 * @brief 底部按钮宽度
 *
 * 底部三个功能按钮的宽度
 */
#define UI_BTN_WIDTH             80

/**
 * @brief 底部按钮高度
 */
#define UI_BTN_HEIGHT            35

/**
 * @brief 底部按钮间距
 *
 * 三个按钮之间的水平间距
 */
#define UI_BTN_SPACING           15

/** @} */

/**
 * @name 主页按钮区域配置
 *
 * 定义主页上的功能入口按钮的布局参数
 * @{
 */

/**
 * @brief 主页按钮区域Y坐标
 *
 * 主页上4个功能按钮区域的垂直起始位置
 * 从屏幕上方向下算的像素位置
 */
#define UI_HOME_BTN_AREA_Y       100

/**
 * @brief 主页按钮宽度
 */
#define UI_HOME_BTN_WIDTH        90

/**
 * @brief 主页按钮高度
 */
#define UI_HOME_BTN_HEIGHT       70

/**
 * @brief 主页按钮间距
 *
 * 4个按钮之间的水平间距
 */
#define UI_HOME_BTN_SPACING      20

/** @} */

/**
 * @name 温湿度显示区域配置
 *
 * @{
 */

/**
 * @brief 温湿度显示Y坐标
 *
 * 温湿度数值显示区域的垂直位置
 */
#define UI_TEMP_HUMIDITY_Y       50

/** @} */

/**
 * @name 系统配置
 *
 * @{
 */

/**
 * @brief 屏幕栈大小
 *
 * 支持的屏幕导航历史深度
 * 即最多可以连续进入多少层子屏幕
 */
#define UI_SCREEN_STACK_SIZE     4

/**
 * @brief 动画帧率
 *
 * UI系统运行的目标帧率（FPS）
 * 用于动画计算和刷新控制
 */
#define UI_ANIMATION_FPS        60

/** @} */

/**
 * @name 主页布局偏移配置
 *
 * 定义主页特定元素的偏移量
 * @{
 */

/**
 * @brief 主页按钮X偏移
 *
 * 主页按钮文字相对按钮左边缘的水平偏移
 */
#define HOME_BTN_OFFSET_X        50

/**
 * @brief 主页标题Y偏移
 *
 * 主页标题文字相对顶部的垂直偏移
 */
#define HOME_TITLE_OFFSET_Y      80

/**
 * @brief 主页按钮文字X偏移
 *
 * 主页按钮内文字相对按钮左边缘的偏移
 */
#define HOME_BTN_TEXT_OFFSET_X   15

/**
 * @brief 主页按钮文字Y偏移
 *
 * 主页按钮内文字相对按钮顶部的偏移
 */
#define HOME_BTN_TEXT_OFFSET_Y   25

/** @} */

#endif
