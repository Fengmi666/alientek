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
 *
 * 定义系统中使用的资源类型分类
 * 用于资源管理器的路径查询和资源分类
 */
typedef enum {
    RES_TYPE_IMAGE, /**< 图片资源：如BMP、JPG、PNG等图像文件 */
    RES_TYPE_FONT,  /**< 字体资源：如TTF、OTF等字体文件 */
    RES_TYPE_CONFIG, /**< 配置文件：如JSON、XML、TXT等配置数据 */
    RES_TYPE_OTHER  /**< 其他资源：不属于以上类型的其他资源 */
} ResourceType;

/**
 * @brief 初始化资源管理器
 *
 * 设置资源根目录，并初始化各类资源的路径
 *
 * @param root_path 资源根目录路径，NULL使用默认值"/mnt/udisk"
 * @return 成功返回0
 *
 * 初始化效果：
 * - 设置资源根目录
 * - 根据根目录自动计算子目录路径：
 *   - 图片目录：root_path + "/images"
 *   - 字体目录：root_path + "/fonts"
 *   - 配置目录：root_path + "/config"
 *
 * 调用时机：
 * - 程序启动时
 * - 需要更改资源位置时
 */
int resource_manager_init(const char *root_path);

/**
 * @brief 获取指定类型的资源路径
 *
 * 根据资源类型返回对应的目录路径
 *
 * @param type 资源类型（ResourceType枚举值）
 * @return 资源路径字符串（以'\0'结尾的字符串）
 *
 * 返回值说明：
 * - RES_TYPE_IMAGE：返回图片目录路径
 * - RES_TYPE_FONT：返回字体目录路径
 * - RES_TYPE_CONFIG：返回配置目录路径
 * - RES_TYPE_OTHER：返回资源根目录路径
 *
 * 使用示例：
 * @code
 * const char* img_path = resource_manager_get_path(RES_TYPE_IMAGE);
 * lcd_draw_bmp(img_path, 0, 0);  // 加载图片
 * @endcode
 */
const char* resource_manager_get_path(ResourceType type);

/**
 * @brief 设置资源根目录
 *
 * 动态更改资源根目录，并更新所有子目录路径
 *
 * @param root_path 新的资源根目录路径
 *
 * 注意事项：
 * - 会同步更新所有子目录路径
 * - 如果传入NULL，不做任何修改
 *
 * 使用场景：
 * - 支持可插拔存储介质
 * - 运行时更改资源位置
 */
void resource_manager_set_root(const char *root_path);

#endif
