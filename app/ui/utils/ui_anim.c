/**
 * @file ui_anim.c
 * @brief 动画缓动函数实现
 *
 * 提供插值计算等动画辅助函数
 * 支持多种缓动函数，实现平滑的动画效果
 */

#include "ui_anim.h"

/**
 * @brief 应用缓动函数
 *
 * 根据缓动类型对输入值t进行变换
 * 这是动画系统的核心算法
 *
 * 缓动曲线说明：
 * - LINEAR（线性）：t 不变，匀速运动
 * - EASE_IN（缓入）：t²，开始慢，逐渐加快
 * - EASE_OUT（缓出）：t(2-t)，开始快，逐渐减慢
 * - EASE_IN_OUT（缓入缓出）：2t² (t<0.5) 或 2t(2-t)-1 (t≥0.5)
 *
 * @param t 输入值（0.0-1.0），表示动画进度
 * @param ease 缓动类型
 * @return 缓动后的值（0.0-1.0）
 */
static float ease_apply(float t, EaseType ease)
{
    /* 根据缓动类型进行不同的计算
     * switch语句用于多分支选择
     * 比多个if-else更高效 */
    switch (ease) {
        /* 缓入（Ease In）
         * 公式：t * t
         * 特点：开始时速度慢，逐渐加快
         * 应用场景：物体从静止开始运动
         * 曲线形状：抛物线前半段
         *
         * 例如：t=0.5 → 0.25（慢）
         *      t=1.0 → 1.0（最快） */
        case EASE_IN:
            return t * t;

        /* 缓出（Ease Out）
         * 公式：t * (2 - t)
         * 特点：开始时速度快，逐渐减慢
         * 应用场景：物体减速停止
         * 曲线形状：抛物线后半段
         *
         * 例如：t=0.0 → 0.0（最快）
         *      t=0.5 → 0.75
         *      t=1.0 → 1.0 */
        case EASE_OUT:
            return t * (2 - t);

        /* 缓入缓出（Ease In Out）
         * 公式：2t² (当t<0.5) 或 2t(2-t)-1 (当t≥0.5)
         * 特点：开始和结束都慢，中间快
         * 应用场景：需要平滑过渡的动画
         * 曲线形状：S型曲线
         *
         * 第一段(t<0.5)：2t²
         * 第二段(t≥0.5)：2t(2-t)-1
         *
         * 例如：t=0.25 → 2*0.0625=0.125
         *      t=0.5 → 2*0.25-1=-0.5+0.5? 实际是1
         *      t=0.75 → 2*0.75*(2-0.75)-1 = 1.875-1 = 0.875 */
        case EASE_IN_OUT:
            return (t < 0.5f) ? (2 * t * t) : (t * (4 - 2 * t) - 1);

        /* 线性（默认情况）
         * 公式：t（不变）
         * 特点：匀速运动，速度不变
         * 应用场景：需要匀速的运动
         * 曲线形状：45度直线 */
        default:
            return t;
    }
}

/**
 * @brief 初始化整数动画实现
 *
 * 初始化一个整数类型动画的所有参数
 * 动画用于在两个整数值之间平滑过渡
 *
 * @param anim 动画结构体指针
 * @param start 起始值（动画开始时的值）
 * @param end 结束值（动画结束时的值）
 * @param duration_ms 动画持续时间（毫秒）
 * @param ease 缓动类型
 */
void ui_anim_linear_init(UIAnimLinear* anim, int32_t start, int32_t end, uint32_t duration_ms, EaseType ease)
{
    /* Step 1: 设置起始值
     * 动画开始时显示的数值
     * 例如：从位置100开始动画 */
    anim->start_value = start;

    /* Step 2: 设置结束值
     * 动画结束时显示的数值
     * 例如：动画到位置300结束 */
    anim->end_value = end;

    /* Step 3: 设置动画持续时间
     * 单位是毫秒（ms）
     * 例如：1000表示动画持续1秒
     *       500表示动画持续0.5秒 */
    anim->duration_ms = duration_ms;

    /* Step 4: 重置已过去的时间为0
     * 刚开始动画，还没有经过任何时间
     * 每次开始新动画时都需要重置 */
    anim->elapsed_ms = 0;

    /* Step 5: 设置缓动类型
     * 决定动画的速度曲线
     * 例如：EASE_IN_OUT会使用缓入缓出效果 */
    anim->ease = ease;

    /* Step 6: 设置运行标志为true
     * true表示动画正在运行
     * 当动画完成或被停止时会被设置为false */
    anim->running = true;
}

/**
 * @brief 初始化浮点数动画实现
 *
 * 初始化一个浮点数类型动画的所有参数
 * 用于透明度、缩放等需要小数的动画
 *
 * @param anim 动画结构体指针
 * @param start 起始值
 * @param end 结束值
 * @param duration_ms 持续时间（毫秒）
 * @param ease 缓动类型
 */
