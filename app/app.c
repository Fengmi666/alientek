/**
 * @file app.c
 * @brief 应用程序核心实现
 *
 * 实现应用程序的生命周期管理：初始化、运行、清理
 *
 * 系统架构：
 * - app.c是应用程序的主控模块
 * - 负责协调各BSP组件（LCD、触摸屏）
 * - 与UI管理器配合实现用户界面
 * - 处理Unix信号实现优雅退出
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>
#include "app.h"
#include "../config/config.h"
#include "../bsp/lcd/lcd.h"
#include "../bsp/touch/touch.h"
#include "ui/core/ui_manager.h"

/**
 * @brief 运行标志
 *
 * 控制主循环的退出
 * 使用volatile修饰确保在信号处理中修改时立即可见
 *
 * 工作原理：
 * - g_running = 1时，主循环继续运行
 * - g_running = 0时，主循环退出
 * - 初始值为1（程序运行）
 * - 信号处理器会将其设置为0（请求退出）
 */
static volatile int g_running = 1;

/**
 * @brief 信号处理函数
 *
 * 处理SIGINT和SIGTERM信号，实现优雅退出
 *
 * 信号说明：
 * - SIGINT (Ctrl+C)：用户请求中断程序
 * - SIGTERM (kill命令默认发送)：请求终止程序
 *
 * 处理逻辑：
 * - 检查信号编号是否是SIGINT或SIGTERM
 * - 如果是，将g_running设置为0
 * - 主循环检测到g_running=0时会退出
 *
 * @param signo 信号编号
 *        - SIGINT或SIGTERM
 */
static void signal_handler(int signo)
{
    /* Step 1: 判断信号类型
     * 检查接收到的信号是否是请求退出的信号
     * SIGINT和SIGTERM都表示要求程序退出
     *
     * 注意：这里只检查这两个信号
     * 其他信号（如SIGSEGV、SIGFPE）不会被处理
     * 会导致程序异常终止 */
    if (signo == SIGINT || signo == SIGTERM) {
        /* Step 2: 设置退出标志
         * 将g_running设置为0
         * 下次主循环检查g_running时会发现需要退出
         * 并开始执行退出流程 */
        g_running = 0;
    }
}

/**
 * @brief 初始化应用程序
 *
 * 完成系统各组件的初始化工作
 * 按照依赖关系顺序初始化各个模块
 *
 * 初始化流程：
 * 1. 参数有效性检查
 * 2. 清零应用上下文
 * 3. 注册信号处理器
 * 4. 初始化LCD设备
 * 5. 初始化FreeType字体
 * 6. 获取屏幕尺寸
 * 7. 初始化触摸屏
 * 8. 初始化UI管理器
 * 9. 设置初始化标志
 *
 * @param ctx 应用上下文指针
 * @param font_path 字库路径，NULL使用默认
 * @return 成功返回0，失败返回-1
 */
