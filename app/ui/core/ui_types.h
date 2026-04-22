/**
 * @file ui_types.h
 * @brief UI系统核心类型定义
 *
 * 定义UI系统使用的基本数据类型、结构体、Widget基类和枚举
 * 这是整个UI系统的类型基石，所有UI组件都基于这里定义的类型构建
 */

#ifndef __UI_TYPES_H__
#define __UI_TYPES_H__

#include <stdbool.h>
#include <stdint.h>

/**
 * @brief UI屏幕（页面）枚举类型
 *
 * 定义系统支持的所有屏幕/页面类型
 * 每个屏幕对应一个完整的功能界面，如主页、导航、音乐等
 */
typedef enum {
    SCREEN_HOME = 0,         /**< 主页/主屏幕 - 包含导航入口的主界面 */
    SCREEN_NAVIGATION,       /**< 导航屏幕 - GPS导航功能界面 */
    SCREEN_MUSIC,            /**< 音乐屏幕 - 音乐播放控制界面 */
    SCREEN_SETTINGS,         /**< 设置屏幕 - 系统设置配置界面 */
    SCREEN_REARVIEW,         /**< 后视屏幕 - 后视摄像头显示界面 */
    SCREEN_COUNT             /**< 屏幕总数 - 用于数组大小和边界检查 */
} UIScreen;

/**
 * @brief Widget组件类型枚举
 *
 * 定义所有可创建的UI组件类型
 * 每种类型对应一种特定的UI元素，如按钮、标签、状态栏等
 */
typedef enum {
    WIDGET_TYPE_BASE = 0,    /**< 基础类型 - Widget基类本身 */
    WIDGET_TYPE_BUTTON,       /**< 按钮组件 - 可点击响应的按钮 */
    WIDGET_TYPE_LABEL,        /**< 标签组件 - 静态文本显示 */
    WIDGET_TYPE_STATUSBAR,    /**< 状态栏组件 - 显示系统状态信息 */
} WidgetType;

/**
 * @brief Widget组件状态枚举
 *
 * 定义UI组件可能处于的状态
 * 不同状态会影响组件的显示样式和交互行为
 */
typedef enum {
    WIDGET_STATE_NORMAL = 0,    /**< 正常状态 - 组件可用且未被操作 */
    WIDGET_STATE_PRESSED,        /**< 按下状态 - 组件正被用户按下 */
    WIDGET_STATE_DISABLED,       /**< 禁用状态 - 组件暂时不可用 */
} WidgetState;

/**
 * @brief 前向声明 - 避免循环依赖
 *
 * Widget: UI组件基类结构体
 * UIContext: UI上下文结构体
 * UIScreenOps: 屏幕操作函数表结构体
 */
typedef struct Widget Widget;
typedef struct UIContext UIContext;
typedef struct UIScreenOps UIScreenOps;

/**
 * @brief Widget（UI组件）基类结构体
 *
 * 所有UI组件的基类，包含组件通用属性和回调函数指针
 * 采用对象化设计，通过函数指针实现多态行为
 *
 * 使用方式：
 * - 直接嵌入到具体组件结构体中（如Button、Label）
 * - 通过widget_*系列函数操作
 * - 通过设置draw、on_touch等函数指针实现具体行为
 */
struct Widget {
    WidgetType type;              /**< 组件类型 - 标识这是哪种组件 */
    uint32_t x;                    /**< X坐标 - 组件左上角在屏幕上的X位置（像素） */
    uint32_t y;                    /**< Y坐标 - 组件左上角在屏幕上的Y位置（像素） */
    uint32_t width;                /**< 宽度 - 组件的宽度（像素） */
    uint32_t height;               /**< 高度 - 组件的高度（像素） */
    WidgetState state;             /**< 状态 - 组件当前状态（正常/按下/禁用） */
    bool visible;                  /**< 可见性 - true显示组件，false隐藏组件 */
    bool needs_redraw;             /**< 重绘标记 - true需要重绘，false已绘制无需更新 */

    /**
     * @brief 绘制函数指针
     *
     * 当组件需要绘制时调用此函数
     * @param w 组件指针
     * @param ctx UI上下文指针，包含屏幕尺寸等信息
     */
    void (*draw)(struct Widget* w, UIContext* ctx);

