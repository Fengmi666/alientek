/**
 * @file ui_manager.c
 * @brief UI管理器核心实现
 *
 * 负责UI系统的初始化、事件处理、屏幕绘制和导航管理
 * 采用页面自动注册机制，遵循开闭原则
 *
 * 核心概念：
 * - UIContext: 全局UI状态存储
 * - UIScreenOps: 每个屏幕的操作函数表
 * - 屏幕栈: 支持多级导航和返回
 *
 * 触摸处理流程：
 * 1. 按下时记录坐标到g_touch_state
 * 2. 释放时判断坐标位置
 * 3. 返回按钮命中则执行ui_manager_go_back()
 * 4. 底部按钮命中则执行对应功能
 * 5. 其他情况分发给当前屏幕
 */

#include <stdio.h>
#include <string.h>
#include "../../bsp/lcd/lcd.h"
#include "ui_manager.h"
#include "ui_types.h"
#include "ui_config.h"
#include "../widgets/widget.h"
#include "../widgets/button.h"

/**
 * @brief 最大注册屏幕数量
 *
 * 限制可以注册的屏幕总数
 * 用于防止数组越界
 */
#define MAX_REGISTERED_SCREENS 16

/**
 * @brief 触摸状态结构体
 *
 * 存储一次触摸操作的状态
 * 用于在释放时判断触摸有效性
 *
 * 设计原因：
 * 触摸屏事件分为按下(pressed)和释放(released)两个阶段
 * 我们需要记录按下时的坐标，以便在释放时判断触摸是否有效
 */
typedef struct {
    int pressed;          /**< 是否处于按下状态，1表示按下，0表示释放 */
    int press_x;         /**< 按下时的X坐标 */
    int press_y;         /**< 按下时的Y坐标 */
    int last_screen;      /**< 上次所在的屏幕（保留字段，未使用） */
} TouchState;

/**
 * @brief 全局UI上下文
 *
 * 整个UI系统的核心数据结构
 * 存储屏幕尺寸、当前屏幕、重绘状态等信息
 *
 * 使用static修饰，保证只有本文件内可以访问
 * 通过ui_manager_get_context()函数向外部提供访问
 */
static UIContext g_ui_ctx = {0};

/**
 * @brief 屏幕宽度全局变量
 *
 * 供外部模块直接访问屏幕尺寸
 * 与g_ui_ctx.screen_width保持同步
 * 初始化为480是嵌入式设备的常见默认分辨率
 */
uint32_t screen_width = 480;

/**
 * @brief 屏幕高度全局变量
 *
 * 供外部模块直接访问屏幕尺寸
 * 与g_ui_ctx.screen_height保持同步
 * 初始化为272是TFT屏幕的常见分辨率
 */
uint32_t screen_height = 272;

/**
 * @brief 触摸状态
 *
 * 记录当前触摸操作的状态
 * static保证只有本文件内可以访问
 */
static TouchState g_touch_state = {0};

/**
 * @brief 屏幕操作函数表数组
 *
 * 通过UIScreen枚举索引
 * 存储已注册的屏幕操作函数表
 * SCREEN_COUNT定义了屏幕总数，数组大小固定
 *
 * 索引对应关系：
 * g_screens[SCREEN_HOME] = screen_home_ops
 * g_screens[SCREEN_NAVIGATION] = screen_nav_ops
 * 以此类推
 */
static const UIScreenOps* g_screens[SCREEN_COUNT] = {0};

/**
 * @brief 已注册屏幕列表
 *
 * 按注册顺序存储所有屏幕
 * 用于调试和遍历
 * 最多存储MAX_REGISTERED_SCREENS个屏幕
 */
static const UIScreenOps* g_registered_screens[MAX_REGISTERED_SCREENS] = {0};

/**
 * @brief 已注册屏幕数量
 *
 * 记录当前已注册屏幕的数量
 * 用于判断是否还能注册新屏幕
 */
static uint32_t g_registered_count = 0;

/**
 * @brief 注册屏幕到UI管理器
 *
 * 将屏幕操作函数表添加到注册列表
 * 并建立ID到函数表的映射
 *
 * 注册流程：
 * 1. 参数有效性检查
 * 2. 将函数表存入g_screens数组（通过ID索引）
 * 3. 将函数表存入g_registered_screens数组（按注册顺序）
 * 4. 增加计数器
 * 5. 打印调试信息
 *
 * @param ops 屏幕操作函数表指针
 */
