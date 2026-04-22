/**
 * @file main.c
 * @brief 车载终端应用程序入口点
 *
 * 本文件是整个应用程序的入口，负责：
 * - 解析命令行参数（可选的字库路径）
 * - 初始化应用上下文
 * - 启动应用主循环
 * - 清理资源并退出
 *
 * 命令行用法：
 * - ./car_terminal           : 使用默认配置运行
 * - ./car_terminal /path/to/font.ttf : 指定字库路径运行
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "app.h"
#include "../config/config.h"

/**
 * @brief 应用程序主入口函数
 *
 * 程序执行的起点
 * C语言标准规定main函数是程序入口
 *
 * @param argc 命令行参数个数
 *        - argc = 1 表示只有程序名，无额外参数
 *        - argc >= 2 表示有额外参数（字库路径）
 * @param argv 命令行参数数组
 *        - argv[0] 是程序名
 *        - argv[1] 是第一个额外参数（如果有）
 *        - argv[argc-1] 是最后一个参数
 * @return 成功返回0，失败返回-1
 *
 * 执行流程：
 * 1. 声明应用上下文和字库路径变量
 * 2. 解析命令行参数
 * 3. 初始化应用
 * 4. 运行应用主循环
 * 5. 清理应用资源
 * 6. 返回执行结果
 */
int main(int argc, char *argv[])
{
    /* Step 1: 声明应用上下文结构体
     * AppContext存储整个应用程序的运行时状态
     * 包括屏幕尺寸、初始化标志等
     * 在栈上分配，不需要手动释放 */
    AppContext app;

    /* Step 2: 声明字库路径指针并初始化为NULL
     * font_path指向字体文件路径
     * 初始化为NULL表示使用默认路径
     * 只有用户通过命令行指定路径时才会改变 */
    const char *font_path = NULL;

    /* Step 3: 解析命令行参数
     * 检查argc是否大于等于2
     * argc >= 2 表示用户提供了额外参数
     * 额外参数的第一个（argv[1]）被认为是字库路径 */
    if (argc >= 2) {
        /* Step 3a: 将argv[1]赋值给font_path
         * argv[1]是用户指定的字库文件路径
         * 例如：./car_terminal /mnt/udisk/fonts/myfont.ttf
         * 则font_path指向"/mnt/udisk/fonts/myfont.ttf" */
        font_path = argv[1];
    }

    /* Step 4: 初始化应用程序
     * 调用app_init函数完成系统初始化
     * 初始化内容包括：
     * - 注册信号处理器
     * - 初始化LCD设备
     * - 初始化触摸屏设备
     * - 初始化UI管理器
     *
     * 传入参数：
     * - &app: 应用上下文结构体地址
     * - font_path: 字库路径（NULL表示使用默认）
     *
     * 返回值检查：
     * - 返回0表示成功
     * - 返回-1表示失败
     * 如果初始化失败，打印错误信息并退出程序 */
    if (app_init(&app, font_path) < 0) {
        /* 打印初始化失败信息到标准错误输出
         * 使用printf格式化输出
         * \n换行符确保信息立即显示 */
        printf("Failed to initialize application\n");
        return -1; /* 返回-1表示程序异常退出 */
    }

    /* Step 5: 运行应用程序主循环
     * app_run函数会阻塞直到程序退出
     * 主循环负责：
     * - 读取触摸事件
     * - 分发触摸事件到UI系统
     * - 检测需要重绘时刷新屏幕
     * - 保持约60fps的刷新频率
     *
     * 主循环会一直运行直到收到退出信号
     * 退出信号来自：
     * - SIGINT (Ctrl+C)
     * - SIGTERM (kill命令) */
    app_run(&app);

    /* Step 6: 清理应用程序资源
     * 当app_run返回时，程序即将退出
     * 需要释放之前分配的资源：
     * - 关闭触摸屏设备
     * - 关闭LCD设备
     * - 释放动态分配的内存
     *
     * app_cleanup函数会执行清理操作
     * 传入&app确保清理的是当前应用实例的资源 */
    app_cleanup(&app);

    /* Step 7: 程序正常退出
     * 返回0表示程序正常结束
     * 这是Unix/C语言的约定：
     * - 0表示成功
     * - 非0表示各种错误 */
    return 0;
}