    /**
     * @brief 触摸事件回调函数指针
     *
     * 当触摸事件发生在组件区域内时调用
     * @param w 组件指针
     * @param ctx UI上下文指针
     * @param x 触摸点X坐标
     * @param y 触摸点Y坐标
     * @param pressed true表示按下，false表示释放
     */
    void (*on_touch)(struct Widget* w, UIContext* ctx, int x, int y, bool pressed);

    /**
     * @brief 点击测试函数指针
     *
     * 判断指定坐标是否在组件范围内
     * @param w 组件指针
     * @param x 待测试的X坐标
     * @param y 待测试的Y坐标
     * @return true表示坐标在组件内，false表示在组件外
     */
    bool (*contains)(struct Widget* w, int x, int y);

    void* user_data;              /**< 用户数据指针 - 存储组件关联的自定义数据 */
};

/**
 * @brief UI上下文结构体
 *
 * 存储UI系统的全局状态和上下文信息
 * 整个系统只有一个全局实例，通过ui_manager_get_context()获取
 *
 * 包含内容：
 * - 屏幕物理尺寸
 * - 当前显示的屏幕
 * - 屏幕导航栈（支持返回）
 * - 动画帧计数
 * - 当前焦点组件
 */
struct UIContext {
    uint32_t screen_width;         /**< 屏幕宽度 - 物理屏幕的像素宽度 */
    uint32_t screen_height;        /**< 屏幕高度 - 物理屏幕的像素高度 */
    UIScreen current_screen;       /**< 当前屏幕 - 正在显示的屏幕ID */
    bool needs_redraw;            /**< 全局重绘标记 - true表示需要完全重绘 */
    int animation_frame;          /**< 动画帧计数 - 每帧递增，用于动画和时间相关逻辑 */

    int screen_stack[4];          /**< 屏幕栈 - 存储导航历史，支持多级返回 */
    int stack_top;                /**< 栈顶索引 - -1表示栈空，0-3表示栈中元素数量-1 */

    Widget* focused_widget;       /**< 焦点组件 - 当前接收触摸事件的组件 */
};

/**
 * @brief 屏幕操作函数表结构体
 *
 * 定义每个屏幕（页面）的生命周期函数和交互处理函数
 * 每个屏幕需要提供这些函数的实现，并通过screen_xxx_get_ops()提供给UI管理器
 *
 * 屏幕生命周期：
 * 1. on_enter - 进入屏幕时调用，用于初始化
 * 2. draw - 绘制屏幕内容
 * 3. handle_touch - 处理触摸事件
 * 4. on_exit - 退出屏幕时调用，用于清理
 */
struct UIScreenOps {
    UIScreen id;                  /**< 屏幕ID - 对应UIScreen枚举值 */

    /**
     * @brief 进入屏幕回调
     *
     * 当UI导航切换到此屏幕时调用
     * 用于初始化该屏幕的组件和数据
     * @param ctx UI上下文指针
     */
    void (*on_enter)(UIContext* ctx);

    /**
     * @brief 退出屏幕回调
     *
     * 当UI从此屏幕导航到其他屏幕时调用
     * 用于保存状态或清理资源
     * @param ctx UI上下文指针
     */
    void (*on_exit)(UIContext* ctx);

    /**
     * @brief 绘制函数
     *
     * 绘制屏幕的所有UI元素
     * 每次屏幕需要更新时都会被调用
     * @param ctx UI上下文指针
     */
    void (*draw)(UIContext* ctx);

    /**
     * @brief 触摸事件处理函数
     *
     * 处理发生在屏幕范围内的触摸事件
     * 事件已经被过滤，只包含属于此屏幕的触摸点
     * @param ctx UI上下文指针
     * @param x 触摸点X坐标（释放时的位置）
     * @param y 触摸点Y坐标（释放时的位置）
     * @param pressed true表示按下，false表示释放
     */
    void (*handle_touch)(UIContext* ctx, int x, int y, bool pressed);
};

/**
 * @brief Widget基类初始化函数
 *
 * 初始化Widget结构体的通用属性
 * 所有具体组件创建时都需要先调用此函数
 *
 * @param w 组件指针
 * @param type 组件类型
 * @param x X坐标
 * @param y Y坐标
 * @param wdt 宽度
 * @param h 高度
 */
