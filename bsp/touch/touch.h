/**
 * @file touch.h
 * @brief 触摸屏驱动头文件
 *
 * 提供触摸屏初始化、事件读取和校准功能
 */

#ifndef __TOUCH_H__
#define __TOUCH_H__

#include <stdint.h>

#define TOUCH_DEVICE "/dev/input/event2"

/**
 * @brief 触摸点结构体
 */
typedef struct {
    int x;         /**< 触摸点X坐标 */
    int y;         /**< 触摸点Y坐标 */
    int pressed;   /**< 按下状态 */
    int valid;     /**< 数据有效标志 */
} TouchPoint;

/**
 * @brief 触摸屏校准参数
 */
typedef struct {
    int min_x;         /**< X轴最小值 */
    int max_x;         /**< X轴最大值 */
    int min_y;         /**< Y轴最小值 */
    int max_y;         /**< Y轴最大值 */
    int screen_width;   /**< 屏幕宽度 */
    int screen_height; /**< 屏幕高度 */
    int calibrated;    /**< 已校准标志 */
} TouchCalibration;

/**
 * @brief 触摸事件类型
 */
typedef enum {
    TOUCH_EVENT_PRESS,   /**< 按下事件 */
    TOUCH_EVENT_RELEASE, /**< 释放事件 */
    TOUCH_EVENT_MOVE,    /**< 移动事件 */
    TOUCH_EVENT_NONE     /**< 无事件 */
} TouchEventType;

/**
 * @brief 触摸事件结构体
 */
typedef struct {
    TouchEventType type; /**< 事件类型 */
    int x;               /**< 屏幕X坐标 */
    int y;               /**< 屏幕Y坐标 */
    int raw_x;           /**< 原始X坐标 */
    int raw_y;           /**< 原始Y坐标 */
} TouchEvent;

/**
 * @brief 触摸数据结构体
 */
typedef struct {
    int x;         /**< X坐标 */
    int y;         /**< Y坐标 */
    int pressed;   /**< 按下状态 */
} TouchData;

/**
 * @brief 初始化触摸屏设备
 * @param device 设备文件路径，NULL使用默认路径
 * @return 成功返回0，失败返回-1
 */
int touch_init(const char *device);

/**
 * @brief 清理触摸屏资源
 */
void touch_cleanup(void);

/**
 * @brief 获取当前触摸点
 * @return TouchPoint结构体
 */
TouchPoint touch_get_current_point(void);

/**
 * @brief 读取触摸事件
 * @param event 事件结构体指针
 * @return 成功返回1，超时返回0，失败返回-1
 */
int touch_read_event(TouchEvent *event);

/**
 * @brief 读取触摸原始数据
 * @param data 触摸数据结构体指针
 * @return 成功返回1，失败返回-1
 */
int touch_read(TouchData *data);

/**
 * @brief 校准触摸屏
 * @param screen_width 屏幕宽度
 * @param screen_height 屏幕高度
 * @return 成功返回0
 */
int touch_calibrate(int screen_width, int screen_height);

/**
 * @brief 设置校准参数
 * @param min_x X轴最小值
 * @param max_x X轴最大值
 * @param min_y Y轴最小值
 * @param max_y Y轴最大值
 */
void touch_set_calibration(int min_x, int max_x, int min_y, int max_y);

/**
 * @brief 检查是否已校准
 * @return 已校准返回1，否则返回0
 */
int touch_is_calibrated(void);

/**
 * @brief 获取校准参数
 * @param cal 校准参数结构体指针
 */
void touch_get_calibration(TouchCalibration *cal);

#endif