void ui_manager_register_screen(const UIScreenOps* ops)
{
    /* Step 1: 检查输入参数有效性
     * ops不能为空指针
     * g_registered_count不能超过最大注册数量 */
    if (!ops || g_registered_count >= MAX_REGISTERED_SCREENS) {
        return; /* 无效参数，直接返回 */
    }

    /* Step 2: 检查屏幕ID是否在有效范围内
     * ops->id是UIScreen枚举值
     * 必须小于SCREEN_COUNT才有效
     * 防止数组越界访问 */
    if (ops->id >= SCREEN_COUNT) {
        return; /* ID无效，直接返回 */
    }

    /* Step 3: 将屏幕函数表存入索引数组
     * 通过ops->id作为索引
     * 这样可以通过UIScreen枚举直接找到对应的函数表
     * 例如：g_screens[SCREEN_HOME]可以快速找到主页的函数表 */
    g_screens[ops->id] = ops;

    /* Step 4: 将函数表加入注册列表
     * 按注册顺序存储，用于遍历和调试
     * 同时增加已注册计数器 */
    g_registered_screens[g_registered_count++] = ops;

    /* Step 5: 打印调试信息
     * 显示注册成功的屏幕ID
     * 便于追踪屏幕注册情况 */
    printf("[UI] Registered screen: %d\n", ops->id);
    fflush(stdout); /* 立即刷新输出缓冲区，确保信息及时显示 */
}

/**
 * @brief 注册屏幕的宏
 *
 * 用于自动注册屏幕模块
 * 通过extern声明获取screen_xxx_get_ops函数
 *
 * 工作原理：
 * REGISTER_SCREEN(screen_home_get_ops)
 * 会被展开为：
 * do {
 *     extern const UIScreenOps* screen_home_get_ops(void);
 *     ui_manager_register_screen(screen_home_get_ops());
 * } while(0)
 *
 * 这样可以自动调用各屏幕的get_ops函数并注册
 */
#define REGISTER_SCREEN(_screen_getter) \
    do { \
        extern const UIScreenOps* _screen_getter(void); \
        ui_manager_register_screen(_screen_getter()); \
    } while(0)

/**
 * @brief 初始化UI管理器
 *
 * 完成UI系统的初始化工作：
 * 1. 清零UI上下文
 * 2. 获取LCD参数设置屏幕尺寸
 * 3. 初始化当前屏幕为主页
 * 4. 注册所有屏幕
 *
 * @return 0成功
 */
int ui_manager_init(void)
{
    /* Step 1: 清零UI上下文
     * 使用memset将g_ui_ctx结构体的所有字节清零
     * 确保所有字段都有明确的初始值
     * 避免使用未初始化内存导致的随机行为 */
    memset(&g_ui_ctx, 0, sizeof(g_ui_ctx));

    /* Step 2: 获取LCD屏幕参数
     * 调用bsp层的lcd_get_params()函数
     * 获取屏幕的实际分辨率和其他参数
     * 存储到LCD_Params结构体中 */
    LCD_Params params = lcd_get_params();

    /* Step 3: 设置UI上下文的屏幕尺寸
     * 从LCD参数中获取宽度和高度
     * 同时更新全局变量screen_width和screen_height
     * 保持UI上下文和全局变量的同步 */
    g_ui_ctx.screen_width = params.width;
    g_ui_ctx.screen_height = params.height;
    screen_width = params.width;
    screen_height = params.height;

    /* Step 4: 初始化当前屏幕为主页
     * 系统启动时默认显示主页
     * 设置当前屏幕为SCREEN_HOME枚举值 */
    g_ui_ctx.current_screen = SCREEN_HOME;

    /* Step 5: 设置全局重绘标志为true
     * true表示需要重绘
     * 确保系统启动后会立即绘制主页
     * 避免启动后屏幕空白 */
    g_ui_ctx.needs_redraw = true;

    /* Step 6: 初始化屏幕栈
     * stack_top = -1表示栈为空
     * 栈用于记录屏幕切换历史，支持返回功能
     * -1是哨兵值，表示没有任何历史记录 */
    g_ui_ctx.stack_top = -1;

    /* Step 7: 注册所有屏幕模块
     * 使用REGISTER_SCREEN宏自动注册
     * 每个宏调用会：
     * 1. 声明对应的get_ops函数（extern）
     * 2. 调用该函数获取屏幕函数表
     * 3. 将函数表注册到UI管理器
     *
     * 注册顺序：
     * 主页 -> 设置 -> 导航 -> 音乐 -> 后视 */
    REGISTER_SCREEN(screen_home_get_ops);
    REGISTER_SCREEN(screen_settings_get_ops);
    REGISTER_SCREEN(screen_nav_get_ops);
    REGISTER_SCREEN(screen_music_get_ops);
    REGISTER_SCREEN(screen_rearview_get_ops);

    /* Step 8: 打印初始化完成信息
     * 显示屏幕分辨率等初始化参数
     * 便于调试和确认系统状态 */
    printf("[UI] Manager initialized (screen: %dx%d)\n",
           g_ui_ctx.screen_width, g_ui_ctx.screen_height);
    fflush(stdout); /* 立即刷新输出 */

    /* Step 9: 返回0表示初始化成功
     * 返回值为0是Unix风格的成功标识 */
    return 0;
}

