/**
 * @file ui_manager.h
 * @brief UI管理器头文件
 *
 * 负责UI系统的初始化、事件处理、屏幕绘制和导航管理
 */

#ifndef __UI_MANAGER_H__
#define __UI_MANAGER_H__

#include "ui_types.h"
#include <stdbool.h>

/**
 * @brief 初始化UI管理器
 *
 * 在系统启动时调用一次
 * 完成以下初始化工作：
 * - 获取屏幕LCD参数（尺寸等）
 * - 初始化UI上下文
 * - 注册所有屏幕
 *
 * @return 0表示成功，非0表示失败
 */
int ui_manager_init(void);

/**
 * @brief 反初始化UI管理器
 *
 * 系统关闭时调用
 * 执行清理工作
 */
void ui_manager_deinit(void);

/**
 * @brief 处理触摸事件
 *
 * 由触摸屏驱动调用的主入口
 * 处理按下和释放事件
 *
 * 触摸处理流程：
 * 1. 按下时记录触摸坐标
 * 2. 释放时进行以下判断：
 *    - 如果在返回按钮范围内，执行返回
 *    - 如果在底部按钮范围内，执行对应操作
 *    - 否则分发给当前屏幕处理
 *
 * @param x 触摸点X坐标
 * @param y 触摸点Y坐标
 * @param pressed true表示按下，false表示释放
 */
void ui_manager_handle_touch(int x, int y, bool pressed);

/**
 * @brief 检查是否需要重绘
 *
 * 由主循环调用判断是否可以跳过本次绘制
 *
 * @return true表示需要重绘，false表示可以跳过
 */
bool ui_manager_needs_redraw(void);

/**
 * @brief 执行屏幕重绘
 *
 * 由主循环在需要重绘时调用
 * 会调用当前屏幕的draw函数
 * 并执行LCD同步
 */
void ui_manager_redraw(void);

/**
 * @brief 设置重绘标记
 *
 * 手动设置全局重绘标志
 *
 * @param value true需要重绘，false不需要
 */
void ui_manager_set_redraw(bool value);

/**
 * @brief 导航到指定屏幕
 *
 * 执行屏幕切换
 * 会调用当前屏幕的on_exit
 * 然后切换到新屏幕并调用on_enter
 *
 * 支持屏幕栈，自动记录导航历史
 *
 * @param screen 目标屏幕ID
 */
void ui_manager_navigate_to(UIScreen screen);

/**
 * @brief 返回上一屏幕
 *
 * 从屏幕栈弹出上一屏幕
 * 如果栈为空则返回主页
 */
void ui_manager_go_back(void);

/**
 * @brief 获取当前屏幕ID
 *
 * @return 当前正在显示的屏幕
 */
UIScreen ui_manager_get_current_screen(void);

/**
 * @brief 获取UI上下文指针
 *
 * 返回全局UI上下文
 * 可用于获取屏幕尺寸等信息
 *
 * @return UI上下文指针
 */
UIContext* ui_manager_get_context(void);

/**
 * @brief 注册屏幕
 *
 * 由各screen模块在初始化时调用
 * 将屏幕操作函数表注册到管理器
 *
 * @param ops 屏幕操作函数表指针
 */
void ui_manager_register_screen(const UIScreenOps* ops);

#endif
