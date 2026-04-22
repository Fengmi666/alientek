/**
 * @file ui_manager.h
 * @brief UI管理器头文件
 */

#ifndef __UI_MANAGER_H__
#define __UI_MANAGER_H__

#include "ui_types.h"
#include <stdbool.h>

int ui_manager_init(void);
void ui_manager_deinit(void);
void ui_manager_handle_touch(int x, int y, bool pressed);
bool ui_manager_needs_redraw(void);
void ui_manager_redraw(void);
void ui_manager_set_redraw(bool value);
void ui_manager_navigate_to(UIScreen screen);
void ui_manager_go_back(void);
UIScreen ui_manager_get_current_screen(void);
UIContext* ui_manager_get_context(void);
void ui_manager_register_screen(const UIScreenOps* ops);

#endif