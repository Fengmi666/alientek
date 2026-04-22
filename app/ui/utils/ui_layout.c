/**
 * @file ui_layout.c
 * @brief 坐标计算辅助实现
 */

#include <string.h>
#include "ui_layout.h"

uint32_t ui_layout_center_x(uint32_t parent_width, uint32_t child_width)
{
    if (parent_width <= child_width) {
        return 0;
    }
    return (parent_width - child_width) / 2;
}

uint32_t ui_layout_center_y(uint32_t parent_height, uint32_t child_height)
{
    if (parent_height <= child_height) {
        return 0;
    }
    return (parent_height - child_height) / 2;
}

UIPoint ui_layout_center_in_parent(uint32_t parent_width, uint32_t parent_height,
                                   uint32_t child_width, uint32_t child_height)
{
    UIPoint pt;
    pt.x = ui_layout_center_x(parent_width, child_width);
    pt.y = ui_layout_center_y(parent_height, child_height);
    return pt;
}

uint32_t ui_layout_grid_x(uint32_t start_x, uint32_t item_width, uint32_t spacing, uint32_t index)
{
    return start_x + index * (item_width + spacing);
}

uint32_t ui_layout_grid_y(uint32_t start_y, uint32_t item_height, uint32_t spacing, uint32_t index)
{
    return start_y + index * (item_height + spacing);
}

UIPoint ui_layout_grid_position(uint32_t start_x, uint32_t start_y,
                                uint32_t item_width, uint32_t item_height,
                                uint32_t spacing_x, uint32_t spacing_y,
                                uint32_t cols, uint32_t index)
{
    UIPoint pt;
    pt.x = start_x + (index % cols) * (item_width + spacing_x);
    pt.y = start_y + (index / cols) * (item_height + spacing_y);
    return pt;
}

UISize ui_layout_fit_text(const char* text, uint32_t char_width, uint32_t char_height)
{
    UISize sz;
    sz.width = 0;
    sz.height = char_height;

    if (!text) {
        return sz;
    }

    uint32_t len = 0;
    while (text[len] && len < 128) {
        len++;
    }

    sz.width = len * char_width;
    return sz;
}

bool ui_layout_rect_contains(UIRect rect, int32_t x, int32_t y)
{
    return (x >= rect.x && x <= rect.x + rect.width &&
            y >= rect.y && y <= rect.y + rect.height);
}

UIRect ui_layout_rect_make(int32_t x, int32_t y, int32_t width, int32_t height)
{
    UIRect r;
    r.x = x;
    r.y = y;
    r.width = width;
    r.height = height;
    return r;
}