/**
 * @file main.c
 * @brief 车载终端应用程序入口点
 *
 * 本文件是整个应用程序的入口，负责：
 * - 解析命令行参数（可选的字库路径）
 * - 初始化应用上下文
 * - 启动应用主循环
 * - 清理资源并退出
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "app.h"
#include "../config/config.h"

/**
 * @brief 应用程序主入口函数
 * @param argc 命令行参数个数
 * @param argv 命令行参数数组
 * @return 成功返回0，失败返回-1
 *
 * 使用说明：
 * - ./car_terminal           : 使用默认配置运行
 * - ./car_terminal /path/to/font.ttf : 指定字库路径运行
 */
int main(int argc, char *argv[])
{
    AppContext app;
    const char *font_path = NULL;

    if (argc >= 2) {
        font_path = argv[1];
    }

    if (app_init(&app, font_path) < 0) {
        printf("Failed to initialize application\n");
        return -1;
    }

    app_run(&app);

    app_cleanup(&app);

    return 0;
}