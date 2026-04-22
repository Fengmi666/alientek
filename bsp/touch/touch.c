/**
 * @file touch.c
 * @brief 触摸屏驱动实现
 *
 * 实现触摸屏设备的初始化、事件读取、校准和坐标转换功能
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <poll.h>
#include <linux/input.h>
#include "touch.h"

/**
 * @brief 触摸屏设备文件描述符
 *
 * 保存打开的触摸屏设备文件描述符
 * -1表示未打开或已关闭
 */
static int touch_fd = -1;

/**
 * @brief 触摸屏设备路径
 *
 * 保存触摸屏设备文件路径
 * 默认值为/dev/input/event2，可通过touch_init参数指定
 */
static char touch_device[64] = TOUCH_DEVICE;

/**
 * @brief 当前触摸点状态
 *
 * 保存当前触摸点的坐标和按下状态
 * 用于在触摸事件处理中跟踪触摸状态
 */
static TouchPoint current_touch = {-1, -1, 0, 0};

/**
 * @brief 触摸屏校准参数
 *
 * 保存触摸屏校准数据，用于将原始触摸坐标转换为屏幕坐标
 * 包括原始坐标的最小最大值和屏幕尺寸
 */
static TouchCalibration calibration = {0, 0, 0, 0, 0, 0, 0};

/**
 * @brief 当前触摸原始坐标
 *
 * 保存从触摸屏读取的原始（未校准）坐标
 * 每次EV_ABS事件时更新
 */
static int touch_x = -1;   /**< 原始X坐标 */
static int touch_y = -1;   /**< 原始Y坐标 */

/**
 * @brief 将原始坐标转换为屏幕坐标
 *
 * 根据校准参数，将触摸屏原始坐标线性映射到屏幕坐标
 *
 * 转换公式：
 * screen_coord = (raw_value - min_val) * screen_size / (max_val - min_val)
 *
 * @param value 原始坐标值（触摸屏报告的原始值）
 * @param min_val 原始坐标最小值（校准参数）
 * @param max_val 原始坐标最大值（校准参数）
 * @param screen_size 屏幕尺寸（宽度或高度）
 * @return 转换后的屏幕坐标
 *
 * 示例：
 * - 原始范围：0-450，屏幕：0-480
 * - 原始值225 → 屏幕值240
 *
 * 边界处理：
 * - 如果 max_val <= min_val（未校准），返回屏幕中心
 */
static int raw_to_screen(int value, int min_val, int max_val, int screen_size)
{
    /* 检查校准参数是否有效 */
    if (max_val <= min_val)
        return screen_size / 2;  /* 返回屏幕中心作为默认值 */

    /* 执行线性映射：value从[min_val,max_val]映射到[0,screen_size] */
    return (value - min_val) * screen_size / (max_val - min_val);
}

/**
 * @brief 初始化触摸屏设备
 *
 * 打开指定的触摸屏设备文件，并保存设备路径
 *
 * @param device 设备文件路径，NULL使用默认路径/dev/input/event2
 * @return 成功返回0，失败返回-1
 *
 * 初始化步骤：
 * 1. 如果提供了设备路径，复制到全局变量
 * 2. 打开设备文件（读写模式）
 * 3. 打印设备路径确认
 *
 * 设备路径说明：
 * - 常见路径：/dev/input/event2、/dev/input/event0等
 * - 具体路径取决于内核配置和设备枚举顺序
 * - 可以通过查看/proc/bus/input/devices确认
 */
int touch_init(const char *device)
{
    /* 第1步：处理设备路径参数 */
    if (device != NULL) {
        /* 将设备路径复制到全局变量 */
        strncpy(touch_device, device, sizeof(touch_device) - 1);
        /* 确保字符串以'\0'结尾 */
        touch_device[sizeof(touch_device) - 1] = '\0';
    }

    /* 第2步：打开触摸屏设备文件 */
    /* O_RDWR表示读写模式（需要获取原始触摸数据时使用） */
    touch_fd = open(touch_device, O_RDWR);

    /* 第3步：检查打开是否成功 */
    if (touch_fd < 0) {
        /* 打印错误信息 */
        perror("open touch device error");
        return -1;  /* 返回错误码 */
    }

    /* 第4步：打印设备信息 */
    printf("Touch device opened: %s\n", touch_device);

    /* 第5步：返回成功 */
    return 0;
}

/**
 * @brief 清理触摸屏资源
 *
 * 关闭打开的触摸屏设备文件描述符
 *
 * 调用时机：
 * - 程序退出前
 * - 需要重新初始化触摸屏时
 */
