/**
 * @file widget.c
 * @brief Widget基类实现
 *
 * 实现Widget基类的所有通用方法
 * 这些方法为所有UI组件提供共同的行为
 * 具体组件继承这些行为，并通过函数指针实现个性化功能
 *
 * 设计要点：
 * - 所有属性初始化在widget_init中统一处理
 * - 状态/可见性变化时自动标记needs_redraw
 * - 绘制和触摸处理由具体组件实现（通过函数指针）
 */

#include <string.h>
#include "widget.h"

/**
 * @brief Widget基类初始化实现
 *
 * 将Widget结构体的所有字段初始化为默认值
 * 使用memset先将所有字段清零，然后设置必要的初始值
 *
 * 初始化规则：
 * - 坐标和尺寸设置为传入参数值
 * - state初始化为WIDGET_STATE_NORMAL
 * - visible初始化为true（默认可见）
 * - needs_redraw初始化为true（需要首次绘制）
 * - 所有函数指针初始化为NULL（由具体组件设置）
 * - user_data初始化为NULL
 *
 * @param w 组件指针
 * @param type 组件类型
 * @param x 左上角X坐标
 * @param y 左上角Y坐标
 * @param width 宽度
 * @param height 高度
 */
void widget_init(Widget* w, WidgetType type, uint32_t x, uint32_t y, uint32_t width, uint32_t height)
{
    /* Step 1: 将Widget结构体的所有字节清零
     * 这样可以确保所有字段都有明确的初始值
     * 避免使用未初始化内存导致的随机行为 */
    memset(w, 0, sizeof(Widget));

    /* Step 2: 设置组件类型
     * type用于标识组件的种类（如按钮、标签等）
     * 便于后续类型判断和处理 */
    w->type = type;

    /* Step 3: 设置组件的位置坐标
     * x和y表示组件左上角在屏幕上的位置 */
    w->x = x;
    w->y = y;

    /* Step 4: 设置组件的尺寸
     * width表示组件的宽度
     * height表示组件的高度 */
    w->width = width;
    w->height = height;

    /* Step 5: 设置组件的初始状态为正常状态
     * 正常状态表示组件可用且未被用户操作 */
    w->state = WIDGET_STATE_NORMAL;

    /* Step 6: 设置组件初始可见
     * true表示组件可见，会被绘制和响应触摸
     * false表示隐藏，不绘制也不响应触摸 */
    w->visible = true;

    /* Step 7: 标记组件需要重绘
     * true表示组件需要重新绘制
     * 用于首次显示或内容变化时触发绘制
     * UI主循环会检查此标志并调用draw函数 */
    w->needs_redraw = true;
}

/**
 * @brief 矩形范围检测实现
 *
 * 检测给定的屏幕坐标是否在组件的矩形范围内
 * 采用左闭右开区间：[x, x+width) x [y, y+height)
 *
 * 使用有符号整数比较，允许负坐标输入
 * 这对于处理触摸坐标的偏差很重要
 *
 * @param w 组件指针
 * @param x 待检测X坐标
 * @param y 待检测Y坐标
 * @return true表示坐标在矩形范围内
 */
bool widget_contains(Widget* w, int x, int y)
{
    /* 矩形碰撞检测逻辑：
     * - X坐标必须满足：x >= widget->x AND x < widget->x + widget->width
     * - Y坐标必须满足：y >= widget->y AND y < widget->y + widget->height
     *
     * 使用(int)强制转换是为了支持负坐标
     * 因为某些触摸芯片可能报告负数偏移
     *
     * 返回值：
     * - true：坐标在矩形范围内，触摸命中
     * - false：坐标在矩形范围外，触摸未命中 */
    return (x >= (int)w->x && x <= (int)(w->x + w->width) &&
            y >= (int)w->y && y <= (int)(w->y + w->height));
}

/**
 * @brief 设置组件状态实现
 *
 * 改变组件状态，仅在新状态与当前状态不同时触发重绘标记
 * 这种优化避免了不必要的屏幕刷新
 *
 * 状态变化流程：
 * 1. 比较新旧状态
 * 2. 如果相同，不做任何操作
 * 3. 如果不同，更新状态并标记重绘
 *
 * @param w 组件指针
 * @param state 新的状态值
 */
void widget_set_state(Widget* w, WidgetState state)
{
    /* Step 1: 检查新状态是否与当前状态不同
     * 如果状态没变，不需要任何操作 */
    if (w->state != state) {
        /* Step 2: 更新组件状态为新状态
         * 状态包括：正常(NORMAL)、按下(PRESSED)、禁用(DISABLED) */
        w->state = state;

        /* Step 3: 状态变化后标记组件需要重绘
         * 因为不同状态可能有不同的外观（如按钮按下样式）
         * 下次UI主循环会重新绘制此组件 */
        w->needs_redraw = true;
    }
    /* 如果状态相同，直接返回，不做任何操作 */
}

/**
 * @brief 设置组件可见性实现
 *
 * 改变组件可见状态，仅在状态真正变化时标记重绘
 * 当组件从隐藏变为显示时，需要重绘以在屏幕上呈现
 *
 * @param w 组件指针
 * @param visible true显示，false隐藏
 */
void widget_set_visible(Widget* w, bool visible)
{
    /* Step 1: 检查新的可见性是否与当前不同
     * 如果没变化，不需要任何操作 */
    if (w->visible != visible) {
        /* Step 2: 更新组件可见性标志
         * true = 显示组件
         * false = 隐藏组件 */
        w->visible = visible;

        /* Step 3: 标记组件需要重绘
         * 隐藏时需要重绘以清除屏幕上的内容
         * 显示时需要重绘以呈现组件内容 */
        w->needs_redraw = true;
    }
    /* 如果可见性相同，直接返回 */
}

