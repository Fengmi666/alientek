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
 * @brief 触摸屏文件描述符
 */
static int touch_fd = -1;

/**
 * @brief 触摸屏设备路径
 */
static char touch_device[64] = TOUCH_DEVICE;

/**
 * @brief 当前触摸点
 */
static TouchPoint current_touch = {-1, -1, 0, 0};

/**
 * @brief 校准参数
 */
static TouchCalibration calibration = {0, 0, 0, 0, 0, 0, 0};

/**
 * @brief 当前触摸原始坐标
 */
static int touch_x = -1;
static int touch_y = -1;

/**
 * @brief 将原始坐标转换为屏幕坐标
 * @param value 原始坐标值
 * @param min_val 原始最小值
 * @param max_val 原始最大值
 * @param screen_size 屏幕尺寸
 * @return 转换后的屏幕坐标
 */
static int raw_to_screen(int value, int min_val, int max_val, int screen_size)
{
    if (max_val <= min_val)
        return screen_size / 2;
    return (value - min_val) * screen_size / (max_val - min_val);
}

/**
 * @brief 初始化触摸屏设备
 * @param device 设备文件路径，NULL使用默认路径/dev/input/event2
 * @return 成功返回0，失败返回-1
 */
int touch_init(const char *device)
{
    if (device != NULL) {
        strncpy(touch_device, device, sizeof(touch_device) - 1);
        touch_device[sizeof(touch_device) - 1] = '\0';
    }

    touch_fd = open(touch_device, O_RDWR);
    if (touch_fd < 0) {
        perror("open touch device error");
        return -1;
    }
    printf("Touch device opened: %s\n", touch_device);
    return 0;
}

/**
 * @brief 清理触摸屏资源
 */
void touch_cleanup(void)
{
    if (touch_fd >= 0) {
        close(touch_fd);
        touch_fd = -1;
    }
}

/**
 * @brief 获取当前触摸点
 * @return TouchPoint结构体
 */
TouchPoint touch_get_current_point(void)
{
    return current_touch;
}

/**
 * @brief 读取触摸事件
 * @param event 事件结构体指针
 * @return 成功返回1，超时返回0，失败返回-1
 *
 * 使用poll机制等待触摸事件，支持：
 * - 按下事件（TOUCH_EVENT_PRESS）
 * - 释放事件（TOUCH_EVENT_RELEASE）
 * - 移动事件（TOUCH_EVENT_MOVE）
 */
