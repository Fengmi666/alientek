/**
 * @file ui_anim.c
 * @brief 动画缓动函数实现
 */

#include "ui_anim.h"

static float ease_apply(float t, EaseType ease)
{
    switch (ease) {
        case EASE_IN:
            return t * t;
        case EASE_OUT:
            return t * (2 - t);
        case EASE_IN_OUT:
            return (t < 0.5f) ? (2 * t * t) : (t * (4 - 2 * t) - 1);
        default:
            return t;
    }
}

void ui_anim_linear_init(UIAnimLinear* anim, int32_t start, int32_t end, uint32_t duration_ms, EaseType ease)
{
    anim->start_value = start;
    anim->end_value = end;
    anim->duration_ms = duration_ms;
    anim->elapsed_ms = 0;
    anim->ease = ease;
    anim->running = true;
}

void ui_anim_float_init(UIAnimFloat* anim, float start, float end, uint32_t duration_ms, EaseType ease)
{
    anim->start_value = start;
    anim->end_value = end;
    anim->duration_ms = duration_ms;
    anim->elapsed_ms = 0;
    anim->ease = ease;
    anim->running = true;
}

void ui_anim_update(UIAnimLinear* anim, uint32_t delta_ms)
{
    if (!anim->running) {
        return;
    }

    anim->elapsed_ms += delta_ms;
    if (anim->elapsed_ms >= anim->duration_ms) {
        anim->elapsed_ms = anim->duration_ms;
        anim->running = false;
    }
}

void ui_anim_update_float(UIAnimFloat* anim, uint32_t delta_ms)
{
    if (!anim->running) {
        return;
    }

    anim->elapsed_ms += delta_ms;
    if (anim->elapsed_ms >= anim->duration_ms) {
        anim->elapsed_ms = anim->duration_ms;
        anim->running = false;
    }
}

int32_t ui_anim_get_value(UIAnimLinear* anim)
{
    if (anim->duration_ms == 0) {
        return anim->end_value;
    }

    float t = (float)anim->elapsed_ms / anim->duration_ms;
    float eased_t = ease_apply(t, anim->ease);
    return ui_anim_lerp(anim->start_value, anim->end_value, eased_t);
}

float ui_anim_get_float_value(UIAnimFloat* anim)
{
    if (anim->duration_ms == 0) {
        return anim->end_value;
    }

    float t = (float)anim->elapsed_ms / anim->duration_ms;
    float eased_t = ease_apply(t, anim->ease);
    return ui_anim_lerp_float(anim->start_value, anim->end_value, eased_t);
}

bool ui_anim_is_running(UIAnimLinear* anim)
{
    return anim->running;
}

bool ui_anim_is_running_float(UIAnimFloat* anim)
{
    return anim->running;
}

void ui_anim_reset(UIAnimLinear* anim)
{
    anim->elapsed_ms = 0;
    anim->running = true;
}

void ui_anim_reset_float(UIAnimFloat* anim)
{
    anim->elapsed_ms = 0;
    anim->running = true;
}

float ui_anim_ease_in_out(float t)
{
    return ease_apply(t, EASE_IN_OUT);
}

float ui_anim_ease_in(float t)
{
    return ease_apply(t, EASE_IN);
}

float ui_anim_ease_out(float t)
{
    return ease_apply(t, EASE_OUT);
}

int32_t ui_anim_lerp(int32_t a, int32_t b, float t)
{
    return a + (int32_t)((b - a) * t);
}

float ui_anim_lerp_float(float a, float b, float t)
{
    return a + (b - a) * t;
}