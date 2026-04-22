/**
 * @file config.h
 * @brief 系统配置头文件
 *
 * 提供系统配置参数的获取和设置接口
 */

#ifndef __CONFIG_H__
#define __CONFIG_H__

#ifdef __cplusplus
extern "C" {
#endif

#define DEFAULT_SCREEN_WIDTH  480     /**< 默认屏幕宽度 */
#define DEFAULT_SCREEN_HEIGHT 272     /**< 默认屏幕高度 */
#define DEFAULT_BPP           32      /**< 默认色彩深度 */

#define DEFAULT_TOUCH_DEVICE  "/dev/input/event2" /**< 默认触摸屏设备 */
#define DEFAULT_TOUCH_MIN_RAW 0        /**< 默认触摸原始值最小值 */
#define DEFAULT_TOUCH_MAX_RAW 4095     /**< 默认触摸原始值最大值 */

#define DEFAULT_FONT_SIZE     24       /**< 默认字体大小 */

#define DEFAULT_RESOURCE_ROOT "/mnt/udisk" /**< 默认资源根目录 */
#define DEFAULT_FONT_PATH     DEFAULT_RESOURCE_ROOT "/fonts/STKAITI.TTF" /**< 默认字体路径 */
#define DEFAULT_IMAGE_PATH    DEFAULT_RESOURCE_ROOT "/images" /**< 默认图片路径 */
#define DEFAULT_CONFIG_PATH   DEFAULT_RESOURCE_ROOT "/config" /**< 默认配置路径 */

#define LCD_SYNC_INTERVAL_MS  16       /**< LCD同步间隔（毫秒） */

/**
 * @brief 初始化配置系统
 * @return 成功返回0
 */
int config_init(void);

/**
 * @brief 获取屏幕尺寸
 * @param width 输出屏幕宽度
 * @param height 输出屏幕高度
 */
void config_get_screen_size(int *width, int *height);

/**
 * @brief 获取触摸屏设备路径
 * @return 设备路径字符串
 */
const char* config_get_touch_device(void);

/**
 * @brief 获取字体文件路径
 * @return 字体路径字符串
 */
const char* config_get_font_path(void);

/**
 * @brief 获取资源根目录
 * @return 资源根目录字符串
 */
const char* config_get_resource_root(void);

/**
 * @brief 获取字体大小
 * @return 字体大小
 */
int config_get_font_size(void);

/**
 * @brief 设置屏幕尺寸
 * @param width 屏幕宽度
 * @param height 屏幕高度
 */
void config_set_screen_size(int width, int height);

/**
 * @brief 设置触摸屏设备路径
 * @param device 设备路径
 */
void config_set_touch_device(const char *device);

/**
 * @brief 设置字体文件路径
 * @param path 字体路径
 */
void config_set_font_path(const char *path);

/**
 * @brief 设置资源根目录
 * @param path 资源根目录路径
 */
void config_set_resource_root(const char *path);

/**
 * @brief 设置字体大小
 * @param size 字体大小
 */
void config_set_font_size(int size);

#ifdef __cplusplus
}
#endif

#endif