int app_init(AppContext *ctx, const char *font_path)
{
    /* Step 1: 检查ctx参数有效性
     * ctx必须非NULL，否则无法操作
     * 这是防御性编程，避免空指针解引用 */
    if (ctx == NULL) {
        return -1; /* 失败返回-1 */
    }

    /* Step 2: 清零应用上下文
     * 使用memset将ctx指向的内存全部设为0
     * 确保所有字段有明确的初始值
     * 避免使用未初始化的内存 */
    memset(ctx, 0, sizeof(AppContext));

    /* Step 3: 注册Unix信号处理器
     * signal函数用于注册信号处理函数
     * 当进程收到对应信号时，会调用处理函数
     *
     * 注册SIGINT处理：
     * - SIGINT通常由Ctrl+C产生
     * - 用于用户主动中断程序
     * - 处理函数：signal_handler */
    signal(SIGINT, signal_handler);

    /* Step 4: 注册SIGTERM处理
     * SIGTERM是kill命令默认发送的信号
     * 用于请求程序优雅退出
     * 处理函数同样是signal_handler */
    signal(SIGTERM, signal_handler);

    /* Step 5: 初始化LCD设备
     * lcd_init完成：
     * - 打开帧缓冲设备/dev/fb0
     * - 获取屏幕参数（宽度、高度、色深）
     * - 分配后缓冲区（用于双缓冲）
     * - 映射屏幕内存
     *
     * 返回值检查：
     * - 成功返回0
     * - 失败返回-1（可能是设备不存在） */
    if (lcd_init() < 0) {
        /* LCD初始化失败，打印错误信息
         * 这是严重错误，因为没有LCD就无法显示UI
         * 返回-1表示初始化失败 */
        printf("Failed to initialize LCD\n");
        return -1;
    }

    /* Step 6: 确定字库路径
     * 判断font_path参数是否提供
     * - 如果非NULL，使用用户指定的路径
     * - 如果为NULL，使用config_get_font_path()获取默认路径
     *
     * 三元运算符：condition ? value_if_true : value_if_false
     * 如果font_path为真（非NULL），使用font_path
     * 否则使用config_get_font_path()的返回值 */
    const char *path = font_path ? font_path : config_get_font_path();

    /* Step 7: 初始化FreeType字体引擎
     * lcd_freetype_init完成：
     * - 初始化FreeType库
     * - 加载指定字体文件
     * - 设置默认字体大小
     *
     * 参数：
     * - path: 字体文件路径
     * - config_get_font_size(): 从配置获取字体大小
     *
     * 注意：字体初始化失败不会导致app_init返回-1
     * 因为中文显示是可选功能 */
    if (lcd_freetype_init(path, config_get_font_size()) < 0) {
        /* 打印警告信息
         * 使用Warning而不是Failed
         * 表示这不是致命错误
         * 程序仍可继续运行（只是不能显示中文） */
        printf("Warning: Failed to initialize FreeType, Chinese text will not display\n");
    }

    /* Step 8: 获取屏幕尺寸
     * 从配置系统获取屏幕分辨率
     * config_get_screen_size是配置模块提供的接口
     * 输出参数：width和height
     *
     * 注意：这里获取的尺寸可能与LCD实际尺寸不同
     * 取决于配置文件如何设置 */
    int width, height;
    config_get_screen_size(&width, &height);

    /* Step 9: 初始化触摸屏设备
     * touch_init完成：
     * - 打开触摸屏设备文件
     * - 配置为可读可写模式
     *
     * 参数：
     * - config_get_touch_device(): 获取触摸屏设备路径
     *   通常是/dev/input/event2
     *
     * 注意：触摸屏初始化失败只打印警告
     * 程序可以继续运行（只是不能接收触摸输入）
     * 这允许在无触摸屏的环境中调试 */
    if (touch_init(config_get_touch_device()) < 0) {
        printf("Warning: Failed to initialize touch, continuing anyway\n");
    } else {
        /* 触摸屏初始化成功，执行校准
         * touch_calibrate设置触摸屏的坐标转换参数
         * 将原始触摸坐标转换为屏幕像素坐标
         *
         * 参数：屏幕宽度和高度
         * 用于建立触摸坐标到屏幕坐标的映射关系 */
        touch_calibrate(width, height);
    }

    /* Step 10: 初始化UI管理器
     * ui_manager_init完成：
     * - 清零UI上下文
     * - 获取LCD参数设置屏幕尺寸
     * - 初始化当前屏幕为主页
     * - 注册所有屏幕
     *
     * UI管理器是整个UI系统的核心
     * 管理屏幕切换、触摸分发、绘制刷新等 */
    if (ui_manager_init() < 0) {
        /* UI管理器初始化失败
         * 这是严重错误，因为没有UI管理器就无法显示界面
         * 返回-1表示初始化失败 */
        printf("Failed to initialize UI manager\n");
        return -1;
    }

    /* Step 11: 保存屏幕尺寸到应用上下文
     * 将前面获取的屏幕尺寸保存到ctx结构体
     * 供后续使用（如触摸校准、布局计算等） */
    ctx->screen_width = width;
    ctx->screen_height = height;

    /* Step 12: 设置初始化标志
     * 表示应用程序已成功初始化
     * app_run会检查此标志
     * 确保在初始化完成前不会运行主循环 */
    ctx->initialized = true;

    /* Step 13: 打印初始化成功信息
     * 显示屏幕分辨率，便于调试和确认
     * 使用printf而不是puts，确保格式化输出 */
    printf("App initialized: screen=%dx%d\n", width, height);

    /* Step 14: 返回成功
     * 返回0表示初始化流程全部成功
     * 程序可以进入运行阶段 */
    return 0;
}

/**
 * @brief 运行应用程序主循环
 *
 * 启动主事件循环，处理用户输入和屏幕刷新
 * 使用轮询(poll)机制等待触摸事件
 *
 * 主循环工作流程：
 * 1. 检查应用上下文有效性
 * 2. 初始化触摸相关变量
 * 3. 打印运行提示
 * 4. 进入主循环（g_running为1时）
 * 5. 在每轮循环中：
 *    a. 读取触摸事件（poll机制，100ms超时）
 *    b. 处理按下事件
 *    c. 处理释放事件
 *    d. 处理移动事件
 *    e. 检测是否需要重绘
 *    f. 执行屏幕重绘
 *    g. 同步到LCD显示
 * 6. 循环退出后打印关闭信息
 *
 * @param ctx 应用上下文指针
 * @return 成功返回0，失败返回-1
 */