int touch_read_event(TouchEvent *event)
{
    struct input_event input_event;
    struct pollfd pfd;
    int ret;

    if (touch_fd < 0 || event == NULL) {
        return -1;
    }

    memset(event, 0, sizeof(TouchEvent));
    event->type = TOUCH_EVENT_NONE;

    pfd.fd = touch_fd;
    pfd.events = POLLIN;
    pfd.revents = 0;

    ret = poll(&pfd, 1, 100);
    if (ret < 0) {
        perror("poll error");
        return -1;
    } else if (ret == 0) {
        return 0;
    }

    if (pfd.revents & (POLLERR | POLLHUP | POLLNVAL)) {
        return -1;
    }

    if (pfd.revents & POLLIN) {
        ret = read(touch_fd, &input_event, sizeof(struct input_event));
        if (ret < 0) {
            return -1;
        } else if (ret != sizeof(struct input_event)) {
            return 0;
        }

        if (input_event.type == EV_ABS) {
            switch (input_event.code) {
                case ABS_X:
                    touch_x = input_event.value;
                    break;
                case ABS_Y:
                    touch_y = input_event.value;
                    break;
                case ABS_MT_POSITION_X:
                    touch_x = input_event.value;
                    break;
                case ABS_MT_POSITION_Y:
                    touch_y = input_event.value;
                    break;
            }
        }
        else if (input_event.type == EV_KEY) {
            if (input_event.code == BTN_TOUCH || input_event.code == BTN_LEFT) {
                if (input_event.value == 1) {
                    current_touch.pressed = 1;
                    current_touch.x = touch_x;
                    current_touch.y = touch_y;
                    current_touch.valid = 1;
                    event->type = TOUCH_EVENT_PRESS;
                    event->raw_x = touch_x;
                    event->raw_y = touch_y;
                    if (calibration.calibrated) {
                        event->x = raw_to_screen(touch_x, calibration.min_x, calibration.max_x, calibration.screen_width);
                        event->y = raw_to_screen(touch_y, calibration.min_y, calibration.max_y, calibration.screen_height);
                    } else {
                        event->x = touch_x;
                        event->y = touch_y;
                    }
                }
                else if (input_event.value == 0) {
                    if (current_touch.pressed) {
                        event->type = TOUCH_EVENT_RELEASE;
                        event->raw_x = touch_x;
                        event->raw_y = touch_y;
                        if (calibration.calibrated) {
                            event->x = raw_to_screen(touch_x, calibration.min_x, calibration.max_x, calibration.screen_width);
                            event->y = raw_to_screen(touch_y, calibration.min_y, calibration.max_y, calibration.screen_height);
                        } else {
                            event->x = touch_x;
                            event->y = touch_y;
                        }
                    }
                    current_touch.pressed = 0;
                    current_touch.valid = 0;
                }
            }
        }
        else if (input_event.type == EV_SYN) {
            if (current_touch.pressed && current_touch.valid) {
                if (current_touch.x != touch_x || current_touch.y != touch_y) {
                    event->type = TOUCH_EVENT_MOVE;
                    current_touch.x = touch_x;
                    current_touch.y = touch_y;
                    event->raw_x = touch_x;
                    event->raw_y = touch_y;
                    if (calibration.calibrated) {
                        event->x = raw_to_screen(touch_x, calibration.min_x, calibration.max_x, calibration.screen_width);
                        event->y = raw_to_screen(touch_y, calibration.min_y, calibration.max_y, calibration.screen_height);
                    } else {
                        event->x = touch_x;
                        event->y = touch_y;
                    }
                }
            }
        }
    }

    return 1;
}

/**
 * @brief 校准触摸屏（使用默认参数）
 * @param screen_width 屏幕宽度
 * @param screen_height 屏幕高度
 * @return 成功返回0
 */
int touch_calibrate(int screen_width, int screen_height)
{
    calibration.screen_width = screen_width;
    calibration.screen_height = screen_height;
    calibration.min_x = 0;
    calibration.max_x = 450;
    calibration.min_y = 0;
    calibration.max_y = 250;
    calibration.calibrated = 1;
    printf("Touch calibrated: screen=%dx%d, raw range=0-450(x) 0-250(y)\n", screen_width, screen_height);
    return 0;
}

/**
 * @brief 设置校准参数
 * @param min_x X轴最小值
 * @param max_x X轴最大值
 * @param min_y Y轴最小值
 * @param max_y Y轴最大值
 */
void touch_set_calibration(int min_x, int max_x, int min_y, int max_y)
{
    calibration.min_x = min_x;
    calibration.max_x = max_x;
    calibration.min_y = min_y;
    calibration.max_y = max_y;
    calibration.calibrated = 1;
    printf("Touch calibration set: x=%d-%d, y=%d-%d\n", min_x, max_x, min_y, max_y);
}

/**
 * @brief 检查是否已校准
 * @return 已校准返回1，否则返回0
 */
int touch_is_calibrated(void)
{
    return calibration.calibrated;
}

/**
 * @brief 获取校准参数
 * @param cal 校准参数结构体指针
 */
void touch_get_calibration(TouchCalibration *cal)
{
    if (cal != NULL) {
        memcpy(cal, &calibration, sizeof(TouchCalibration));
    }
}

int touch_read(TouchData *data)
{
    if (touch_fd < 0 || data == NULL) {
        return -1;
    }

    data->x = touch_x;
    data->y = touch_y;
    data->pressed = current_touch.pressed;

    return 1;
}