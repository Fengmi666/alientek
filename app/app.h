/**
 * @file app.h
 * @brief 应用程序核心头文件
 *
 * 定义应用程序上下文结构和生命周期管理函数
 *
 * 设计概述：
 * - AppContext：存储应用程序的全局状态
 * - app_init：初始化系统组件（LCD、触摸屏、UI管理器）
 * - app_run：运行主事件循环
 * - app_cleanup：清理系统资源
 *
 * 使用流程：
 * 1. 调用app_init初始化系统
 * 2. 调用app_run启动主循环
 * 3. 当app_run返回时调用app_cleanup清理
 */

#ifndef __APP_H__
#define __APP_H__

/* 引入标准布尔类型和整数类型
 * bool表示布尔值（true/false）
 * uint32_t表示无符号32位整数 */
#include <stdbool.h>
#include <stdint.h>

/* 引入UI管理器头文件
 * 需要使用UIContext结构体
 * UIContext定义在ui/core/ui_manager.h中 */
#include "ui/core/ui_manager.h"

/**
 * @brief 应用程序上下文结构体
 *
 * 存储整个应用程序的运行时状态
 * 包括初始化状态、屏幕尺寸和UI上下文
 *
 * 组成部分：
 * - initialized: 标记系统是否已成功初始化
 * - screen_width/height: 屏幕的物理分辨率
 * - ui: UI系统的全局上下文
 *
 * 使用说明：
 * - 在main函数中声明为栈变量
 * - 传递给app_init、app_run、app_cleanup函数
 * - 不要直接修改其内部字段
 */
typedef struct {
    /** 初始化标志，true表示已成功初始化
     *  - app_init成功后会设置为true
     *  - 用于在app_run前检查初始化状态
     *  - 避免在未初始化时运行导致崩溃 */
    bool initialized;

    /** 屏幕宽度（像素）
     *  - 从配置或LCD驱动获取
     *  - 通常为480（根据DEFAULT_SCREEN_WIDTH） */
    int screen_width;

    /** 屏幕高度（像素）
     *  - 从配置或LCD驱动获取
     *  - 通常为272（根据DEFAULT_SCREEN_HEIGHT） */
    int screen_height;

    /** UI系统上下文
     *  - 包含UI管理器需要的所有信息
     *  - 包括屏幕尺寸、当前屏幕、重绘状态等
     *  - 具体定义在ui_types.h中 */
    UIContext ui;
} AppContext;

/**
 * @brief 初始化应用程序
 *
 * 完成系统各组件的初始化：
 * 1. 初始化应用上下文
 * 2. 注册信号处理器（SIGINT/SIGTERM）
 * 3. 初始化LCD设备
 * 4. 初始化FreeType字体引擎
 * 5. 初始化触摸屏设备
 * 6. 初始化UI管理器
 *
 * @param ctx 应用上下文指针
 *        - 必须非NULL
 *        - 指向有效的AppContext结构体
 * @param font_path 字库文件路径
 *        - NULL：使用config_get_font_path()返回的默认路径
 *        - 非NULL：使用指定的字库文件
 * @return 成功返回0，失败返回-1
 *
 * 初始化失败情况：
 * - ctx为NULL
 * - LCD初始化失败
 * - UI管理器初始化失败
 *
 * 注意：
 * - 触摸屏初始化失败不会导致返回-1
 * - 只打印警告信息继续运行
 */
int app_init(AppContext *ctx, const char *font_path);

/**
 * @brief 运行应用程序主循环
 *
 * 启动主事件循环，持续处理用户输入和屏幕刷新
 *
 * 工作流程：
 * 1. 检查应用上下文有效性
 * 2. 进入主循环，持续运行直到收到退出信号
 * 3. 在每轮循环中：
 *    a. 读取触摸事件（使用poll机制，约16ms超时）
 *    b. 根据事件类型调用UI管理器处理
 *    c. 检查是否需要重绘屏幕
 *    d. 执行屏幕同步
 * 4. 循环退出时打印关闭信息
 *
 * @param ctx 应用上下文指针
 *        - 必须非NULL
 *        - ctx->initialized必须为true
 * @return 成功返回0，失败返回-1
 *
 * 主循环周期：
 * - 约16ms周期（接近60fps）
 * - 使用usleep(16000)控制周期
 * - poll超时设置为100ms用于检测触摸事件
 *
 * 退出条件：
 * - 收到SIGINT信号（Ctrl+C）
 * - 收到SIGTERM信号（kill命令）
 * - g_running标志被设置为0
 */
int app_run(AppContext *ctx);

/**
 * @brief 清理应用程序资源
 *
 * 释放在app_init中分配的所有资源
 *
 * 清理顺序（与初始化相反）：
 * 1. 停止主循环（设置g_running=0）
 * 2. 清理触摸屏设备
 * 3. 清理LCD设备
 * 4. 打印清理完成信息
 *
 * @param ctx 应用上下文指针
 *        - 必须非NULL
 * @return 成功返回0，失败返回-1
 *
 * 注意：
 * - 应该与app_init配对使用
 * - 清理后ctx中的数据不再有效
 * - 不再需要ctx时可以安全释放
 */
int app_cleanup(AppContext *ctx);

#endif
