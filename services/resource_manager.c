/**
 * @file resource_manager.c
 * @brief 资源管理器实现
 *
 * 实现资源路径的管理和访问
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "resource_manager.h"

/**
 * @brief 资源根目录路径
 */
static char g_resource_root[256] = "/mnt/udisk";

/**
 * @brief 图片资源目录路径
 */
static char g_image_path[256];

/**
 * @brief 字体资源目录路径
 */
static char g_font_path[256];

/**
 * @brief 配置文件目录路径
 */
static char g_config_path[256];

/**
 * @brief 初始化资源管理器
 * @param root_path 资源根目录路径，NULL使用默认值/mnt/udisk
 * @return 成功返回0
 */
int resource_manager_init(const char *root_path)
{
    if (root_path != NULL) {
        strncpy(g_resource_root, root_path, sizeof(g_resource_root) - 1);
        g_resource_root[sizeof(g_resource_root) - 1] = '\0';
    }

    snprintf(g_image_path, sizeof(g_image_path), "%s/images", g_resource_root);
    snprintf(g_font_path, sizeof(g_font_path), "%s/fonts", g_resource_root);
    snprintf(g_config_path, sizeof(g_config_path), "%s/config", g_resource_root);

    return 0;
}

/**
 * @brief 获取指定类型的资源路径
 * @param type 资源类型
 * @return 资源路径字符串
 */
const char* resource_manager_get_path(ResourceType type)
{
    switch (type) {
        case RES_TYPE_IMAGE:
            return g_image_path;
        case RES_TYPE_FONT:
            return g_font_path;
        case RES_TYPE_CONFIG:
            return g_config_path;
        default:
            return g_resource_root;
    }
}

/**
 * @brief 设置资源根目录
 * @param root_path 资源根目录路径
 */
void resource_manager_set_root(const char *root_path)
{
    if (root_path != NULL) {
        strncpy(g_resource_root, root_path, sizeof(g_resource_root) - 1);
        g_resource_root[sizeof(g_resource_root) - 1] = '\0';
        snprintf(g_image_path, sizeof(g_image_path), "%s/images", g_resource_root);
        snprintf(g_font_path, sizeof(g_font_path), "%s/fonts", g_resource_root);
        snprintf(g_config_path, sizeof(g_config_path), "%s/config", g_resource_root);
    }
}