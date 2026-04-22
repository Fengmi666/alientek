/**
 * @file ui_layout.h
 * @brief 坐标计算辅助
 *
 * 提供居中对齐、网格对齐等坐标计算辅助函数
 *
 * 这些辅助函数用于简化UI布局计算
 * 避免在各个屏幕代码中重复计算位置
 *
 * 功能分类：
 * - 居中计算：子元素在父容器中的居中位置
 * - 网格布局：网格排列元素的位置计算
 * - 矩形操作：矩形碰撞检测和构造
 */

#ifndef __UI_LAYOUT_H__
#define __UI_LAYOUT_H__

#include <stdint.h>
#include <stdbool.h>

/**
 * @brief 二维坐标点结构体
 *
 * 用于表示屏幕上的一个点
 */
typedef struct {
    uint32_t x;    /**< X坐标 */
    uint32_t y;    /**< Y坐标 */
} UIPoint;

/**
 * @brief 二维尺寸结构体
 *
 * 用于表示宽度和高度
 */
typedef struct {
    uint32_t width;   /**< 宽度 */
    uint32_t height;  /**< 高度 */
} UISize;

/**
 * @brief 矩形区域结构体
 *
 * 用于表示屏幕上的一个矩形区域
 * 使用有符号整数以支持负坐标
 */
typedef struct {
    int32_t x;       /**< 左上角X坐标 */
    int32_t y;       /**< 左上角Y坐标 */
    int32_t width;   /**< 矩形宽度 */
    int32_t height;  /**< 矩形高度 */
} UIRect;

/**
 * @brief 计算水平居中X坐标
 *
 * 计算子元素在父容器中水平居中时的X坐标
 *
 * @param parent_width 父容器宽度
 * @param child_width 子元素宽度
 * @return 居中后的X坐标
 */
uint32_t ui_layout_center_x(uint32_t parent_width, uint32_t child_width);

/**
 * @brief 计算垂直居中Y坐标
 *
 * 计算子元素在父容器中垂直居中时的Y坐标
 *
 * @param parent_height 父容器高度
 * @param child_height 子元素高度
 * @return 居中后的Y坐标
 */
uint32_t ui_layout_center_y(uint32_t parent_height, uint32_t child_height);

/**
 * @brief 计算在父容器中居中的坐标点
 *
 * 同时计算水平和垂直居中的位置
 *
 * @param parent_width 父容器宽度
 * @param parent_height 父容器高度
 * @param child_width 子元素宽度
 * @param child_height 子元素高度
 * @return 居中后的坐标点
 */
UIPoint ui_layout_center_in_parent(uint32_t parent_width, uint32_t parent_height,
                                   uint32_t child_width, uint32_t child_height);

/**
 * @brief 计算网格布局中指定项的X坐标
 *
 * 假设元素从左到右排列
 *
 * @param start_x 起始X坐标
 * @param item_width 单个元素宽度
 * @param spacing 元素间距
 * @param index 元素索引（从0开始）
 * @return 该元素的X坐标
 */
uint32_t ui_layout_grid_x(uint32_t start_x, uint32_t item_width, uint32_t spacing, uint32_t index);

/**
 * @brief 计算网格布局中指定项的Y坐标
 *
 * 假设元素从上到下排列
 *
 * @param start_y 起始Y坐标
 * @param item_height 单个元素高度
 * @param spacing 元素间距
 * @param index 元素索引（从0开始）
 * @return 该元素的Y坐标
 */
uint32_t ui_layout_grid_y(uint32_t start_y, uint32_t item_height, uint32_t spacing, uint32_t index);

/**
 * @brief 计算网格布局中指定项的坐标
 *
 * 支持多列网格布局
 *
 * @param start_x 起始X坐标
 * @param start_y 起始Y坐标
 * @param item_width 单个元素宽度
 * @param item_height 单个元素高度
 * @param spacing_x 列间距
 * @param spacing_y 行间距
 * @param cols 列数
 * @param index 元素索引（从0开始）
 * @return 该元素的坐标点
 */
UIPoint ui_layout_grid_position(uint32_t start_x, uint32_t start_y,
                                uint32_t item_width, uint32_t item_height,
                                uint32_t spacing_x, uint32_t spacing_y,
                                uint32_t cols, uint32_t index);

/**
 * @brief 计算文本占据的尺寸
 *
 * 根据文本长度和字符尺寸计算占据区域
 *
 * @param text 文本内容
 * @param char_width 单个字符宽度
 * @param char_height 单个字符高度
 * @return 文本占据的尺寸
 */
UISize ui_layout_fit_text(const char* text, uint32_t char_width, uint32_t char_height);

/**
 * @brief 检测点是否在矩形内
 *
 * @param rect 矩形区域
 * @param x 待检测X坐标
 * @param y 待检测Y坐标
 * @return true表示点在矩形内
 */
bool ui_layout_rect_contains(UIRect rect, int32_t x, int32_t y);

/**
 * @brief 构造矩形结构体
 *
 * @param x 左上角X坐标
 * @param y 左上角Y坐标
 * @param width 矩形宽度
 * @param height 矩形高度
 * @return 构造的矩形结构体
 */
UIRect ui_layout_rect_make(int32_t x, int32_t y, int32_t width, int32_t height);

#endif
