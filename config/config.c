/**
 * @file config.c
 * @brief 系统配置实现
 *
 * 实现系统配置参数的存储和访问
 * 采用单例模式，全局只有一个配置实例
 *
 * 设计概述：
 * - 使用静态全局变量g_config存储配置
 * - 提供getter和setter函数访问配置项
 * - 配置默认值在编译时确定
 * - 支持运行时修改配置
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "config.h"

/**
 * @brief 系统配置结构体
 *
 * 存储所有系统配置参数
 * 包括屏幕、触摸屏、字体、资源路径等信息
 *
 * 设计说明：
 * - 使用静态分配，不使用堆内存
 * - 字符串字段使用固定长度数组
 * - 避免动态内存分配，简化管理
 */
typedef struct {
    /** 屏幕宽度（像素）
     *  - 通常为480（TFT屏幕分辨率）
     *  - 影响UI布局和触摸坐标计算 */
    int screen_width;

    /** 屏幕高度（像素）
     *  - 通常为272
     *  - 与screen_width配合确定屏幕区域 */
    int screen_height;

    /** 色彩深度（Bits Per Pixel）
     *  - 通常为32位（ARGB格式）
     *  - 影响颜色表示范围
     *  - 32位 = Alpha(8) + Red(8) + Green(8) + Blue(8) */
    int bpp;

    /** 触摸屏设备路径
     *  - Linux设备文件路径
     *  - 通常为/dev/input/event2
     *  - 最大长度127字符 + 结束符 */
    char touch_device[128];

    /** 字体文件路径
     *  - TTF(TrueType Font)文件路径
     *  - 用于显示中文等字符
     *  - 最大长度255字符 + 结束符 */
    char font_path[256];

    /** 资源根目录路径
     *  - 所有资源（图片、字体、配置）的根目录
     *  - 通常指向U盘挂载点
     *  - 最大长度255字符 + 结束符 */
    char resource_root[256];

    /** 字体大小（像素）
     *  - 用于FreeType渲染
     *  - 影响文字显示大小
     *  - 常见值为16、24、32等 */
    int font_size;
} SystemConfig;

/**
 * @brief 全局配置实例（使用编译期默认值初始化）
 *
 * static修饰保证只有本文件内可访问
 * 使用初始化列表设置默认值
 *
 * 默认值来源：
 * - 屏幕：480x272（常见TFT分辨率）
 * - 触摸屏：/dev/input/event2
 * - 字体：/mnt/udisk/fonts/STKAITI.TTF
 *
 * 注意：
 * - 全局变量在程序启动时就初始化
 * - 在main函数之前就可用
 * - 生命周期贯穿整个程序运行期间
 */
static SystemConfig g_config = {
    /* 使用config.h中定义的宏初始化各字段
     * 这种方式便于集中管理默认值
     * 修改宏定义即可改变默认值 */
    .screen_width = DEFAULT_SCREEN_WIDTH,     /* 480 */
    .screen_height = DEFAULT_SCREEN_HEIGHT,   /* 272 */
    .bpp = DEFAULT_BPP,                     /* 32 */
    .touch_device = DEFAULT_TOUCH_DEVICE,    /* "/dev/input/event2" */
    .font_path = DEFAULT_FONT_PATH,          /* "/mnt/udisk/fonts/STKAITI.TTF" */
    .resource_root = DEFAULT_RESOURCE_ROOT,   /* "/mnt/udisk" */
    .font_size = DEFAULT_FONT_SIZE           /* 24 */
};

/**
 * @brief 初始化配置系统
 *
 * 执行配置模块的初始化
 * 目前只是简单返回成功
 *
 * 未来扩展：
 * - 可以从文件加载配置
 * - 可以从环境变量读取配置
 * - 可以检测硬件自动调整配置
 *
 * @return 成功返回0
 *
 * 注意：
 * - 当前实现为空
 * - 但保留此函数以保持接口一致性
 * - 方便将来扩展
 */
int config_init(void)
{
    /* 返回0表示初始化成功
     * 虽然没有实际初始化操作
     * 但保留函数以备将来扩展
     * 调用者可以假设返回0表示成功 */
    return 0;
}

/**
 * @brief 获取屏幕尺寸
 *
 * 通过输出参数返回屏幕的宽度和高度
 *
 * 参数说明：
 * - width：输出参数，返回屏幕宽度（像素）
 * - height：输出参数，返回屏幕高度（像素）
 *
 * 使用示例：
 * @code
 * int w, h;
 * config_get_screen_size(&w, &h);
 * printf("Screen: %dx%d\n", w, h);
 * @endcode
 *
 * 注意事项：
 * - 参数可以为NULL，表示不需要该值
 * - 例如：config_get_screen_size(&w, NULL) 只获取宽度
 *
 * @param width 输出屏幕宽度，传入NULL表示不获取
 * @param height 输出屏幕高度，传入NULL表示不获取
 */
void config_get_screen_size(int *width, int *height)
{
    /* Step 1: 检查width参数是否有效
     * 如果不为NULL，将全局配置中的screen_width赋值给它
     * 如果为NULL，不执行任何操作 */
    if (width) {
        /* 解除引用width指针，将g_config.screen_width写入*width
         * 相当于：*width = g_config.screen_width */
        *width = g_config.screen_width;
    }

    /* Step 2: 检查height参数是否有效
     * 如果不为NULL，将全局配置中的screen_height赋值给它
     * 逻辑与width相同 */
    if (height) {
        *height = g_config.screen_height;
    }
}