int app_run(AppContext *ctx)
{
    /* Step 1: 检查ctx参数有效性
     * ctx必须非NULL */
    if (ctx == NULL || !ctx->initialized) {
        return -1; /* 无效参数或未初始化 */
    }

    /* Step 2: 声明触摸事件结构体
     * 用于存储从触摸屏读取的事件数据
     * TouchEvent类型定义在touch.h中 */
    TouchEvent touch_event;

    /* Step 3: 声明上一次触摸坐标
     * last_x和last_y记录上一次有效的触摸位置
     * 初始化为-1表示当前没有有效触摸点
     * 用于在释放事件时判断触摸是否在有效范围内
     *
     * 注意：使用int类型而不是uint32_t
     * 因为-1是有效的"无效值"标记 */
    int last_x = -1, last_y = -1;

    /* Step 4: 打印运行提示信息
     * 告知用户程序已成功启动
     * 使用...表示程序正在运行中 */
    printf("App running...\n");

    /* Step 5: 进入主循环
     * while(g_running)是一个常见的循环模式
     * 循环持续直到g_running变为0
     * g_running由信号处理器设置为0
     *
     * 主循环是整个程序的核心
     * 不断检查用户输入并更新屏幕显示 */
    while (g_running) {
        /* Step 5a: 读取触摸事件
         * touch_read_event从触摸屏读取一个事件
         * 参数：指向TouchEvent结构体的指针
         * 返回值：
         *   - 1: 成功读取到一个事件
         *   - 0: 超时，没有事件（正常情况）
         *   - -1: 错误发生
         *
         * 使用poll机制实现非阻塞读取
         * poll等待100ms后超时，继续执行后续逻辑
         * 这样可以定期检查g_running标志
         * 实现优雅退出 */
        int ret = touch_read_event(&touch_event);

        /* Step 5b: 处理触摸事件
         * 只有ret > 0时才表示有有效事件
         * ret <= 0可能是超时或错误，跳过事件处理 */
        if (ret > 0) {
            /* 判断事件类型：
             * - TOUCH_EVENT_PRESS: 触摸按下
             * - TOUCH_EVENT_RELEASE: 触摸释放
             * - TOUCH_EVENT_MOVE: 触摸移动
             * - TOUCH_EVENT_NONE: 无事件（不应该发生） */

            /* 按下事件处理 */
            if (touch_event.type == TOUCH_EVENT_PRESS) {
                /* 记录按下坐标
                 * 将当前触摸坐标保存到last_x/last_y
                 * 供后续释放事件使用
                 *
                 * 注意：这里保存的是经过校准的屏幕坐标
                 * touch_read_event内部已经进行了坐标转换 */
                last_x = touch_event.x;
                last_y = touch_event.y;

                /* 分发按下事件到UI管理器
                 * 参数：
                 * - x, y: 触摸坐标
                 * - true: 表示这是按下事件
                 *
                 * UI管理器会根据触摸位置
                 * 确定是哪个组件被按下 */
                ui_manager_handle_touch(touch_event.x, touch_event.y, true);
            }
            /* 释放事件处理 */
            else if (touch_event.type == TOUCH_EVENT_RELEASE) {
                /* 分发释放事件到UI管理器
                 * 参数：
                 * - last_x, last_y: 使用按下时的坐标
                 *   这是为了保持一致性（按下在哪里，释放就在哪里）
                 * - false: 表示这是释放事件
                 *
                 * UI管理器会判定这是一次有效的点击
                 * 如果释放位置与按下位置相同或接近
                 * 就会触发组件的回调函数 */
                ui_manager_handle_touch(last_x, last_y, false);

                /* 清除上一次的触摸坐标
                 * 设置为-1表示当前没有有效触摸
                 * 防止误触发后续的移动事件 */
                last_x = -1;
                last_y = -1;
            }
            /* 移动事件处理 */
            else if (touch_event.type == TOUCH_EVENT_MOVE && last_x != -1) {
                /* 移动事件需要满足：
                 * - 事件类型是MOVE
                 * - 且之前有有效的按下记录（last_x != -1）
                 *
                 * 这确保只在有有效触摸的情况下处理移动
                 * 避免误触发 */

                /* 更新触摸坐标
                 * 将移动到的新位置保存
                 * 为下一次移动或释放事件做准备 */
                last_x = touch_event.x;
                last_y = touch_event.y;

                /* 分发移动事件到UI管理器
                 * 传入true表示按下状态（移动也算一种"按下"的持续）
                 *
                 * 注意：移动事件在当前UI系统中
                 * 可能不会产生实际效果（UI不响应移动）
                 * 这里只是为了保持事件流的完整性 */
                ui_manager_handle_touch(touch_event.x, touch_event.y, true);
            }
        }

        /* Step 5c: 检查是否需要重绘
         * ui_manager_needs_redraw检查全局重绘标志
         * 返回true表示需要重绘屏幕
         *
         * 重绘条件：
         * - needs_redraw标志为true（程序主动请求）
         * - 或动画帧计数达到60的倍数（自动刷新）
         *
         * 这样设计是为了：
         * - 减少不必要的屏幕刷新
         * - 支持动画效果的正常显示 */
        if (ui_manager_needs_redraw()) {
            /* Step 5d: 执行屏幕重绘
             * 调用UI管理器的重绘函数
             * 会调用当前屏幕的draw函数
             * 绘制所有需要更新的UI元素
             *
             * 注意：这只是绘制到后缓冲区
             * 还没有同步到实际LCD屏幕 */
            ui_manager_redraw();

            /* Step 5e: 同步到LCD屏幕
             * lcd_sync将后缓冲区的内容
             * 复制到帧缓冲设备
             * 这样用户才能看到屏幕变化
             *
             * 这是双缓冲策略的最后一步
             * 确保先画完所有内容，再一次性显示
             * 避免屏幕闪烁 */
            lcd_sync();

            /* Step 5f: 清除重绘标志
             * 设置needs_redraw为false
             * 表示本次刷新已完成
             * 下次刷新需要重新设置标志
             *
             * 使用UI管理器提供的函数设置标志
             * 而不是直接访问内部变量 */
            ui_manager_set_redraw(false);
        }

        /* Step 5g: 控制循环周期
         * usleep(16000)暂停执行16000微秒=16毫秒
         *
         * 16毫秒 ≈ 62.5fps（帧率）
         * 但由于实际处理需要时间
         * 实际帧率约为60fps
         *
         * 作用：
         * - 控制CPU使用率
         * - 与LCD刷新率匹配
         * - 给其他任务执行机会 */
        usleep(16000);
    }

    /* Step 6: 打印关闭信息
     * 当循环退出时（g_running变为0）
     * 打印提示信息表示程序正在关闭
     *
     * 注意：这里没有直接退出
     * 调用者需要调用app_cleanup进行清理
     * 然后main函数才会返回 */
    printf("App shutting down...\n");

    /* Step 7: 返回成功
     * 返回0表示app_run正常结束
     * 这不是错误，而是正常的退出 */
    return 0;
}

