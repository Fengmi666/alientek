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
 *
 * 保存资源文件的根目录
 * 所有资源文件都存放在此目录下
 *
 * 默认值："/mnt/udisk"
 *
 * 设计考虑：
 * - 使用固定长度字符数组，避免动态内存分配
 * - 可通过resource_manager_set_root动态修改
 */
static char g_resource_root[256] = "/mnt/udisk";

/**
 * @brief 图片资源目录路径
 *
 * 存储图片资源的完整目录路径
 * 由资源根目录 + "/images" 组成
 *
 * 示例："/mnt/udisk/images"
 */
static char g_image_path[256];

/**
 * @brief 字体资源目录路径
 *
 * 存储字体文件的完整目录路径
 * 由资源根目录 + "/fonts" 组成
 *
 * 示例："/mnt/udisk/fonts"
 */
static char g_font_path[256];

/**
 * @brief 配置文件目录路径
 *
 * 存储配置文件的完整目录路径
 * 由资源根目录 + "/config" 组成
 *
 * 示例："/mnt/udisk/config"
 */
static char g_config_path[256];

/**
 * @brief 初始化资源管理器
 *
 * 设置资源根目录，并初始化各类资源的路径
 *
 * @param root_path 资源根目录路径，NULL使用默认值"/mnt/udisk"
 * @return 成功返回0
 *
 * 初始化流程：
 * 1. 如果提供了根目录路径，复制到全局变量
 * 2. 确保字符串以'\0'结尾（安全处理）
 * 3. 使用snprintf构建各子目录路径
 *
 * snprintf安全考虑：
 * - 第二个参数指定缓冲区大小，防止溢出
 * - 自动添加'\0'结尾
 * - 如果字符串被截断，会返回截断后的长度（非负值）
 */
int resource_manager_init(const char *root_path)
{
    /* 第1步：处理根目录路径参数 */
    if (root_path != NULL) {
        /* 将根目录路径复制到全局变量 */
        strncpy(g_resource_root, root_path, sizeof(g_resource_root) - 1);
        /* 确保字符串以'\0'结尾，防止字符串处理函数越界 */
        g_resource_root[sizeof(g_resource_root) - 1] = '\0';
    }

    /* 第2步：构建图片资源目录路径 */
    /* 格式："资源根目录" + "/images" */
    /* %s表示字符串，sizeof(g_image_path)限制最大长度 */
    snprintf(g_image_path, sizeof(g_image_path), "%s/images", g_resource_root);

    /* 第3步：构建字体资源目录路径 */
    /* 格式："资源根目录" + "/fonts" */
    snprintf(g_font_path, sizeof(g_font_path), "%s/fonts", g_resource_root);

    /* 第4步：构建配置文件目录路径 */
    /* 格式："资源根目录" + "/config" */
    snprintf(g_config_path, sizeof(g_config_path), "%s/config", g_resource_root);

    /* 第5步：返回成功 */
    return 0;
}

/**
 * @brief 获取指定类型的资源路径
 *
 * 根据资源类型返回对应的目录路径
 *
 * @param type 资源类型（ResourceType枚举值）
 * @return 资源路径字符串
 *
 * 实现说明：
 * - 使用switch语句根据类型返回对应路径
 * - default分支返回根目录（作为兜底）
 *
 * 路径含义：
 * - RES_TYPE_IMAGE：存放图片资源（背景图、图标等）
 * - RES_TYPE_FONT：存放字体资源（TTF、OTF等）
 * - RES_TYPE_CONFIG：存放配置文件（参数设置等）
 * - RES_TYPE_OTHER/默认：返回根目录
 */
const char* resource_manager_get_path(ResourceType type)
{
    /* 根据类型返回对应路径 */
    switch (type) {
        case RES_TYPE_IMAGE:
            /* 返回图片目录 */
            return g_image_path;

        case RES_TYPE_FONT:
            /* 返回字体目录 */
            return g_font_path;

        case RES_TYPE_CONFIG:
            /* 返回配置目录 */
            return g_config_path;

        default:
            /* 其他类型或无效类型，返回根目录 */
            return g_resource_root;
    }
}

/**
 * @brief 设置资源根目录
 *
 * 动态更改资源根目录，并自动更新所有子目录路径
 *
 * @param root_path 新的资源根目录路径
 *
 * 实现说明：
 * 1. 检查参数有效性（非NULL）
 * 2. 更新根目录路径
 * 3. 重建所有子目录路径
 *
 * 使用场景：
 * - 支持SD卡、U盘等可插拔存储
 * - 测试时切换不同的资源目录
 * - 支持多语言或多主题资源
 *
 * 注意：
 * - 传入NULL不会做任何修改
 * - 会同时更新g_resource_root和各子目录
 */
void resource_manager_set_root(const char *root_path)
{
    /* 第1步：检查参数有效性 */
    if (root_path != NULL) {
        /* 第2步：更新根目录路径 */
        strncpy(g_resource_root, root_path, sizeof(g_resource_root) - 1);
        /* 确保字符串以'\0'结尾 */
        g_resource_root[sizeof(g_resource_root) - 1] = '\0';

        /* 第3步：重建图片目录路径 */
        snprintf(g_image_path, sizeof(g_image_path), "%s/images", g_resource_root);

        /* 第4步：重建字体目录路径 */
        snprintf(g_font_path, sizeof(g_font_path), "%s/fonts", g_resource_root);

        /* 第5步：重建配置目录路径 */
        snprintf(g_config_path, sizeof(g_config_path), "%s/config", g_resource_root);
    }
}