/**
 * @brief 获取触摸屏设备路径
 *
 * 返回触摸屏设备文件的路径
 *
 * 返回值：
 * - 返回指向字符数组的常量指针
 * - 字符串以'\0'结尾
 * - 不要修改返回的字符串
 *
 * 使用示例：
 * @code
 * const char* device = config_get_touch_device();
 * printf("Touch device: %s\n", device);
 * @endcode
 *
 * @return 触摸屏设备路径字符串
 */
const char* config_get_touch_device(void)
{
    /* 直接返回全局配置中的touch_device数组首地址
     * 返回类型是const char*，表示不允许通过返回的指针修改内容
     * 调用者可以使用这个指针读取字符串
     * 但不应该修改其指向的内容 */
    return g_config.touch_device;
}

/**
 * @brief 获取字体文件路径
 *
 * 返回TTF字体文件的完整路径
 *
 * @return 字体文件路径字符串
 */
const char* config_get_font_path(void)
{
    /* 返回font_path字段
     * 这个路径指向一个TrueType字体文件
     * 用于FreeType库渲染中文字符 */
    return g_config.font_path;
}

/**
 * @brief 获取资源根目录
 *
 * 返回资源文件（图片、字体、配置等）的根目录
 *
 * @return 资源根目录路径字符串
 */
const char* config_get_resource_root(void)
{
    /* 返回resource_root字段
     * 资源根目录是所有资源文件的父目录
     * 通常指向U盘挂载点 */
    return g_config.resource_root;
}

/**
 * @brief 获取字体大小
 *
 * 返回用于FreeType渲染的字体大小
 *
 * @return 字体大小（像素）
 */
int config_get_font_size(void)
{
    /* 返回font_size字段
     * 这个值影响文字渲染的高度
     * 例如：24表示字体高度24像素 */
    return g_config.font_size;
}

/**
 * @brief 设置屏幕尺寸
 *
 * 修改全局配置中的屏幕宽高
 *
 * 参数说明：
 * - width：新的屏幕宽度
 * - height：新的屏幕高度
 *
 * 使用场景：
 * - 从LCD驱动获取实际尺寸后更新配置
 * - 运行时动态调整屏幕分辨率
 *
 * @param width 新的屏幕宽度（像素）
 * @param height 新的屏幕高度（像素）
 */
void config_set_screen_size(int width, int height)
{
    /* 直接赋值更新配置
     * 不做参数有效性检查
     * 调用者应确保参数合理 */

    /* Step 1: 更新屏幕宽度
     * 将传入的width参数保存到全局配置 */
    g_config.screen_width = width;

    /* Step 2: 更新屏幕高度
     * 将传入的height参数保存到全局配置 */
    g_config.screen_height = height;
}

/**
 * @brief 设置触摸屏设备路径
 *
 * 修改触摸屏设备文件路径
 *
 * 参数说明：
 * - device：新的设备路径字符串
 *
 * 安全措施：
 * - 检查device是否为NULL
 * - 使用strncpy限制复制长度
 * - 确保字符串以'\0'结尾
 *
 * @param device 新的设备路径
 */
void config_set_touch_device(const char *device)
{
    /* Step 1: 检查device参数有效性
     * 只有device非NULL时才执行复制
     * 避免对空指针进行解引用 */
    if (device) {
        /* Step 2: 安全复制字符串
         * strncpy参数：
         * - 目标：g_config.touch_device
         * - 源：device
         * - 长度：sizeof(g_config.touch_device) - 1
         *
         * -1是为了确保最后有空间存放结束符'\0'
         * strncpy会在指定长度内复制字符串
         * 如果源字符串超过长度，会截断 */

        /* Step 3: 确保字符串以'\0'结尾
         * strncpy不会自动添加结束符的情况：
         * - 源字符串长度 >= sizeof - 1
         * 此时数组最后一个字节可能不是'\0'
         * 需要手动设置确保字符串正确终止
         *
         * 设置数组最后一个元素为'\0'
         * sizeof(g_config.touch_device) - 1 是数组的最大有效索引
         * 即数组的最后一个字节位置 */
        strncpy(g_config.touch_device, device, sizeof(g_config.touch_device) - 1);
        g_config.touch_device[sizeof(g_config.touch_device) - 1] = '\0';
    }
}

/**
 * @brief 设置字体文件路径
 *
 * 修改TTF字体文件的路径
 *
 * @param path 新的字体文件路径
 */
void config_set_font_path(const char *path)
{
    /* 逻辑与config_set_touch_device相同
     * 区别是操作的字段不同 */

    if (path) {
        /* 复制字符串到font_path字段
         * 限制长度为255字符（sizeof - 1） */
        strncpy(g_config.font_path, path, sizeof(g_config.font_path) - 1);

        /* 确保字符串以'\0'结尾
         * 防止字符串越界 */
        g_config.font_path[sizeof(g_config.font_path) - 1] = '\0';
    }
}

/**
 * @brief 设置资源根目录
 *
 * 修改资源文件的根目录路径
 *
 * @param path 新的资源根目录路径
 */
void config_set_resource_root(const char *path)
{
    /* 逻辑与config_set_touch_device相同
     * 区别是操作的字段不同 */

    if (path) {
        strncpy(g_config.resource_root, path, sizeof(g_config.resource_root) - 1);
        g_config.resource_root[sizeof(g_config.resource_root) - 1] = '\0';
    }
}

/**
 * @brief 设置字体大小
 *
 * 修改用于FreeType渲染的字体大小
 *
 * @param size 新的字体大小（像素）
 */
void config_set_font_size(int size)
{
    /* 直接赋值保存字体大小
     * 不做参数有效性检查
     * 建议size为正数且在合理范围内（如8-72） */
    g_config.font_size = size;
}