/**
 * @brief 反初始化UI管理器
 *
 * 设置重绘标记，通知系统需要清理
 *
 * 实际功能：
 * 仅仅是设置needs_redraw为true
 * 真正的清理工作可能需要在下次重绘时进行
 */
void ui_manager_deinit(void)
{
    /* 设置全局重绘标志为true
     * 通知系统需要进行清理性的重绘
     * 当UI管理器被关闭时，这可能是清理资源的信号 */
    g_ui_ctx.needs_redraw = true;
}

/**
 * @brief 处理触摸事件
 *
 * 触摸事件的主入口函数
 * 由触摸屏驱动调用
 *
 * 处理流程：
 * 1. 按下时：记录坐标到g_touch_state
 * 2. 释放时：
 *    a. 检查返回按钮（仅非主页）
 *    b. 检查底部工具栏按钮
 *    c. 分发给当前屏幕处理
 *
 * @param x 触摸X坐标
 * @param y 触摸Y坐标
 * @param pressed true按下，false释放
 */
void ui_manager_handle_touch(int x, int y, bool pressed)
{
    /* Step 1: 根据pressed参数判断是按下事件还是释放事件
     * pressed = true 表示用户刚刚按下触摸屏
     * pressed = false 表示用户刚刚释放触摸屏 */
    if (pressed) {
        /* ========== 处理按下事件 ========== */

        /* Step 1a: 记录按下状态
         * 将pressed标志设置为1，表示当前处于按下状态
         * 用于在释放时判断是否是有效的触摸序列 */
        g_touch_state.pressed = 1;

        /* Step 1b: 记录按下时的坐标
         * 存储用户按下时的X坐标
         * 这个坐标会在释放时使用
         * 注意：这里记录的是按下时的坐标，不是释放时的坐标 */
        g_touch_state.press_x = x;

        /* Step 1c: 记录按下时的Y坐标
         * 存储用户按下时的Y坐标
         * 与press_x配合使用 */
        g_touch_state.press_y = y;

    } else {
        /* ========== 处理释放事件 ========== */

        /* Step 2a: 检查触摸有效性
         * 如果之前没有按下记录（pressed = 0），说明这是一个无效的释放事件
         * 可能是因为程序启动时触摸板报告的残留事件
         * 这种情况直接返回，不处理 */
        if (!g_touch_state.pressed) {
            return;
        }

        /* Step 2b: 获取释放坐标
         * 使用按下时记录的坐标作为释放坐标
         * 这是为了确保我们处理的是同一次触摸操作
         * （用户在同一位置按下和释放） */
        int release_x = g_touch_state.press_x;
        int release_y = g_touch_state.press_y;

        /* Step 2c: 清除按下状态
         * 将pressed标志重置为0
         * 表示这次触摸操作已经完成
         * 为下次触摸操作做准备 */
        g_touch_state.pressed = 0;

        /* Step 3: 检查返回按钮（仅在非主页屏幕上）
         * 主页屏幕上不显示返回按钮，所以不需要检查
         * 其他屏幕的左上角有返回按钮，点击可以返回上一屏幕 */
        if (g_ui_ctx.current_screen != SCREEN_HOME) {
            /* 定义返回按钮的边界
             * 从ui_config.h中的配置获取按钮位置和尺寸
             * 这样可以统一管理按钮位置配置 */
            uint32_t back_btn_x = UI_BACK_BTN_X; /* 返回按钮左上角X */
            uint32_t back_btn_y = UI_BACK_BTN_Y; /* 返回按钮左上角Y */
            uint32_t back_btn_w = UI_BACK_BTN_W; /* 返回按钮宽度 */
            uint32_t back_btn_h = UI_BACK_BTN_H; /* 返回按钮高度 */

            /* 矩形碰撞检测：检查释放点是否在返回按钮范围内
             * X坐标条件：back_btn_x <= release_x <= back_btn_x + back_btn_w
             * Y坐标条件：back_btn_y <= release_y <= back_btn_y + back_btn_h
             * 两者都满足说明用户点击了返回按钮 */
            if (release_x >= back_btn_x && release_x <= back_btn_x + back_btn_w &&
                release_y >= back_btn_y && release_y <= back_btn_y + back_btn_h) {
                /* 用户点击了返回按钮，执行返回操作
                 * ui_manager_go_back会返回到上一个屏幕
                 * 如果栈为空，则返回主页 */
                ui_manager_go_back();
                return; /* 返回，不再继续检查其他按钮 */
            }
        }

        /* Step 4: 检查底部工具栏按钮
         * 底部工具栏有三个按钮：CONFIG、REFRESH、ABOUT
         * 按钮区域位于屏幕底部固定位置 */

        /* Step 4a: 计算底部按钮区域的位置
         * 按钮Y坐标 = 屏幕高度 - 底部偏移量
         * 这样按钮始终在屏幕底部固定位置 */
        uint32_t btn_y = g_ui_ctx.screen_height - UI_BOTTOM_BAR_Y_OFFSET;

        /* Step 4b: 计算三个按钮的总宽度和起始X坐标
         * 用于确定每个按钮的水平范围
         * 总宽度 = 按钮宽度*3 + 间距*2
         * 起始X = (屏幕宽度 - 总宽度) / 2 居中 */
        uint32_t total_width = UI_BTN_WIDTH * 3 + UI_BTN_SPACING * 2;
        uint32_t start_x = (g_ui_ctx.screen_width - total_width) / 2;

        /* Step 4c: 检查是否点击了CONFIG按钮（左按钮）
         * CONFIG按钮用于返回主页
         * 它的X范围：[start_x, start_x + UI_BTN_WIDTH)
         * Y范围：[btn_y, btn_y + UI_BTN_HEIGHT) */
        if (release_x >= start_x && release_x <= start_x + UI_BTN_WIDTH &&
            release_y >= btn_y && release_y <= btn_y + UI_BTN_HEIGHT) {
            /* 清空屏幕栈，返回主页
             * while循环弹出所有栈中的屏幕
             * 直到栈为空
             * 然后设置重绘标志 */
            while (g_ui_ctx.stack_top >= 0) {
                ui_manager_go_back();
            }
            g_ui_ctx.needs_redraw = true;
            return;
        }
        /* Step 4d: 检查是否点击了REFRESH按钮（中按钮）
         * REFRESH按钮用于刷新屏幕
         * 它的X范围：[start_x + BTN_WIDTH + SPACING, start_x + BTN_WIDTH*2 + SPACING) */
        else if (release_x >= start_x + UI_BTN_WIDTH + UI_BTN_SPACING &&
                 release_x <= start_x + UI_BTN_WIDTH * 2 + UI_BTN_SPACING &&
                 release_y >= btn_y && release_y <= btn_y + UI_BTN_HEIGHT) {
            /* 打印调试信息 */
            printf("[Touch] REFRESH\n");
            /* 设置重绘标志，触发全屏重绘
             * 下次主循环会调用ui_manager_redraw重新绘制当前屏幕 */
            g_ui_ctx.needs_redraw = true;
            return;
        }
        /* Step 4e: 检查是否点击了ABOUT按钮（右按钮）
         * ABOUT按钮用于显示关于信息
         * 它的X范围：[start_x + (BTN_WIDTH + SPACING)*2, start_x + BTN_WIDTH*3 + SPACING*2) */
        else if (release_x >= start_x + (UI_BTN_WIDTH + UI_BTN_SPACING) * 2 &&
                 release_x <= start_x + UI_BTN_WIDTH * 3 + UI_BTN_SPACING * 2 &&
                 release_y >= btn_y && release_y <= btn_y + UI_BTN_HEIGHT) {
            /* 打印调试信息
             * 注意：这里没有触发重绘，因为ABOUT按钮可能只是显示信息 */
            printf("[Touch] ABOUT\n");
            return;
        }

        /* Step 5: 将触摸事件分发给当前屏幕
         * 如果触摸点不在任何系统按钮范围内
         * 则将事件传递给当前屏幕处理
         * 屏幕可以根据触摸位置执行自定义操作（如点击地图、滑动列表等） */

        /* Step 5a: 获取当前屏幕的操作函数表
         * 通过current_screen索引从g_screens数组中获取
         * 返回的是指向UIScreenOps结构体的指针 */
        const UIScreenOps* ops = g_screens[g_ui_ctx.current_screen];

        /* Step 5b: 检查函数表和handle_touch是否有效
         * ops不能为空指针
         * ops->handle_touch函数指针不能为空
         * 只有两者都有效时才进行分发 */
        if (ops && ops->handle_touch) {
            /* Step 5c: 调用屏幕的handle_touch处理触摸
             * 传入UI上下文、释放坐标和pressed参数（false，表示释放）
             * 屏幕内部会根据坐标判断用户点击了什么，并执行相应操作 */
            ops->handle_touch(&g_ui_ctx, release_x, release_y, pressed);
        }
    }
}

