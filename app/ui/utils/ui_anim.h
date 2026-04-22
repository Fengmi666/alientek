/**
 * @file ui_anim.h
 * @brief 动画缓动函数
 *
 * 提供插值计算等动画辅助函数
 */

#ifndef __UI_ANIM_H__
#define __UI_ANIM_H__

#include <stdint.h>
#include <stdbool.h>

typedef enum {
    EASE_LINEAR = 0,
    EASE_IN,
    EASE_OUT,
    EASE_IN_OUT,
} EaseType;

typedef struct {
    int32_t start_value;
    int32_t end_value;
    uint32_t duration_ms;
    uint32_t elapsed_ms;
    EaseType ease;
    bool running;
} UIAnimLinear;

typedef struct {
    float start_value;
    float end_value;
    uint32_t duration_ms;
    uint32_t elapsed_ms;
    EaseType ease;
    bool running;
} UIAnimFloat;

void ui_anim_linear_init(UIAnimLinear* anim, int32_t start, int32_t end, uint32_t duration_ms, EaseType ease);
void ui_anim_float_init(UIAnimFloat* anim, float start, float end, uint32_t duration_ms, EaseType ease);
void ui_anim_update(UIAnimLinear* anim, uint32_t delta_ms);
void ui_anim_update_float(UIAnimFloat* anim, uint32_t delta_ms);
int32_t ui_anim_get_value(UIAnimLinear* anim);
float ui_anim_get_float_value(UIAnimFloat* anim);
bool ui_anim_is_running(UIAnimLinear* anim);
bool ui_anim_is_running_float(UIAnimFloat* anim);
void ui_anim_reset(UIAnimLinear* anim);
void ui_anim_reset_float(UIAnimFloat* anim);
float ui_anim_ease_in_out(float t);
float ui_anim_ease_in(float t);
float ui_anim_ease_out(float t);
int32_t ui_anim_lerp(int32_t a, int32_t b, float t);
float ui_anim_lerp_float(float a, float b, float t);

#endif