/**
 * @file config.c
 * @brief 系统配置实现
 *
 * 实现系统配置参数的存储和访问
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "config.h"

/**
 * @brief 系统配置结构体
 */
typedef struct {
    int screen_width;     /**< 屏幕宽度 */
    int screen_height;    /**< 屏幕高度 */
    int bpp;              /**< 色彩深度 */
    char touch_device[128]; /**< 触摸屏设备路径 */
    char font_path[256];   /**< 字体文件路径 */
    char resource_root[256]; /**< 资源根目录 */
    int font_size;        /**< 字体大小 */
} SystemConfig;

/**
 * @brief 全局配置实例（使用默认值初始化）
 */
static SystemConfig g_config = {
    .screen_width = DEFAULT_SCREEN_WIDTH,
    .screen_height = DEFAULT_SCREEN_HEIGHT,
    .bpp = DEFAULT_BPP,
    .touch_device = DEFAULT_TOUCH_DEVICE,
    .font_path = DEFAULT_FONT_PATH,
    .resource_root = DEFAULT_RESOURCE_ROOT,
    .font_size = DEFAULT_FONT_SIZE
};

/**
 * @brief 初始化配置系统
 * @return 成功返回0
 */
int config_init(void)
{
    return 0;
}

/**
 * @brief 获取屏幕尺寸
 * @param width 输出屏幕宽度
 * @param height 输出屏幕高度
 */
void config_get_screen_size(int *width, int *height)
{
    if (width) *width = g_config.screen_width;
    if (height) *height = g_config.screen_height;
}

/**
 * @brief 获取触摸屏设备路径
 * @return 设备路径字符串
 */
const char* config_get_touch_device(void)
{
    return g_config.touch_device;
}

/**
 * @brief 获取字体文件路径
 * @return 字体路径字符串
 */
const char* config_get_font_path(void)
{
    return g_config.font_path;
}

/**
 * @brief 获取资源根目录
 * @return 资源根目录字符串
 */
const char* config_get_resource_root(void)
{
    return g_config.resource_root;
}

/**
 * @brief 获取字体大小
 * @return 字体大小
 */
int config_get_font_size(void)
{
    return g_config.font_size;
}

/**
 * @brief 设置屏幕尺寸
 * @param width 屏幕宽度
 * @param height 屏幕高度
 */
void config_set_screen_size(int width, int height)
{
    g_config.screen_width = width;
    g_config.screen_height = height;
}

/**
 * @brief 设置触摸屏设备路径
 * @param device 设备路径
 */
void config_set_touch_device(const char *device)
{
    if (device) {
        strncpy(g_config.touch_device, device, sizeof(g_config.touch_device) - 1);
        g_config.touch_device[sizeof(g_config.touch_device) - 1] = '\0';
    }
}

/**
 * @brief 设置字体文件路径
 * @param path 字体路径
 */
void config_set_font_path(const char *path)
{
    if (path) {
        strncpy(g_config.font_path, path, sizeof(g_config.font_path) - 1);
        g_config.font_path[sizeof(g_config.font_path) - 1] = '\0';
    }
}

/**
 * @brief 设置资源根目录
 * @param path 资源根目录路径
 */
void config_set_resource_root(const char *path)
{
    if (path) {
        strncpy(g_config.resource_root, path, sizeof(g_config.resource_root) - 1);
        g_config.resource_root[sizeof(g_config.resource_root) - 1] = '\0';
    }
}

/**
 * @brief 设置字体大小
 * @param size 字体大小
 */
void config_set_font_size(int size)
{
    g_config.font_size = size;
}