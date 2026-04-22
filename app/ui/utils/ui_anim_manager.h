/**
 * @file ui_anim_manager.h
 * @brief 动画管理器
 *
 * 统一管理所有活跃的动画，支持在主循环中批量更新
 *
 * 功能：
 * - 批量更新所有动画
 * - 动画结束回调
 * - 动画添加和移除
 * - 自动内存管理（固定容量）
 */

#ifndef __UI_ANIM_MANAGER_H__
#define __UI_ANIM_MANAGER_H__

#include <stdint.h>
#include <stdbool.h>
#include "ui_anim.h"

/**
 * @brief 最大同时运行的动画数量
 */
#define MAX_ANIMATIONS 32

/**
 * @brief 前向声明
 */
typedef struct UIAnimManager UIAnimManager;

/**
 * @brief 动画结束回调函数类型
 *
 * @param user_data 用户数据指针
 */
typedef void (*AnimationEndCallback)(void* user_data);

/**
 * @brief 动画条目结构体
 *
 * 包含动画数据和关联的回调
 */
typedef struct {
    UIAnimFloat base;              /**< 动画数据 */
    AnimationEndCallback callback;  /**< 结束回调 */
    void* user_data;               /**< 用户数据 */
    bool active;                   /**< 是否活跃 */
} UIAnimEntry;

/**
 * @brief 动画管理器结构体
 *
 * 管理固定数量的动画条目
 */
struct UIAnimManager {
    UIAnimEntry animations[MAX_ANIMATIONS];  /**< 动画数组 */
    uint32_t count;                          /**< 当前动画数量 */
};

/**
 * @brief 初始化动画管理器
 */
void ui_anim_manager_init(void);

/**
 * @brief 更新所有动画
 *
 * 在主循环中调用
 * 更新每个活跃动画的状态
 * 并在动画结束时调用回调
 *
 * @param delta_ms 增量时间（毫秒）
 */
void ui_anim_manager_update(uint32_t delta_ms);

/**
 * @brief 添加动画
 *
 * @param anim 动画结构体指针
 * @param callback 结束回调（可为NULL）
 * @param user_data 用户数据
 * @return 动画ID（-1表示失败）
 */
int ui_anim_manager_add(UIAnimFloat* anim, AnimationEndCallback callback, void* user_data);

/**
 * @brief 移除动画
 *
 * @param id 动画ID
 */
void ui_anim_manager_remove(int id);

/**
 * @brief 清空所有动画
 */
void ui_anim_manager_clear(void);

/**
 * @brief 检查是否有活跃动画
 *
 * @return true表示有活跃动画
 */
bool ui_anim_manager_has_active(void);

#endif