void widget_init(Widget* w, WidgetType type, uint32_t x, uint32_t y, uint32_t wdt, uint32_t h);

/**
 * @brief Widget点击测试函数
 *
 * 判断给定的屏幕坐标是否在组件范围内
 * 默认实现为矩形范围检测
 *
 * @param w 组件指针
 * @param x 待测试X坐标
 * @param y 待测试Y坐标
 * @return true表示坐标在组件范围内
 */
bool widget_contains(Widget* w, int x, int y);

/**
 * @brief 设置组件状态
 *
 * 改变组件的状态，会触发重绘标记
 *
 * @param w 组件指针
 * @param state 新的状态值
 */
void widget_set_state(Widget* w, WidgetState state);

/**
 * @brief 设置组件可见性
 *
 * 改变组件的可见性，会触发重绘标记
 *
 * @param w 组件指针
 * @param visible true显示，false隐藏
 */
void widget_set_visible(Widget* w, bool visible);

/**
 * @brief 设置用户数据
 *
 * 关联自定义数据到组件
 *
 * @param w 组件指针
 * @param data 用户数据指针
 */
void widget_set_user_data(Widget* w, void* data);

/**
 * @brief 获取用户数据
 *
 * @param w 组件指针
 * @return 之前设置的用户数据指针
 */
void* widget_get_user_data(Widget* w);

/**
 * @brief 绘制组件
 *
 * 调用组件的绘制函数（如果有）
 * 仅在组件可见且需要重绘时才执行绘制
 *
 * @param w 组件指针
 * @param ctx UI上下文指针
 */
void widget_draw(Widget* w, UIContext* ctx);

/**
 * @brief 处理组件触摸事件
 *
 * 如果触摸点在组件范围内，调用组件的on_touch回调
 *
 * @param w 组件指针
 * @param ctx UI上下文指针
 * @param x 触摸X坐标
 * @param y 触摸Y坐标
 * @param pressed true按下，false释放
 */
void widget_handle_touch(Widget* w, UIContext* ctx, int x, int y, bool pressed);

/**
 * @brief 标记组件需要重绘
 *
 * 设置needs_redraw为true，下次主循环会重绘此组件
 *
 * @param w 组件指针
 */
void widget_mark_needs_redraw(Widget* w);

/**
 * @brief 清除重绘标记
 *
 * 设置needs_redraw为false，组件被认为已同步
 *
 * @param w 组件指针
 */
void widget_clear_needs_redraw(Widget* w);

/**
 * @brief 查询是否需要重绘
 *
 * @param w 组件指针
 * @return true表示组件需要重绘
 */
bool widget_needs_redraw(Widget* w);

/**
 * @brief 传感器数据结构体
 *
 * 存储从传感器获取的各种数据
 * 用于在UI上显示温湿度、GPS信号、电量等信息
 */
typedef struct {
    float temperature;     /**< 温度值 - 单位摄氏度 */
    float humidity;        /**< 湿度值 - 单位百分比(%) */
    int sensor1;           /**< 通用传感器1数据 */
    int sensor2;           /**< 通用传感器2数据 */
    int sensor3;           /**< 通用传感器3数据 */
    int sensor4;           /**< 通用传感器4数据 */
    int gps_signal;        /**< GPS信号强度 - 0-100 */
    int battery_level;      /**< 电池电量 - 0-100百分比 */
    int data_valid;        /**< 数据有效性标志 - 0无效，1有效 */
} SensorData;

/**
 * @brief 传感器接口函数表
 *
 * 定义获取各种传感器数据的函数指针
 * 由具体的传感器驱动实现这些函数
 */
typedef struct {
    float (*get_temperature)(void);  /**< 获取温度函数 */
    float (*get_humidity)(void);     /**< 获取湿度函数 */
    int (*get_sensor1)(void);        /**< 获取传感器1数据 */
    int (*get_sensor2)(void);        /**< 获取传感器2数据 */
    int (*get_sensor3)(void);        /**< 获取传感器3数据 */
    int (*get_sensor4)(void);        /**< 获取传感器4数据 */
} SensorInterface;

#endif
