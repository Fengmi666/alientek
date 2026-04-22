/**
 * @file lcd.h
 * @brief LCD显示驱动头文件
 *
 * 提供LCD屏幕的初始化、绘制和FreeType字体渲染功能
 *
 * 功能概述：
 * 1. 帧缓冲设备访问
 * 2. 基础2D绘图（点、线、矩形）
 * 3. 字符和字符串绘制
 * 4. BMP图片加载
 * 5. FreeType矢量字体渲染
 *
 * 颜色格式：
 * - 使用ARGB格式（0x00RRGGBB）
 * - 最高字节00是Alpha通道（保留）
 * - 其他三个字节分别是红、绿、蓝分量
 *
 * 坐标系：
 * - 原点(0,0)在屏幕左上角
 * - X轴向右增加
 * - Y轴向下增加
 */

#ifndef __LCD_H__
#define __LCD_H__

/* 引入标准整数类型
 * uint8_t, uint16_t, uint32_t等 */
#include <stdint.h>

/* 宽字符类型，用于Unicode字符 */
#include <wchar.h>

/* FreeType2字体引擎头文件
 * FT_FREETYPE_H是FreeType库的主头文件 */
#include <ft2build.h>
#include FT_FREETYPE_H

/* ============================================================
 * 颜色定义
 *
 * 使用ARGB格式：0x00RRGGBB
 * 最高字节00是Alpha通道（保留未用）
 * ============================================================ */

/** 红色 - R=255, G=0, B=0 */
#define COLOR_RED       0x00FF0000

/** 绿色 - R=0, G=255, B=0 */
#define COLOR_GREEN     0x0000FF00

/** 蓝色 - R=0, G=0, B=255 */
#define COLOR_BLUE      0x000000FF

/** 白色 - R=255, G=255, B=255 */
#define COLOR_WHITE     0x00FFFFFF

/** 黑色 - R=0, G=0, B=0 */
#define COLOR_BLACK     0x00000000

/** 黄色 - R=255, G=255, B=0 */
#define COLOR_YELLOW    0x00FFFF00

/** 青色 - R=0, G=255, B=255 */
#define COLOR_CYAN      0x0000FFFF

/** 洋红色 - R=255, G=0, B=255 */
#define COLOR_MAGENTA   0x00FF00FF

/* ============================================================
 * LCD参数结构体
 *
 * 存储LCD屏幕的基本信息
 * 在lcd_init时填充
 * ============================================================ */

/**
 * @brief LCD参数结构体
 *
 * 存储LCD屏幕的基本配置信息
 * 在lcd_init成功后填充
 */
typedef struct {
    /** 屏幕宽度（像素）
     *  - 水平方向的像素数量
     *  - 通常为480 */
    int width;

    /** 屏幕高度（像素）
     *  - 垂直方向的像素数量
     *  - 通常为272 */
    int height;

    /** 每像素位数（Bits Per Pixel）
     *  - 典型值为32（ARGB格式）
     *  - 决定每个像素用多少位表示 */
    int bpp;

    /** 每行字节数（Bytes Per Line）
     *  - 水平一行占用的字节数
     *  - 通常为 width * (bpp/8)
     *  - 可能因为对齐而大于 width * (bpp/8) */
    int line_length;
} LCD_Params;

/* ============================================================
 * 设备初始化和清理函数
 * ============================================================ */

/**
 * @brief 初始化LCD设备
 *
 * 完成帧缓冲设备的初始化：
 * 1. 打开/dev/fb0帧缓冲设备
 * 2. 获取屏幕参数（宽、高、色深等）
 * 3. 分配后缓冲区（用于双缓冲）
 * 4. 映射屏幕内存到进程地址空间
 *
 * @return 成功返回0，失败返回-1
 *
 * 失败原因：
 * - /dev/fb0设备不存在或无权限访问
 * - ioctl获取屏幕信息失败
 * - 内存分配失败
 */
int lcd_init(void);

/**
 * @brief 清理LCD资源
 *
 * 释放初始化时分配的资源：
 * 1. 解除内存映射
 * 2. 释放后缓冲区
 * 3. 关闭帧缓冲设备文件描述符
 *
 * 应该在程序退出前调用
 */