/**
 * @brief 检查是否需要重绘
 *
 * 主循环判断是否可以跳过重绘
 *
 * 判断条件：
 * - 全局needs_redraw为true（程序主动要求重绘）
 * - 动画帧计数能被60整除（每秒一次的自动刷新）
 *
 * @return true需要重绘
 */
bool ui_manager_needs_redraw(void)
{
    /* 返回重绘判断条件
     * 条件1：g_ui_ctx.needs_redraw为true
     *   - 程序中某些操作主动要求重绘
     *   - 例如：切换屏幕、数据更新等
     *
     * 条件2：g_ui_ctx.animation_frame % UI_ANIMATION_FPS == 0
     *   - animation_frame是动画帧计数器，每帧递增
     *   - UI_ANIMATION_FPS定义为60
     *   - 意味着每秒会强制重绘一次
     *   - 用于：时间更新、动态数据显示等
     *
     * 使用||（逻辑或）连接，表示任一条件满足就需要重绘 */
    return g_ui_ctx.needs_redraw || (g_ui_ctx.animation_frame % UI_ANIMATION_FPS == 0);
}

/**
 * @brief 执行屏幕重绘
 *
 * 调用当前屏幕的绘制函数
 * 执行LCD同步并更新动画帧计数
 */
void ui_manager_redraw(void)
{
    /* Step 1: 获取当前屏幕的操作函数表
     * 通过current_screen索引获取对应的屏幕函数表
     * g_screens是一个数组，通过UIScreen枚举值索引 */
    const UIScreenOps* ops = g_screens[g_ui_ctx.current_screen];

    /* Step 2: 检查函数表和draw函数是否有效
     * ops不能为空
     * ops->draw函数指针不能为空
     * 如果无效，不执行任何绘制 */
    if (ops && ops->draw) {
        /* Step 3: 调用当前屏幕的绘制函数
         * 传入UI上下文指针
         * 屏幕的draw函数会绘制该屏幕的所有UI元素
         * 例如：主页会绘制状态栏、按钮、标签等 */
        ops->draw(&g_ui_ctx);
    }

    /* Step 4: 执行LCD同步
     * lcd_sync()将显存中的数据同步到实际LCD屏幕
     * 这是双缓冲策略的最后一步
     * 确保所有绘制操作完成后才显示 */
    lcd_sync();

    /* Step 5: 增加动画帧计数
     * 每调用一次重绘，帧计数就加1
     * 用于动画计算和定时刷新
     * 与UI_ANIMATION_FPS配合实现每秒刷新 */
    g_ui_ctx.animation_frame++;

    /* Step 6: 清除全局重绘标志
     * 设置needs_redraw为false
     * 表示本次重绘已完成
     * 下次重绘需要等到下次满足重绘条件 */
    g_ui_ctx.needs_redraw = false;
}