void touch_cleanup(void)
{
    /* 检查文件描述符是否有效 */
    if (touch_fd >= 0) {
        /* 关闭设备文件 */
        close(touch_fd);
        /* 重置为无效值 */
        touch_fd = -1;
    }
}

/**
 * @brief 获取当前触摸点
 *
 * 返回最近一次记录的触摸点状态
 *
 * @return TouchPoint结构体，包含坐标和按下状态
 *
 * 使用场景：
 * - 查询当前触摸状态
 * - 在非事件驱动模式下获取触摸位置
 */
TouchPoint touch_get_current_point(void)
{
    /* 直接返回全局结构体副本 */
    return current_touch;
}

/**
 * @brief 读取触摸事件
 *
 * 从触摸屏设备读取一个输入事件，并转换为应用层触摸事件
 * 使用poll机制等待事件，支持超时
 *
 * @param event 事件结构体指针，用于存储读取的事件
 * @return 成功返回1（读取到事件），超时返回0，失败返回-1
 *
 * Linux输入事件模型：
 * - 事件类型（type）：EV_ABS（绝对坐标）、EV_KEY（按键）、EV_SYN（同步）
 * - 事件代码（code）：如ABS_X、ABS_Y、BTN_TOUCH
 * - 事件值（value）：如坐标值、按下状态
 *
 * 触摸事件处理流程：
 * 1. 使用poll等待事件（100ms超时）
 * 2. 读取原始input_event结构
 * 3. 根据事件类型分别处理：
 *    - EV_ABS：更新原始坐标
 *    - EV_KEY：处理按下/释放事件
 *    - EV_SYN：处理移动事件
 * 4. 如果已校准，转换为屏幕坐标
 *
 * 事件类型判断：
 * - 按下：EV_KEY + BTN_TOUCH/BTN_LEFT + value=1
 * - 释放：EV_KEY + BTN_TOUCH/BTN_LEFT + value=0
 * - 移动：EV_SYN + 当前坐标与上次不同
 */
