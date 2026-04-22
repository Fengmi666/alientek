/**
 * @file ui_anim.h
 * @brief 动画缓动函数
 *
 * 提供插值计算等动画辅助函数
 *
 * 动画系统支持：
 * - 线性动画（Linear）
 * - 缓入动画（Ease In）
 * - 缓出动画（Ease Out）
 * - 缓入缓出动画（Ease In Out）
 *
 * 使用方式：
 * 1. 创建动画结构体
 * 2. 调用init函数初始化
 * 3. 在主循环中调用update
 * 4. 调用get_value获取当前值
 */

#ifndef __UI_ANIM_H__
#define __UI_ANIM_H__

#include <stdint.h>
#include <stdbool.h>

/**
 * @brief 缓动类型枚举
 *
 * 定义不同的动画缓动函数
 * 缓动函数控制动画的速度曲线
 */
typedef enum {
    EASE_LINEAR = 0,   /**< 线性 - 匀速运动 */
    EASE_IN,           /**< 缓入 - 开始慢，逐渐加快 */
    EASE_OUT,          /**< 缓出 - 开始快，逐渐减慢 */
    EASE_IN_OUT,       /**< 缓入缓出 - 开始和结束都慢，中间快 */
} EaseType;

/**
 * @brief 整数动画结构体
 *
 * 用于需要整数值的动画（如坐标、尺寸）
 */
typedef struct {
    int32_t start_value;    /**< 起始值 */
    int32_t end_value;      /**< 结束值 */
    uint32_t duration_ms;   /**< 动画持续时间（毫秒） */
    uint32_t elapsed_ms;    /**< 已过去的时间（毫秒） */
    EaseType ease;          /**< 缓动类型 */
    bool running;           /**< 动画是否正在运行 */
} UIAnimLinear;

/**
 * @brief 浮点数动画结构体
 *
 * 用于需要浮点值的动画（如透明度、缩放）
 */
typedef struct {
    float start_value;     /**< 起始值 */
    float end_value;       /**< 结束值 */
    uint32_t duration_ms;   /**< 动画持续时间（毫秒） */
    uint32_t elapsed_ms;    /**< 已过去的时间（毫秒） */
    EaseType ease;          /**< 缓动类型 */
    bool running;           /**< 动画是否正在运行 */
} UIAnimFloat;

/**
 * @brief 初始化整数动画
 *
 * @param anim 动画结构体指针
 * @param start 起始值
 * @param end 结束值
 * @param duration_ms 持续时间（毫秒）
 * @param ease 缓动类型
 */
void ui_anim_linear_init(UIAnimLinear* anim, int32_t start, int32_t end, uint32_t duration_ms, EaseType ease);

/**
 * @brief 初始化浮点数动画
 *
 * @param anim 动画结构体指针
 * @param start 起始值
 * @param end 结束值
 * @param duration_ms 持续时间（毫秒）
 * @param ease 缓动类型
 */
void ui_anim_float_init(UIAnimFloat* anim, float start, float end, uint32_t duration_ms, EaseType ease);

/**
 * @brief 更新整数动画
 *
 * @param anim 动画结构体指针
 * @param delta_ms 增量时间（毫秒）
 */
void ui_anim_update(UIAnimLinear* anim, uint32_t delta_ms);

/**
 * @brief 更新浮点数动画
 *
 * @param anim 动画结构体指针
 * @param delta_ms 增量时间（毫秒）
 */
void ui_anim_update_float(UIAnimFloat* anim, uint32_t delta_ms);

/**
 * @brief 获取整数动画当前值
 *
 * @param anim 动画结构体指针
 * @return 当前插值结果
 */
int32_t ui_anim_get_value(UIAnimLinear* anim);

/**
 * @brief 获取浮点数动画当前值
 *
 * @param anim 动画结构体指针
 * @return 当前插值结果
 */
float ui_anim_get_float_value(UIAnimFloat* anim);

/**
 * @brief 查询整数动画是否在运行
 *
 * @param anim 动画结构体指针
 * @return true表示正在运行
 */
bool ui_anim_is_running(UIAnimLinear* anim);

/**
 * @brief 查询浮点数动画是否在运行
 *
 * @param anim 动画结构体指针
 * @return true表示正在运行
 */
bool ui_anim_is_running_float(UIAnimFloat* anim);

/**
 * @brief 重置整数动画
 *
 * @param anim 动画结构体指针
 */
void ui_anim_reset(UIAnimLinear* anim);

/**
 * @brief 重置浮点数动画
 *
 * @param anim 动画结构体指针
 */
void ui_anim_reset_float(UIAnimFloat* anim);

/**
 * @brief 缓入缓出计算
 *
 * @param t 输入值（0.0-1.0）
 * @return 缓动后的值
 */
float ui_anim_ease_in_out(float t);

/**
 * @brief 缓入计算
 *
 * @param t 输入值（0.0-1.0）
 * @return 缓动后的值
 */
float ui_anim_ease_in(float t);

/**
 * @brief 缓出计算
 *
 * @param t 输入值（0.0-1.0）
 * @return 缓动后的值
 */
float ui_anim_ease_out(float t);

/**
 * @brief 整数线性插值
 *
 * @param a 起始值
 * @param b 结束值
 * @param t 插值因子（0.0-1.0）
 * @return 插值结果
 */
int32_t ui_anim_lerp(int32_t a, int32_t b, float t);

/**
 * @brief 浮点数线性插值
 *
 * @param a 起始值
 * @param b 结束值
 * @param t 插值因子（0.0-1.0）
 * @return 插值结果
 */
float ui_anim_lerp_float(float a, float b, float t);

#endif
