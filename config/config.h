/**
 * @file config.h
 * @brief 系统配置头文件
 *
 * 提供系统配置参数的获取和设置接口
 *
 * 设计概述：
 * - 使用宏定义默认配置值
 * - 提供getter和setter函数
 * - 支持运行时配置修改
 *
 * 使用方式：
 * - 初始化：config_init()（可选）
 * - 读取配置：config_get_*()
 * - 修改配置：config_set_*()
 *
 * 配置项：
 * - 屏幕参数（宽度、高度、色深）
 * - 触摸屏参数（设备路径）
 * - 字体参数（字体文件路径、字体大小）
 * - 资源路径（资源根目录）
 */

#ifndef __CONFIG_H__
#define __CONFIG_H__

/* 使用C链接规范，避免C++名字修饰
 * 使头文件可以被C和C++代码共同使用 */
#ifdef __cplusplus
extern "C" {
#endif

/* ============================================================
 * 默认配置值宏定义
 * 这些宏定义系统启动时的默认配置
 * 可以通过config_set_*函数在运行时修改
 * ============================================================ */

/**
 * @name 屏幕配置
 * @{
 */

/** 默认屏幕宽度（像素）
 * 480像素是常见的小尺寸TFT屏幕分辨率
 * 如3.5寸、4.3寸、5寸TFT屏常用此分辨率 */
#define DEFAULT_SCREEN_WIDTH  480

/** 默认屏幕高度（像素）
 * 272像素与480宽度配合
 * 形成16:9的宽屏比例（近似） */
#define DEFAULT_SCREEN_HEIGHT 272

/** 默认色彩深度（位/像素）
 * 32位色深使用ARGB格式
 * - A(Alpha)：透明度，8位
 * - R(Red)：红色，8位
 * - G(Green)：绿色，8位
 * - B(Blue)：蓝色，8位
 * 总共1677万色（2^24） */
#define DEFAULT_BPP           32

/** @} */

/**
 * @name 触摸屏配置
 * @{
 */

/** 默认触摸屏设备文件路径
 * Linux输入子系统的设备节点
 * event2是触摸屏对应的设备文件
 * 可能因内核配置不同而变化（如event0、event1等）
 * 需要通过udev规则或实际测试确定正确设备 */
#define DEFAULT_TOUCH_DEVICE  "/dev/input/event2"

/** 默认触摸原始值最小值
 * 触摸屏ADC的原始读数下限
 * 用于坐标映射计算
 * 有些触摸屏此值为0 */
#define DEFAULT_TOUCH_MIN_RAW 0

/** 默认触摸原始值最大值
 * 触摸屏ADC的原始读数上限
 * 常见值为4095（12位ADC）
 * 用于坐标映射计算
 * 实际值取决于触摸屏硬件规格 */
#define DEFAULT_TOUCH_MAX_RAW 4095

/** @} */

/**
 * @name 字体和资源配置
 * @{
 */

/** 默认字体大小（像素）
 * 用于FreeType渲染
 * 24像素是中等大小的字体
 * 适合车载显示屏的观看距离 */
#define DEFAULT_FONT_SIZE     24

/** 默认资源根目录
 * 所有资源文件（图片、字体、配置）的父目录
 * 通常指向U盘挂载点
 * /mnt/udisk是嵌入式设备常见的U盘挂载点 */
#define DEFAULT_RESOURCE_ROOT "/mnt/udisk"

/** 默认字体文件路径
 * 使用楷体字体文件
 * STKAITI.TTF是中文楷体字体
 * 支持显示中文、英文等文字
 * 路径是相对于资源根目录的 */
#define DEFAULT_FONT_PATH     DEFAULT_RESOURCE_ROOT "/fonts/STKAITI.TTF"

/** 默认图片资源目录
 * 存放UI使用的图片资源
 * 路径是相对于资源根目录的 */
#define DEFAULT_IMAGE_PATH    DEFAULT_RESOURCE_ROOT "/images"

/** 默认配置文件目录
 * 存放系统配置文件
 * 路径是相对于资源根目录的 */
#define DEFAULT_CONFIG_PATH   DEFAULT_RESOURCE_ROOT "/config"

/** @} */

/**
 * @name 显示配置
 * @{
 */

/** LCD同步间隔（毫秒）
 * 用于控制屏幕刷新频率
 * 16ms ≈ 62.5fps（帧每秒）
 * 实际帧率会因处理时间略低
 *
 * 帧率计算：
 * - 1000ms / 16ms = 62.5fps（理论值）
 * - 考虑处理延迟后约60fps
 *
 * 此宏目前未在代码中使用
 * 保留作为参考 */
#define LCD_SYNC_INTERVAL_MS  16

/** @} */

/* ============================================================
 * 配置系统初始化函数
 * ============================================================ */

/**
 * @brief 初始化配置系统
 *
 * 执行配置模块的初始化
 * 目前实现为空，但保留接口以便将来扩展
 *
 * 未来可能的初始化内容：
 * - 从持久化存储（文件/Flash）加载配置
 * - 检测硬件自动识别参数
 * - 验证配置完整性
 *
 * @return 成功返回0
 */
int config_init(void);

/* ============================================================
 * 配置查询函数（getter）
 * ============================================================ */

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
void config_get_screen_size(int *width, int *height);

/**
 * @brief 获取触摸屏设备路径
 *
 * 返回触摸屏设备文件的路径
 *
 * @return 触摸屏设备路径字符串
 *         - 返回指针指向内部字符串，不要修改
 *         - 不要释放返回值
 */
const char* config_get_touch_device(void);

/**
 * @brief 获取字体文件路径
 *
 * 返回TTF(TrueType Font)字体文件的完整路径
 *
 * @return 字体文件路径字符串
 */
const char* config_get_font_path(void);

/**
 * @brief 获取资源根目录
 *
 * 返回资源文件（图片、字体、配置等）的根目录
 *
 * @return 资源根目录路径字符串
 */
const char* config_get_resource_root(void);

/**
 * @brief 获取字体大小
 *
 * 返回用于FreeType渲染的字体大小
 *
 * @return 字体大小（像素）
 */
int config_get_font_size(void);

/* ============================================================
 * 配置修改函数（setter）
 * ============================================================ */

/**
 * @brief 设置屏幕尺寸
 *
 * 修改全局配置中的屏幕宽高
 *
 * 使用场景：
 * - 从LCD驱动获取实际尺寸后更新配置
 * - 运行时动态调整屏幕分辨率
 *
 * @param width 新的屏幕宽度（像素）
 * @param height 新的屏幕高度（像素）
 */
void config_set_screen_size(int width, int height);

/**
 * @brief 设置触摸屏设备路径
 *
 * 修改触摸屏设备文件路径
 *
 * @param device 新的设备路径
 *               - 应为有效的Linux设备文件路径
 *               - 例如："/dev/input/event2"
 */
void config_set_touch_device(const char *device);

/**
 * @brief 设置字体文件路径
 *
 * 修改TTF字体文件的路径
 *
 * @param path 新的字体文件路径
 *             - 应为有效的TrueType字体文件
 *             - 例如："/mnt/udisk/fonts/STKAITI.TTF"
 */
void config_set_font_path(const char *path);

/**
 * @brief 设置资源根目录
 *
 * 修改资源文件的根目录路径
 *
 * @param path 新的资源根目录路径
 *             - 应为存在的目录路径
 *             - 例如："/mnt/udisk"
 */
void config_set_resource_root(const char *path);

/**
 * @brief 设置字体大小
 *
 * 修改用于FreeType渲染的字体大小
 *
 * @param size 新的字体大小（像素）
 *             - 建议值范围：8-72
 *             - 太大可能导致文字溢出
 *             - 太小可能看不清
 */
void config_set_font_size(int size);

#ifdef __cplusplus
}
#endif

#endif