int touch_read_event(TouchEvent *event)
{
    /* 定义用于存储Linux输入事件的结构体 */
    struct input_event input_event;
    /* 定义poll文件描述符结构体 */
    struct pollfd pfd;
    /* 存储返回值 */
    int ret;

    /* 第1步：参数和状态检查 */
    if (touch_fd < 0 || event == NULL) {
        return -1;  /* 文件描述符无效或参数为空 */
    }

    /* 第2步：初始化事件结构体 */
    /* 清零整个结构体 */
    memset(event, 0, sizeof(TouchEvent));
    /* 默认为无事件 */
    event->type = TOUCH_EVENT_NONE;

    /* 第3步：设置poll结构体 */
    pfd.fd = touch_fd;        /* 监视的文件描述符 */
    pfd.events = POLLIN;      /* 监视可读事件 */
    pfd.revents = 0;          /* 初始化返回事件为0 */

    /* 第4步：等待触摸事件（poll机制） */
    /* 参数：pollfd数组指针、数组元素个数、超时时间（毫秒） */
    ret = poll(&pfd, 1, 100);  /* 等待100毫秒 */

    /* 第5步：处理poll返回值 */
    if (ret < 0) {
        /* poll系统调用失败 */
        perror("poll error");
        return -1;
    } else if (ret == 0) {
        /* 超时，没有事件 */
        return 0;
    }

    /* 第6步：检查是否有错误事件 */
    /* POLLERR：错误事件 */
    /* POLLHUP：挂起事件 */
    /* POLLNVAL：文件描述符无效 */
    if (pfd.revents & (POLLERR | POLLHUP | POLLNVAL)) {
        return -1;
    }

    /* 第7步：检查是否有可读事件（POLLIN） */
    if (pfd.revents & POLLIN) {
        /* 读取一个input_event结构体 */
        ret = read(touch_fd, &input_event, sizeof(struct input_event));

        /* 检查读取是否成功 */
        if (ret < 0) {
            return -1;
        } else if (ret != sizeof(struct input_event)) {
            /* 读取大小不匹配，可能数据不完整 */
            return 0;
        }

        /* ========== 第8步：处理EV_ABS（绝对坐标）事件 ========== */
        /* EV_ABS表示绝对坐标事件，如触摸屏的X/Y位置 */
        if (input_event.type == EV_ABS) {
            /* 根据事件代码分别处理 */
            switch (input_event.code) {
                /* 单点触摸X坐标 */
                case ABS_X:
                    touch_x = input_event.value;
                    break;

                /* 单点触摸Y坐标 */
                case ABS_Y:
                    touch_y = input_event.value;
                    break;

                /* 多点触摸X坐标（第一个触点） */
                case ABS_MT_POSITION_X:
                    touch_x = input_event.value;
                    break;

                /* 多点触摸Y坐标（第一个触点） */
                case ABS_MT_POSITION_Y:
                    touch_y = input_event.value;
                    break;
            }
        }

        /* ========== 第9步：处理EV_KEY（按键）事件 ========== */
        /* EV_KEY表示按键事件，BTN_TOUCH是触摸屏的按下按钮 */
        else if (input_event.type == EV_KEY) {
            /* 检查是否是触摸按钮（BTN_TOUCH或BTN_LEFT） */
            if (input_event.code == BTN_TOUCH || input_event.code == BTN_LEFT) {
                /* value=1表示按下，value=0表示释放 */
                if (input_event.value == 1) {
                    /* ========== 处理按下事件 ========== */

                    /* 更新当前触摸状态 */
                    current_touch.pressed = 1;       /* 标记为按下 */
                    current_touch.x = touch_x;        /* 保存X坐标 */
                    current_touch.y = touch_y;        /* 保存Y坐标 */
                    current_touch.valid = 1;         /* 标记数据有效 */

                    /* 设置事件类型为按下 */
                    event->type = TOUCH_EVENT_PRESS;

                    /* 保存原始坐标 */
                    event->raw_x = touch_x;
                    event->raw_y = touch_y;

                    /* 根据是否校准决定输出坐标 */
                    if (calibration.calibrated) {
                        /* 已校准：转换为屏幕坐标 */
                        event->x = raw_to_screen(touch_x, calibration.min_x,
                                                 calibration.max_x, calibration.screen_width);
                        event->y = raw_to_screen(touch_y, calibration.min_y,
                                                 calibration.max_y, calibration.screen_height);
                    } else {
                        /* 未校准：直接使用原始坐标 */
                        event->x = touch_x;
                        event->y = touch_y;
                    }
                }
                else if (input_event.value == 0) {
                    /* ========== 处理释放事件 ========== */

                    /* 检查之前是否有按下（防止误触发的释放） */
                    if (current_touch.pressed) {
                        /* 设置事件类型为释放 */
                        event->type = TOUCH_EVENT_RELEASE;

                        /* 保存原始坐标 */
                        event->raw_x = touch_x;
                        event->raw_y = touch_y;

                        /* 根据是否校准决定输出坐标 */
                        if (calibration.calibrated) {
                            /* 已校准：转换为屏幕坐标 */
                            event->x = raw_to_screen(touch_x, calibration.min_x,
                                                     calibration.max_x, calibration.screen_width);
                            event->y = raw_to_screen(touch_y, calibration.min_y,
                                                     calibration.max_y, calibration.screen_height);
                        } else {
                            /* 未校准：直接使用原始坐标 */
                            event->x = touch_x;
                            event->y = touch_y;
                        }
                    }

                    /* 重置触摸状态 */
                    current_touch.pressed = 0;   /* 标记为释放 */
                    current_touch.valid = 0;     /* 标记数据无效 */
                }
            }
        }

        /* ========== 第10步：处理EV_SYN（同步）事件 ========== */
        /* EV_SYN表示事件同步，用于标记一组相关事件的结束 */
        /* 移动事件通常在EV_SYN阶段检测 */
        else if (input_event.type == EV_SYN) {
            /* 检查是否处于按下状态且数据有效 */
            if (current_touch.pressed && current_touch.valid) {
                /* 检查坐标是否发生变化（移动检测） */
                if (current_touch.x != touch_x || current_touch.y != touch_y) {
                    /* 设置事件类型为移动 */
                    event->type = TOUCH_EVENT_MOVE;

                    /* 更新当前触摸坐标 */
                    current_touch.x = touch_x;
                    current_touch.y = touch_y;

                    /* 保存原始坐标 */
                    event->raw_x = touch_x;
                    event->raw_y = touch_y;

                    /* 根据是否校准决定输出坐标 */
                    if (calibration.calibrated) {
                        /* 已校准：转换为屏幕坐标 */
                        event->x = raw_to_screen(touch_x, calibration.min_x,
                                                 calibration.max_x, calibration.screen_width);
                        event->y = raw_to_screen(touch_y, calibration.min_y,
                                                 calibration.max_y, calibration.screen_height);
                    } else {
                        /* 未校准：直接使用原始坐标 */
                        event->x = touch_x;
                        event->y = touch_y;
                    }
                }
            }
        }
    }

    /* 第11步：返回成功（读取到事件） */
    return 1;
}