void lcd_cleanup(void);

/**
 * @brief 获取LCD参数
 *
 * 返回当前LCD的配置参数
 *
 * @return LCD_Params结构体，包含屏幕宽高等信息
 *
 * 注意：
 * - 在lcd_init之前调用可能返回零值
 * - 返回的是副本，不是引用
 */
LCD_Params lcd_get_params(void);

/* ============================================================
 * 基础绘图函数
 * ============================================================ */

/**
 * @brief 清屏
 *
 * 使用指定颜色填充整个屏幕
 *
 * @param color 填充颜色（ARGB格式）
 *
 * 注意：
 * - 只写入后缓冲区，不影响屏幕显示
 * - 需要调用lcd_sync才能看到效果
 */
void lcd_clear(uint32_t color);

/**
 * @brief 画点
 *
 * 在指定位置绘制一个像素
 *
 * @param x X坐标
 * @param y Y坐标
 * @param color 颜色（ARGB格式）
 *
 * 注意：
 * - 坐标超出屏幕范围时会被忽略
 * - 只写入后缓冲区
 */
void lcd_draw_point(uint32_t x, uint32_t y, uint32_t color);

/**
 * @brief 画水平线
 *
 * @param x 起始X坐标
 * @param y Y坐标（线上所有点的Y坐标）
 * @param length 线的长度（像素数）
 * @param color 颜色（ARGB格式）
 *
 * 注意：
 * - 从(x, y)到(x+length-1, y)
 * - 超出屏幕范围的部分被忽略
 */
void lcd_draw_hline(uint32_t x, uint32_t y, uint32_t length, uint32_t color);

/**
 * @brief 画垂直线
 *
 * @param x X坐标（线上所有点的X坐标）
 * @param y 起始Y坐标
 * @param length 线的长度（像素数）
 * @param color 颜色（ARGB格式）
 *
 * 注意：
 * - 从(x, y)到(x, y+length-1)
 * - 超出屏幕范围的部分被忽略
 */
void lcd_draw_vline(uint32_t x, uint32_t y, uint32_t length, uint32_t color);

/**
 * @brief 画矩形边框
 *
 * 绘制一个矩形的外边框（不填充内部）
 *
 * @param x1 左上角X坐标
 * @param y1 左上角Y坐标
 * @param x2 右下角X坐标
 * @param y2 右下角Y坐标
 * @param color 边框颜色（ARGB格式）
 *
 * 绘制四条边：
 * - 顶部边：y=y1
 * - 底部边：y=y2
 * - 左边：x=x1
 * - 右边：x=x2
 */
void lcd_draw_rect(uint32_t x1, uint32_t y1, uint32_t x2, uint32_t y2, uint32_t color);

/**
 * @brief 填充矩形区域
 *
 * 填充一个实心矩形（包括内部）
 *
 * @param x1 左上角X坐标
 * @param y1 左上角Y坐标
 * @param x2 右下角X坐标
 * @param y2 右下角Y坐标
 * @param color 填充颜色（ARGB格式）
 *
 * 填充范围：
 * - X: [x1, x2]
 * - Y: [y1, y2]
 * 注意：右下角坐标是闭区间，会填充到(x2, y2)
 */
void lcd_fill(uint32_t x1, uint32_t y1, uint32_t x2, uint32_t y2, uint32_t color);

/* ============================================================
 * 字符绘制函数
 * ============================================================ */

/**
 * @brief 绘制ASCII字符
 *
 * 使用内置点阵绘制单个ASCII字符
 * 支持字符范围：ASCII 32-126（可打印字符）
 *
 * @param x X坐标（左上角）
 * @param y Y坐标（左上角）
 * @param c 要绘制的字符
 * @param color 字符颜色（ARGB格式）
 *
 * 字符尺寸：
 * - 宽度：8像素
 * - 高度：12像素
 */
void lcd_draw_char(uint32_t x, uint32_t y, char c, uint32_t color);

/**
 * @brief 绘制ASCII字符串
 *
 * 使用内置点阵绘制ASCII字符串
 *
 * @param x 起始X坐标
 * @param y 起始Y坐标
 * @param str 要绘制的字符串（以'\0'结尾）
 * @param color 文字颜色（ARGB格式）
 *
 * 注意：
 * - 字符逐个绘制，每个字符宽8像素
 * - 不支持中文
 * - 超出屏幕宽度时可能显示不完整
 */