void ui_anim_float_init(UIAnimFloat* anim, float start, float end, uint32_t duration_ms, EaseType ease)
{
    /* 与ui_anim_linear_init逻辑相同
     * 只是数据类型为float而不是int32_t
     * 详见整数版本的注释 */

    anim->start_value = start;
    anim->end_value = end;
    anim->duration_ms = duration_ms;
    anim->elapsed_ms = 0;
    anim->ease = ease;
    anim->running = true;
}

/**
 * @brief 更新整数动画实现
 *
 * 增加动画已过去的时间
 * 当时间超过持续时间时，自动停止动画
 *
 * @param anim 动画结构体指针
 * @param delta_ms 增量时间（毫秒），通常是两帧之间的时间差
 */
void ui_anim_update(UIAnimLinear* anim, uint32_t delta_ms)
{
    /* Step 1: 检查动画是否正在运行
     * 如果running为false，说明动画已经停止
     * 不需要再更新时间，直接返回 */
    if (!anim->running) {
        return;
    }

    /* Step 2: 增加已过去的时间
     * delta_ms是帧与帧之间的时间差
     * 例如：60FPS时，delta_ms ≈ 16.67ms
     * 累积后anim->elapsed_ms表示动画开始后总共过去的时间 */
    anim->elapsed_ms += delta_ms;

    /* Step 3: 检查是否已达到动画持续时间
     * 如果已过去的时间 >= 动画总时长
     * 说明动画已经完成 */
    if (anim->elapsed_ms >= anim->duration_ms) {
        /* Step 3a: 修正已过去的时间
         * 不应该超过总时长，设置为等于总时长
         * 避免计算插值时出现异常值 */
        anim->elapsed_ms = anim->duration_ms;

        /* Step 3b: 设置运行标志为false
         * 动画已完成，不再需要更新
         * 这是动画自动停止的处理 */
        anim->running = false;
    }
}

/**
 * @brief 更新浮点数动画实现
 *
 * @param anim 动画结构体指针
 * @param delta_ms 增量时间（毫秒）
 */
void ui_anim_update_float(UIAnimFloat* anim, uint32_t delta_ms)
{
    /* 与ui_anim_update逻辑相同
     * 区别是操作的动画数据类型不同（float vs int32_t）
     * 详见整数版本的注释 */

    if (!anim->running) {
        return;
    }

    anim->elapsed_ms += delta_ms;
    if (anim->elapsed_ms >= anim->duration_ms) {
        anim->elapsed_ms = anim->duration_ms;
        anim->running = false;
    }
}

/**
 * @brief 获取整数动画当前值实现
 *
 * 计算当前时间点的插值结果
 * 基于已过去的时间和缓动函数
 *
 * 计算公式：
 * t = elapsed_ms / duration_ms（进度，0-1之间）
 * eased_t = ease_apply(t, ease)（应用缓动）
 * value = lerp(start, end, eased_t)（线性插值）
 *
 * @param anim 动画结构体指针
 * @return 当前时间点的动画值
 */
int32_t ui_anim_get_value(UIAnimLinear* anim)
{
    /* Step 1: 处理持续时间为0的特殊情况
     * 如果duration_ms为0，说明动画是瞬时的
     * 直接返回结束值，避免除以零的错误
     *
     * 例如：duration=0表示无延迟动画
     *       应该直接跳到最终状态 */
    if (anim->duration_ms == 0) {
        return anim->end_value;
    }

    /* Step 2: 计算动画进度t
     * t = 已过去时间 / 总时间
     * 结果是一个0到1之间的浮点数
     * 0表示动画刚开始
     * 1表示动画刚好结束
     *
     * 例如：duration=1000ms, elapsed=250ms
     * t = 250/1000 = 0.25（动画完成了25%） */
    float t = (float)anim->elapsed_ms / anim->duration_ms;

    /* Step 3: 应用缓动函数
     * 将原始进度t转换为缓动后的进度
     * 如果是EASE_OUT，开始时t增长快后来慢
     * eased_t仍然是0到1之间的值
     *
     * 例如：t=0.5, EASE_OUT
     * eased_t = 0.5 * (2 - 0.5) = 0.75 */
    float eased_t = ease_apply(t, anim->ease);

    /* Step 4: 计算线性插值结果
     * 使用ui_anim_lerp进行插值
     * 在起始值和结束值之间，根据eased_t比例计算当前值
     *
     * 例如：start=0, end=100, eased_t=0.5
     * value = 0 + (100 - 0) * 0.5 = 50
     * 即动画进行到一半时，值刚好在起始和结束的正中间 */
    return ui_anim_lerp(anim->start_value, anim->end_value, eased_t);
}

/**
 * @brief 获取浮点数动画当前值实现
 *
 * @param anim 动画结构体指针
 * @return 当前时间点的动画值
 */