/**
 * @brief 清理应用程序资源
 *
 * 释放在初始化时分配的资源
 * 按照与初始化相反的顺序释放
 *
 * 清理流程：
 * 1. 检查ctx参数有效性
 * 2. 设置退出标志
 * 3. 清理触摸屏
 * 4. 清理LCD
 * 5. 打印清理完成信息
 *
 * 设计原则：
 * - 清理顺序与初始化顺序相反
 * - 先清理后初始化的，后清理先初始化的
 * - 确保所有资源都被释放
 *
 * @param ctx 应用上下文指针
 * @return 成功返回0，失败返回-1
 */
int app_cleanup(AppContext *ctx)
{
    /* Step 1: 检查ctx参数有效性
     * ctx必须非NULL */
    if (ctx == NULL) {
        return -1; /* 失败返回-1 */
    }

    /* Step 2: 设置退出标志
     * 虽然主循环可能已经退出
     * 但设置g_running=0是保险措施
     * 确保不会有任何残留的循环尝试运行 */
    g_running = 0;

    /* Step 3: 清理触摸屏设备
     * touch_cleanup完成：
     * - 关闭触摸屏文件描述符
     * - 释放相关资源
     *
     * 必须在LCD之前清理
     * 因为LCD可能还在使用中
     * 避免资源竞争 */
    touch_cleanup();

    /* Step 4: 清理LCD设备
     * lcd_cleanup完成：
     * - 解除内存映射
     * - 释放后缓冲区
     * - 关闭帧缓冲文件描述符
     *
     * 放在最后因为：
     * - LCD是底层设备
     * - 其他组件可能还在使用显示功能
     * - 但由于我们已经请求退出，其他组件应该已经停止使用 */
    lcd_cleanup();

    /* Step 5: 打印清理完成信息
     * 告知用户资源已经释放
     * 程序可以安全退出 */
    printf("App cleanup done\n");

    /* Step 6: 返回成功
     * 返回0表示清理完成 */
    return 0;
}