/**
 * @brief 设置重绘标记
 *
 * @param value true需要重绘
 */
void ui_manager_set_redraw(bool value)
{
    /* 直接将参数值赋值给全局重绘标志
     * value = true：通知系统需要进行重绘
     * value = false：表示当前屏幕已同步，不需要重绘 */
    g_ui_ctx.needs_redraw = value;
}

/**
 * @brief 导航到指定屏幕
 *
 * 执行屏幕切换
 *
 * 流程：
 * 1. 边界检查
 * 2. 调用当前屏幕的on_exit
 * 3. 将当前屏幕压入栈
 * 4. 切换到新屏幕
 * 5. 调用新屏幕的on_enter
 *
 * @param screen 目标屏幕ID
 */
void ui_manager_navigate_to(UIScreen screen)
{
    /* Step 1: 边界检查 - 验证目标屏幕ID有效性
     * 检查screen是否在有效范围内
     * screen >= SCREEN_COUNT：大于等于最大数量，无效
     * screen < 0：负数无效（虽然UIScreen是枚举，通常>=0）
     * 如果无效，直接返回不做任何操作 */
    if (screen >= SCREEN_COUNT || screen < 0) {
        return;
    }

    /* Step 2: 检查是否重复切换到同一屏幕
     * 如果目标屏幕就是当前屏幕，不需要切换
     * 直接返回，避免执行不必要的切换流程 */
    if (screen == g_ui_ctx.current_screen) {
        return;
    }

    /* Step 3: 调用当前屏幕的on_exit回调
     * 在切换屏幕之前，给当前屏幕一个清理的机会
     * 例如：保存状态、停止动画、释放临时资源等
     *
     * 检查函数表和on_exit是否有效
     * 如果有效才调用 */
    const UIScreenOps* current_ops = g_screens[g_ui_ctx.current_screen];
    if (current_ops && current_ops->on_exit) {
        current_ops->on_exit(&g_ui_ctx);
    }

    /* Step 4: 将当前屏幕压入栈
     * 用于支持返回功能
     * 每次切换屏幕时，把旧屏幕记录到栈中
     * 这样用户之后可以返回到之前的屏幕
     *
     * 检查栈是否已满
     * stack_top最大值为UI_SCREEN_STACK_SIZE - 1
     * 如果栈已满，不再压入（简单的处理策略） */
    if (g_ui_ctx.stack_top < UI_SCREEN_STACK_SIZE - 1) {
        /* 栈顶指针先加1
         * 从-1开始，加1后变为0（第一个元素） */
        g_ui_ctx.stack_top++;

        /* 将当前屏幕ID存入栈顶
         * screen_stack是int数组，存储屏幕枚举值
         * 将来返回时可以从这里恢复之前的屏幕 */
        g_ui_ctx.screen_stack[g_ui_ctx.stack_top] = g_ui_ctx.current_screen;
    }

    /* Step 5: 切换到新屏幕
     * 更新current_screen为新的目标屏幕
     * 这是实际切换屏幕的关键步骤 */
    g_ui_ctx.current_screen = screen;

    /* Step 6: 设置重绘标志
     * 设置needs_redraw为true
     * 通知系统需要重绘新屏幕的内容
     * 切换屏幕后必须重绘，否则屏幕内容不正确 */
    g_ui_ctx.needs_redraw = true;

    /* Step 7: 调用新屏幕的on_enter回调
     * 在屏幕显示之前，给新屏幕一个初始化的机会
     * 例如：加载数据、设置初始状态、启动动画等
     *
     * 检查函数表和on_enter是否有效
     * 如果有效才调用 */
    const UIScreenOps* new_ops = g_screens[screen];
    if (new_ops && new_ops->on_enter) {
        new_ops->on_enter(&g_ui_ctx);
    }
}