float ui_anim_get_float_value(UIAnimFloat* anim)
{
    /* 与ui_anim_get_value逻辑相同
     * 区别是数据类型为float，返回值也是float
     * 详见整数版本的注释 */

    if (anim->duration_ms == 0) {
        return anim->end_value;
    }

    float t = (float)anim->elapsed_ms / anim->duration_ms;
    float eased_t = ease_apply(t, anim->ease);
    return ui_anim_lerp_float(anim->start_value, anim->end_value, eased_t);
}

/**
 * @brief 查询整数动画是否运行实现
 *
 * @param anim 动画结构体指针
 * @return true表示动画正在运行
 */
bool ui_anim_is_running(UIAnimLinear* anim)
{
    /* 直接返回running标志
     * true = 动画正在运行
     * false = 动画已停止（完成或被停止） */
    return anim->running;
}

/**
 * @brief 查询浮点数动画是否运行实现
 *
 * @param anim 动画结构体指针
 * @return true表示动画正在运行
 */
bool ui_anim_is_running_float(UIAnimFloat* anim)
{
    /* 与ui_anim_is_running逻辑相同 */
    return anim->running;
}

/**
 * @brief 重置整数动画实现
 *
 * 将动画重置到初始状态
 * 重新从0开始计时，并设置为运行状态
 *
 * @param anim 动画结构体指针
 */
void ui_anim_reset(UIAnimLinear* anim)
{
    /* Step 1: 重置已过去的时间为0
     * 动画重新从开始时刻计时 */
    anim->elapsed_ms = 0;

    /* Step 2: 设置为运行状态
     * 重置后动画可以立即开始运行
     * 需要配合ui_anim_update使用 */
    anim->running = true;
}

/**
 * @brief 重置浮点数动画实现
 *
 * @param anim 动画结构体指针
 */
void ui_anim_reset_float(UIAnimFloat* anim)
{
    /* 与ui_anim_reset逻辑相同 */
    anim->elapsed_ms = 0;
    anim->running = true;
}

/**
 * @brief 缓入缓出计算实现
 *
 * 直接调用ease_apply函数
 * 便捷函数，不需要手动创建动画结构体
 *
 * @param t 输入值（0.0-1.0）
 * @return 缓动后的值
 */
float ui_anim_ease_in_out(float t)
{
    /* 直接调用内部函数ease_apply
     * 传入EASE_IN_OUT作为缓动类型
     * 返回缓动计算后的结果 */
    return ease_apply(t, EASE_IN_OUT);
}

/**
 * @brief 缓入计算实现
 *
 * @param t 输入值（0.0-1.0）
 * @return 缓动后的值
 */
float ui_anim_ease_in(float t)
{
    /* 直接调用ease_apply，传入EASE_IN类型 */
    return ease_apply(t, EASE_IN);
}

/**
 * @brief 缓出计算实现
 *
 * @param t 输入值（0.0-1.0）
 * @return 缓动后的值
 */
float ui_anim_ease_out(float t)
{
    /* 直接调用ease_apply，传入EASE_OUT类型 */
    return ease_apply(t, EASE_OUT);
}

/**
 * @brief 整数线性插值实现
 *
 * 在两个整数之间进行线性插值
 *
 * 插值公式：a + (b - a) * t
 * 含义：
 * - t=0时：结果=a
 * - t=1时：结果=b
 * - t=0.5时：结果=(a+b)/2（a和b的平均值）
 *
 * @param a 起始值
 * @param b 结束值
 * @param t 插值因子（0.0-1.0）
 * @return 插值结果
 */
int32_t ui_anim_lerp(int32_t a, int32_t b, float t)
{
    /* 线性插值计算：a + (b - a) * t
     *
     * 推导：
     * 当t=0时，a + (b-a)*0 = a
     * 当t=1时，a + (b-a)*1 = a + b - a = b
     * 当t=0.5时，a + (b-a)*0.5 = (a+b)/2
     *
     * 例如：a=100, b=300, t=0.5
     * result = 100 + (300-100) * 0.5 = 100 + 100 = 200
     *
     * 注意：
     * (b - a) * t 的结果需要强制转换为int32_t
     * 因为(b-a)是int32_t，t是float，结果是float
     * 加法运算时float会转换为int32_t，小数部分会被截断
     * 对于UI动画来说，这种精度损失通常是可以接受的 */
    return a + (int32_t)((b - a) * t);
}

/**
 * @brief 浮点数线性插值实现
 *
 * 在两个浮点数之间进行线性插值
 *
 * @param a 起始值
 * @param b 结束值
 * @param t 插值因子（0.0-1.0）
 * @return 插值结果
 */
float ui_anim_lerp_float(float a, float b, float t)
{
    /* 与ui_anim_lerp相同
     * 但操作的是浮点数
     * 不需要强制类型转换，精度更高
     *
     * 公式：a + (b - a) * t
     * 结果仍然是float类型
     *
     * 例如：a=0.0, b=1.0, t=0.75
     * result = 0.0 + (1.0 - 0.0) * 0.75 = 0.75 */
    return a + (b - a) * t;
}
