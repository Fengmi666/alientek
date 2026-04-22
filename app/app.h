/**
 * @file app.h
 * @brief 应用程序核心头文件
 *
 * 定义应用程序上下文结构和生命周期管理函数
 */

#ifndef __APP_H__
#define __APP_H__

#include <stdbool.h>
#include <stdint.h>
#include "ui/core/ui_manager.h"

/**
 * @brief 应用程序上下文结构体
 *
 * 存储整个应用程序的运行时状态，包括：
 * - 初始化状态
 * - 屏幕尺寸信息
 * - UI上下文
 */
typedef struct {
    bool initialized;      /**< 初始化标志，true表示已成功初始化 */
    int screen_width;      /**< 屏幕宽度（像素） */
    int screen_height;     /**< 屏幕高度（像素） */
    UIContext ui;          /**< UI系统上下文 */
} AppContext;

/**
 * @brief 初始化应用程序
 * @param ctx 应用上下文指针
 * @param font_path 字库文件路径，NULL使用默认路径
 * @return 成功返回0，失败返回-1
 *
 * 初始化流程：
 * 1. 注册信号处理器（SIGINT/SIGTERM）
 * 2. 初始化LCD设备
 * 3. 初始化触摸屏设备
 * 4. 初始化UI管理器
 */
int app_init(AppContext *ctx, const char *font_path);

/**
 * @brief 运行应用程序主循环
 * @param ctx 应用上下文指针
 * @return 成功返回0，失败返回-1
 *
 * 主循环工作：
 * 1. 读取触摸事件
 * 2. 分发触摸事件到UI系统
 * 3. 检测需要重绘时刷新屏幕
 * 4. 约16ms周期（约60fps）
 */
int app_run(AppContext *ctx);

/**
 * @brief 清理应用程序资源
 * @param ctx 应用上下文指针
 * @return 成功返回0，失败返回-1
 *
 * 清理内容：
 * 1. 停止主循环
 * 2. 关闭触摸屏设备
 * 3. 关闭LCD设备
 */
int app_cleanup(AppContext *ctx);

#endif