/**
 * @brief 校准触摸屏（使用默认参数）
 *
 * 设置触摸屏的默认校准参数
 *
 * @param screen_width 屏幕宽度（像素）
 * @param screen_height 屏幕高度（像素）
 * @return 成功返回0
 *
 * 默认校准参数：
 * - X轴范围：0-450
 * - Y轴范围：0-250
 *
 * 这些默认值适用于特定的触摸屏硬件
 * 实际项目中应通过实际校准获取准确参数
 *
 * 校准原理：
 * - 触摸屏报告的原始坐标是ADC值（0-4095等）
 * - 校准参数将ADC值映射到屏幕像素坐标
 * - 线性映射：screen = (raw - min) * screen_size / (max - min)
 */
int touch_calibrate(int screen_width, int screen_height)
{
    /* 保存屏幕尺寸到校准参数 */
    calibration.screen_width = screen_width;
    calibration.screen_height = screen_height;

    /* 设置默认X轴范围（原始坐标） */
    calibration.min_x = 0;    /* X轴最小原始值 */
    calibration.max_x = 450;  /* X轴最大原始值 */

    /* 设置默认Y轴范围（原始坐标） */
    calibration.min_y = 0;    /* Y轴最小原始值 */
    calibration.max_y = 250;  /* Y轴最大原始值 */

    /* 标记已校准 */
    calibration.calibrated = 1;

    /* 打印校准信息 */
    printf("Touch calibrated: screen=%dx%d, raw range=0-450(x) 0-250(y)\n",
           screen_width, screen_height);

    return 0;  /* 成功返回0 */
}

/**
 * @brief 设置校准参数
 *
 * 手动设置触摸屏的校准参数
 *
 * @param min_x X轴最小原始坐标
 * @param max_x X轴最大原始坐标
 * @param min_y Y轴最小原始坐标
 * @param max_y Y轴最大原始坐标
 *
 * 使用场景：
 * - 从持久化存储（文件）加载校准参数
 * - 手动测试和调试
 * - 工厂校准流程
 */
void touch_set_calibration(int min_x, int max_x, int min_y, int max_y)
{
    /* 直接更新校准参数 */
    calibration.min_x = min_x;
    calibration.max_x = max_x;
    calibration.min_y = min_y;
    calibration.max_y = max_y;

    /* 标记已校准 */
    calibration.calibrated = 1;

    /* 打印校准信息 */
    printf("Touch calibration set: x=%d-%d, y=%d-%d\n",
           min_x, max_x, min_y, max_y);
}

/**
 * @brief 检查是否已校准
 *
 * 查询触摸屏校准状态
 *
 * @return 已校准返回1，未校准返回0
 *
 * 使用场景：
 * - 启动时检查是否需要校准
 * - 决定是否进行坐标转换
 */
int touch_is_calibrated(void)
{
    /* 直接返回校准标志 */
    return calibration.calibrated;
}

/**
 * @brief 获取校准参数
 *
 * 将当前校准参数复制到提供的结构体
 *
 * @param cal 校准参数结构体指针（输出参数）
 *
 * 注意：
 * - 调用者需要保证cal不为NULL
 * - 会复制整个TouchCalibration结构体
 */
void touch_get_calibration(TouchCalibration *cal)
{
    /* 检查参数有效性 */
    if (cal != NULL) {
        /* 使用memcpy复制校准参数 */
        memcpy(cal, &calibration, sizeof(TouchCalibration));
    }
}

/**
 * @brief 读取触摸原始数据
 *
 * 获取当前的触摸状态（原始坐标）
 *
 * @param data 触摸数据结构体指针（输出参数）
 * @return 成功返回1，失败返回-1
 *
 * 与touch_read_event的区别：
 * - touch_read_event：等待并解析完整的事件流
 * - touch_read：直接返回当前状态，无阻塞
 *
 * 使用场景：
 * - 轮询模式下获取触摸状态
 * - 查询当前触摸位置（无需等待事件）
 */
int touch_read(TouchData *data)
{
    /* 第1步：参数检查 */
    if (touch_fd < 0 || data == NULL) {
        return -1;  /* 文件描述符无效或参数为空 */
    }

    /* 第2步：复制触摸数据到输出参数 */
    data->x = touch_x;                       /* 原始X坐标 */
    data->y = touch_y;                       /* 原始Y坐标 */
    data->pressed = current_touch.pressed;   /* 按下状态 */

    /* 第3步：返回成功 */
    return 1;
}
