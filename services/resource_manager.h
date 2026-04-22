/**
 * @file resource_manager.h
 * @brief 资源管理器头文件
 *
 * 提供资源路径的管理和访问接口
 */

#ifndef __RESOURCE_MANAGER_H__
#define __RESOURCE_MANAGER_H__

/**
 * @brief 资源类型枚举
 */
typedef enum {
    RES_TYPE_IMAGE, /**< 图片资源 */
    RES_TYPE_FONT,  /**< 字体资源 */
    RES_TYPE_CONFIG, /**< 配置文件 */
    RES_TYPE_OTHER  /**< 其他资源 */
} ResourceType;

/**
 * @brief 初始化资源管理器
 * @param root_path 资源根目录路径
 * @return 成功返回0
 */
int resource_manager_init(const char *root_path);

/**
 * @brief 获取指定类型的资源路径
 * @param type 资源类型
 * @return 资源路径字符串
 */
const char* resource_manager_get_path(ResourceType type);

/**
 * @brief 设置资源根目录
 * @param root_path 资源根目录路径
 */
void resource_manager_set_root(const char *root_path);

#endif