/**
 * @brief 设置用户数据指针实现
 *
 * 允许为组件关联任意类型的用户数据
 * 这提供了一种扩展组件能力的机制
 *
 * @param w 组件指针
 * @param data 用户数据指针
 */
void widget_set_user_data(Widget* w, void* data)
{
    /* 直接将用户数据指针赋值给组件的user_data字段
     * 这是一个通用指针，可以指向任何类型的数据
     * 具体用途由使用者决定
     * 例如：存储组件的附加信息、回调上下文等 */
    w->user_data = data;
}

/**
 * @brief 获取用户数据指针实现
 *
 * @param w 组件指针
 * @return 之前设置的用户数据指针
 */
void* widget_get_user_data(Widget* w)
{
    /* 直接返回组件存储的用户数据指针
     * 返回值可能为NULL（如果从未设置过）
     * 使用者需要自行判断NULL情况 */
    return w->user_data;
}

/**
 * @brief 绘制组件实现
 *
 * 执行组件的绘制逻辑
 * 绘制前检查两个条件：
 * 1. visible必须为true（隐藏的组件不绘制）
 * 2. needs_redraw必须为true（已同步的不重复绘制）
 *
 * 绘制完成后自动清除needs_redraw标记
 * 这是双缓冲和增量更新策略的一部分
 *
 * @param w 组件指针
 * @param ctx UI上下文指针
 */
void widget_draw(Widget* w, UIContext* ctx)
{
    /* Step 1: 检查组件是否应该被绘制
     * 条件1：组件必须可见（visible == true）
     * 条件2：组件必须需要重绘（needs_redraw == true）
     * 如果任何一个条件不满足，跳过绘制 */
    if (!w->visible || !w->needs_redraw) {
        return; /* 直接返回，不执行绘制 */
    }

    /* Step 2: 调用组件的绘制函数指针
     * 每个具体组件（如Button、Label）会设置自己的draw函数
     * 这里通过函数指针实现多态
     * w->draw指向的是具体组件的绘制实现 */
    if (w->draw) {
        w->draw(w, ctx); /* 调用具体组件的draw函数 */
    }

    /* Step 3: 绘制完成后清除重绘标记
     * 表示组件内容已与屏幕同步
     * 下次只有needs_redraw被标记为true时才会重绘 */
    w->needs_redraw = false;
}

/**
 * @brief 处理触摸事件实现
 *
 * 将触摸事件路由到具体的组件
 * 首先检查组件是否可见，然后检测触摸点是否在组件范围内
 * 只有两者都满足时才调用组件的on_touch回调
 *
 * 注意：这里只检测触摸点是否"命中"组件
 * 实际的按下/释放逻辑由具体组件的on_touch处理
 *
 * @param w 组件指针
 * @param ctx UI上下文指针
 * @param x 触摸X坐标
 * @param y 触摸Y坐标
 * @param pressed true按下，false释放
 */
void widget_handle_touch(Widget* w, UIContext* ctx, int x, int y, bool pressed)
{
    /* Step 1: 检查组件是否可见
     * 不可见的组件不响应触摸事件 */
    if (!w->visible) {
        return; /* 直接返回，不处理触摸 */
    }

    /* Step 2: 检测触摸坐标是否在组件范围内
     * 调用widget_contains进行矩形碰撞检测
     * 如果坐标在组件的矩形区域内，说明触摸命中此组件 */
    if (widget_contains(w, x, y)) {
        /* Step 3: 如果组件设置了on_touch回调函数
         * 则调用该回调处理触摸事件
         * on_touch回调负责处理按下/释放的逻辑
         * （如按钮的按下样式变化、点击响应等）*/
        if (w->on_touch) {
            w->on_touch(w, ctx, x, y, pressed);
        }
    }
    /* 如果触摸点不在组件范围内，不做任何处理 */
}

/**
 * @brief 标记需要重绘实现
 *
 * 设置needs_redraw为true
 * 调用此函数后，下次UI主循环将重绘此组件
 * 通常在组件内容或外观发生变化后调用
 *
 * @param w 组件指针
 */
void widget_mark_needs_redraw(Widget* w)
{
    /* 直接将needs_redraw标志设置为true
     * 这会通知UI主循环：该组件需要被重绘
     * 通常在以下情况调用：
     * - 组件内容发生变化（如文字改变）
     * - 组件状态发生变化（如按钮被按下）
     * - 组件可见性发生变化 */
    w->needs_redraw = true;
}

/**
 * @brief 清除重绘标记实现
 *
 * 设置needs_redraw为false
 * 表示组件当前显示内容与内存数据同步
 *
 * @param w 组件指针
 */
void widget_clear_needs_redraw(Widget* w)
{
    /* 直接将needs_redraw标志设置为false
     * 这表示组件已经完成绘制
     * 屏幕内容与组件状态已同步
     * 下次需要重绘时必须再次调用widget_mark_needs_redraw */
    w->needs_redraw = false;
}

/**
 * @brief 查询重绘状态实现
 *
 * @param w 组件指针
 * @return true表示组件需要重绘
 */
bool widget_needs_redraw(Widget* w)
{
    /* 直接返回组件的重绘标记状态
     * true = 组件需要重绘
     * false = 组件已同步，不需要重绘 */
    return w->needs_redraw;
}
