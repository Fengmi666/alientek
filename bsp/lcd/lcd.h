/**
 * @file lcd.h
 * @brief LCD显示驱动头文件
 *
 * 提供LCD屏幕的初始化、绘制和FreeType字体渲染功能
 */

#ifndef __LCD_H__
#define __LCD_H__

#include <stdint.h>
#include <wchar.h>
#include <ft2build.h>
#include FT_FREETYPE_H

#define COLOR_RED       0x00FF0000
#define COLOR_GREEN     0x0000FF00
#define COLOR_BLUE      0x000000FF
#define COLOR_WHITE     0x00FFFFFF
#define COLOR_BLACK     0x00000000
#define COLOR_YELLOW    0x00FFFF00
#define COLOR_CYAN      0x0000FFFF
#define COLOR_MAGENTA   0x00FF00FF

/**
 * @brief LCD参数结构体
 */
typedef struct {
    int width;         /**< 屏幕宽度（像素） */
    int height;        /**< 屏幕高度（像素） */
    int bpp;           /**< 每像素位数 */
    int line_length;   /**< 每行字节数 */
} LCD_Params;

/**
 * @brief 初始化LCD设备
 * @return 成功返回0，失败返回-1
 */
int lcd_init(void);

/**
 * @brief 清理LCD资源
 */
void lcd_cleanup(void);

/**
 * @brief 获取LCD参数
 * @return LCD参数结构体
 */
LCD_Params lcd_get_params(void);

/**
 * @brief 清屏
 * @param color 填充颜色
 */
void lcd_clear(uint32_t color);

/**
 * @brief 画点
 * @param x X坐标
 * @param y Y坐标
 * @param color 颜色
 */
void lcd_draw_point(uint32_t x, uint32_t y, uint32_t color);

/**
 * @brief 画水平线
 * @param x 起始X坐标
 * @param y Y坐标
 * @param length 长度
 * @param color 颜色
 */
void lcd_draw_hline(uint32_t x, uint32_t y, uint32_t length, uint32_t color);

/**
 * @brief 画垂直线
 * @param x X坐标
 * @param y 起始Y坐标
 * @param length 长度
 * @param color 颜色
 */
void lcd_draw_vline(uint32_t x, uint32_t y, uint32_t length, uint32_t color);

/**
 * @brief 画矩形边框
 * @param x1 左上角X坐标
 * @param y1 左上角Y坐标
 * @param x2 右下角X坐标
 * @param y2 右下角Y坐标
 * @param color 颜色
 */
void lcd_draw_rect(uint32_t x1, uint32_t y1, uint32_t x2, uint32_t y2, uint32_t color);

/**
 * @brief 填充矩形区域
 * @param x1 左上角X坐标
 * @param y1 左上角Y坐标
 * @param x2 右下角X坐标
 * @param y2 右下角Y坐标
 * @param color 填充颜色
 */
void lcd_fill(uint32_t x1, uint32_t y1, uint32_t x2, uint32_t y2, uint32_t color);

/**
 * @brief 绘制ASCII字符
 * @param x X坐标
 * @param y Y坐标
 * @param c 字符
 * @param color 颜色
 */
void lcd_draw_char(uint32_t x, uint32_t y, char c, uint32_t color);

/**
 * @brief 绘制ASCII字符串
 * @param x X坐标
 * @param y Y坐标
 * @param str 字符串
 * @param color 颜色
 */
void lcd_draw_string(uint32_t x, uint32_t y, const char *str, uint32_t color);

/**
 * @brief 绘制宽字符字符串
 * @param x X坐标
 * @param y Y坐标
 * @param str 宽字符串
 * @param color 颜色
 */
void lcd_draw_string_w(uint32_t x, uint32_t y, const wchar_t *str, uint32_t color);

/**
 * @brief 初始化FreeType字体引擎
 * @param font_path 字体文件路径
 * @param font_size 字体大小
 * @return 成功返回0，失败返回-1
 */
int lcd_freetype_init(const char *font_path, uint32_t font_size);

/**
 * @brief 设置FreeType字体大小
 * @param font_size 字体大小
 */
void lcd_freetype_set_size(uint32_t font_size);

/**
 * @brief 使用FreeType绘制中文字符串
 * @param x X坐标
 * @param y Y坐标
 * @param str 字符串（支持中文）
 * @param color 颜色
 */
void lcd_draw_string_cn(uint32_t x, uint32_t y, const char *str, uint32_t color);

/**
 * @brief 绘制BMP图片
 * @param bmp_path BMP文件路径
 * @param start_x 起始X坐标
 * @param start_y 起始Y坐标
 * @return 成功返回0，失败返回-1
 */
int lcd_draw_bmp(const char *bmp_path, uint32_t start_x, uint32_t start_y);

/**
 * @brief 同步帧缓冲到屏幕
 *
 * 将后缓冲区的内容复制到显示缓冲区，使更改可见
 */
void lcd_sync(void);

#endif