void lcd_draw_string(uint32_t x, uint32_t y, const char *str, uint32_t color);

/**
 * @brief 绘制宽字符字符串
 *
 * 使用内置点阵绘制宽字符字符串
 *
 * @param x 起始X坐标
 * @param y 起始Y坐标
 * @param str 宽字符串（wchar_t数组）
 * @param color 文字颜色
 */
void lcd_draw_string_w(uint32_t x, uint32_t y, const wchar_t *str, uint32_t color);

/* ============================================================
 * FreeType字体引擎
 * ============================================================ */

/**
 * @brief 初始化FreeType字体引擎
 *
 * 初始化FreeType库并加载字体文件
 * 之后可以使用lcd_draw_string_cn绘制中文
 *
 * @param font_path 字体文件路径（TTF格式）
 * @param font_size 字体大小（像素高度）
 * @return 成功返回0，失败返回-1
 *
 * 失败原因：
 * - 字体文件不存在或无法打开
 * - FreeType库初始化失败
 * - 字体格式不支持
 */
int lcd_freetype_init(const char *font_path, uint32_t font_size);

/**
 * @brief 设置FreeType字体大小
 *
 * 动态修改字体大小
 *
 * @param font_size 新的字体大小（像素高度）
 *
 * 注意：
 * - 必须在lcd_freetype_init之后调用
 * - 影响后续所有lcd_draw_string_cn调用
 */
void lcd_freetype_set_size(uint32_t font_size);

/**
 * @brief 使用FreeType绘制中文字符串
 *
 * 通过FreeType渲染并绘制中文字符串
 * 支持UTF-8编码的混合中英文
 *
 * @param x 起始X坐标
 * @param y 起始Y坐标（左下角）
 * @param str 字符串（UTF-8编码，支持中文）
 * @param color 文字颜色（ARGB格式）
 *
 * 字符编码支持：
 * - ASCII字符（0x00-0x7F）：单字节
 * - 拉丁字符（0x80-0xBF）：多字节UTF-8
 * - 中文字符：3字节UTF-8
 *
 * 注意：
 * - 必须在lcd_freetype_init之后调用
 * - y坐标是字符的左下角，不是左上角
 */
void lcd_draw_string_cn(uint32_t x, uint32_t y, const char *str, uint32_t color);

/* ============================================================
 * 图片加载
 * ============================================================ */

/**
 * @brief 绘制BMP图片
 *
 * 加载并显示BMP位图文件
 * 支持24位和32位BMP格式
 *
 * @param bmp_path BMP文件路径
 * @param start_x 起始X坐标（图片左上角）
 * @param start_y 起始Y坐标（图片左上角）
 * @return 成功返回0，失败返回-1
 *
 * 支持的格式：
 * - 24位BMP（不压缩）
 * - 32位BMP（不压缩或Bitfields压缩）
 *
 * 透明度处理：
 * - 32位BMP：Alpha<128的像素被跳过
 * - 24位BMP：不支持透明度，全部绘制
 */
int lcd_draw_bmp(const char *bmp_path, uint32_t start_x, uint32_t start_y);

/* ============================================================
 * 显示同步
 * ============================================================ */

/**
 * @brief 同步帧缓冲到屏幕
 *
 * 将后缓冲区(back_buffer)的内容复制到显示缓冲区
 * 调用后屏幕会显示最近的所有绘制操作
 *
 * 工作原理：
 * 1. 程序只写入back_buffer（后缓冲区）
 * 2. back_buffer与screen_base是两块独立的内存
 * 3. lcd_sync将back_buffer内容复制到screen_base
 * 4. screen_base直接映射到LCD显示内存
 *
 * 这就是双缓冲机制：
 * - 避免直接写入可见屏幕导致闪烁
 * - 先在后台画完，再一次性显示
 */
void lcd_sync(void);

void lcd_get_stats(int *count, int64_t *avg_us, int64_t *min_us, int64_t *max_us);

void lcd_reset_stats(void);

#endif