/**
 * @brief 返回上一屏幕
 *
 * 从屏幕栈弹出并返回
 *
 * 流程：
 * 1. 如果栈为空且不在主页，切到主页
 * 2. 否则调用当前屏幕的on_exit
 * 3. 弹出栈顶屏幕
 * 4. 调用新屏幕的on_enter
 */
void ui_manager_go_back(void)
{
    /* Step 1: 检查栈是否为空
     * stack_top = -1表示栈为空
     * 如果栈为空，说明没有可以返回的历史屏幕 */
    if (g_ui_ctx.stack_top < 0) {
        /* 栈为空的情况 */

        /* Step 1a: 如果当前屏幕不是主页，切换到主页
         * 这是最后的退路，确保用户总能看到主页
         * 如果已经在主页，就什么都不做
         * 注意：这里用递归调用ui_manager_navigate_to
         * 递归会直接返回，因为已经在主页（Step 2的检查会触发） */
        if (g_ui_ctx.current_screen != SCREEN_HOME) {
            ui_manager_navigate_to(SCREEN_HOME);
        }
        return; /* 直接返回 */
    }

    /* Step 2: 调用当前屏幕的on_exit回调
     * 在返回之前，给当前屏幕一个清理的机会
     * 例如：保存状态、停止动画等
     *
     * 注意：主页不应该显示返回按钮
     * 所以能执行到这里的，当前屏幕肯定不是主页 */
    const UIScreenOps* current_ops = g_screens[g_ui_ctx.current_screen];
    if (current_ops && current_ops->on_exit) {
        current_ops->on_exit(&g_ui_ctx);
    }

    /* Step 3: 从栈中弹出上一个屏幕
     * screen_stack[stack_top]存储了上一个屏幕的ID
     * 将这个ID取出，恢复为当前屏幕 */
    g_ui_ctx.current_screen = g_ui_ctx.screen_stack[g_ui_ctx.stack_top];

    /* Step 4: 栈顶指针减1
     * 表示栈中的元素减少了一个
     * 下次返回会弹出再上一个屏幕 */
    g_ui_ctx.stack_top--;

    /* Step 5: 设置重绘标志
     * 设置needs_redraw为true
     * 通知系统需要重绘返回后的屏幕内容 */
    g_ui_ctx.needs_redraw = true;

    /* Step 6: 调用新屏幕（弹出后的当前屏幕）的on_enter回调
     * 在屏幕显示之前，给屏幕一个初始化的机会
     * 因为栈中的屏幕可能已经被其他屏幕覆盖，需要重新初始化显示
     *
     * 检查函数表和on_enter是否有效 */
    const UIScreenOps* new_ops = g_screens[g_ui_ctx.current_screen];
    if (new_ops && new_ops->on_enter) {
        new_ops->on_enter(&g_ui_ctx);
    }
}

