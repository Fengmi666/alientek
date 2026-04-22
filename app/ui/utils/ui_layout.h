/**
 * @file ui_layout.h
 * @brief 坐标计算辅助
 *
 * 提供居中对齐、网格对齐等坐标计算辅助函数
 */

#ifndef __UI_LAYOUT_H__
#define __UI_LAYOUT_H__

#include <stdint.h>
#include <stdbool.h>

typedef struct {
    uint32_t x;
    uint32_t y;
} UIPoint;

typedef struct {
    uint32_t width;
    uint32_t height;
} UISize;

typedef struct {
    int32_t x;
    int32_t y;
    int32_t width;
    int32_t height;
} UIRect;

uint32_t ui_layout_center_x(uint32_t parent_width, uint32_t child_width);
uint32_t ui_layout_center_y(uint32_t parent_height, uint32_t child_height);
UIPoint ui_layout_center_in_parent(uint32_t parent_width, uint32_t parent_height,
                                   uint32_t child_width, uint32_t child_height);
uint32_t ui_layout_grid_x(uint32_t start_x, uint32_t item_width, uint32_t spacing, uint32_t index);
uint32_t ui_layout_grid_y(uint32_t start_y, uint32_t item_height, uint32_t spacing, uint32_t index);
UIPoint ui_layout_grid_position(uint32_t start_x, uint32_t start_y,
                                uint32_t item_width, uint32_t item_height,
                                uint32_t spacing_x, uint32_t spacing_y,
                                uint32_t cols, uint32_t index);
UISize ui_layout_fit_text(const char* text, uint32_t char_width, uint32_t char_height);
bool ui_layout_rect_contains(UIRect rect, int32_t x, int32_t y);
UIRect ui_layout_rect_make(int32_t x, int32_t y, int32_t width, int32_t height);

#endif