/**
 * @brief 获取当前屏幕ID
 *
 * @return 当前屏幕枚举值
 */
UIScreen ui_manager_get_current_screen(void)
{
    /* 直接返回UI上下文中存储的当前屏幕ID
     * 这是一个UIScreen枚举值
     * 调用者可以用它来判断当前是哪个屏幕
     * 例如：if (ui_manager_get_current_screen() == SCREEN_HOME) { ... } */
    return g_ui_ctx.current_screen;
}

/**
 * @brief 获取UI上下文指针
 *
 * @return 全局UI上下文引用
 */
UIContext* ui_manager_get_context(void)
{
    /* 返回全局UI上下文的地址
     * 返回类型是UIContext*
     * 调用者可以通过返回的指针访问UI上下文的所有字段
     *
     * 注意：返回的是指针，不是副本
     * 调用者可以直接修改上下文内容（需要谨慎）
     *
     * 使用场景：
     * - 获取屏幕尺寸：ctx->screen_width, ctx->screen_height
     * - 获取当前屏幕：ctx->current_screen
     * - 修改重绘标志：ctx->needs_redraw = true */
    return &g_ui_ctx;
}

/**
 * @brief 打印关于信息
 *
 * 显示系统版本和硬件信息
 */
void ui_button_about(void)
{
    /* 打印系统信息框的第一行（顶部边框）
     * 使用等号填充，形成一条水平线 */
    printf("=================================\n");

    /* 打印系统名称
     * "Car Terminal"表示车载终端
     * "v1.0"是版本号 */
    printf("  Car Terminal v1.0\n");

    /* 打印目标硬件平台
     * "T527 IMX6ULL"是全志T527芯片搭配NXP i.MX6ULL处理器 */
    printf("  Target: T527 IMX6ULL\n");

    /* 打印LCD屏幕分辨率
     * 480x272是TFT屏幕的常见分辨率 */
    printf("  LCD: 480x272\n");

    /* 打印触摸屏芯片型号
     * GT911是汇顶科技生产的电容式触摸屏驱动芯片 */
    printf("  Touch: GT911\n");

    /* 打印系统信息框的底部边框 */
    printf("=================================\n");

    /* 立即刷新输出缓冲区
     * 避免信息在打印后延迟显示
     * 在嵌入式系统中尤其重要，因为stdout可能是缓冲的 */
    fflush(stdout);
}
