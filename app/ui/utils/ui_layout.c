/**
 * @file ui_layout.c
 * @brief 坐标计算辅助实现
 *
 * 提供居中对齐、网格对齐等坐标计算辅助函数
 * 用于简化UI布局计算，避免在各个屏幕代码中重复计算位置
 */

#include <string.h>
#include "ui_layout.h"

/**
 * @brief 计算水平居中X坐标实现
 *
 * 计算子元素在父容器中水平居中时的X坐标
 * 如果父容器比子元素小，返回0（左对齐作为fallback）
 *
 * 计算公式：
 * 居中X = (parent_width - child_width) / 2
 *
 * @param parent_width 父容器宽度
 * @param child_width 子元素宽度
 * @return 居中后的X坐标
 */
uint32_t ui_layout_center_x(uint32_t parent_width, uint32_t child_width)
{
    /* Step 1: 检查父容器宽度是否小于子元素宽度
     * 如果父容器不够宽，无法居中
     * 返回0表示左对齐作为fallback策略
     * 这是避免负数结果的保护措施 */
    if (parent_width <= child_width) {
        return 0; /* 返回0，左对齐 */
    }

    /* Step 2: 计算居中位置
     * 居中位置 = (父容器宽度 - 子元素宽度) / 2
     * 除以2是因为需要将多余的空间均分到左右两侧
     * 例如：父容器宽度100，子元素宽度60
     * 居中X = (100 - 60) / 2 = 20
     * 这样子元素从X=20开始，左右各留20像素 */
    return (parent_width - child_width) / 2;
}

/**
 * @brief 计算垂直居中Y坐标实现
 *
 * 计算子元素在父容器中垂直居中时的Y坐标
 * 如果父容器比子元素小，返回0（上对齐作为fallback）
 *
 * 计算公式：
 * 居中Y = (parent_height - child_height) / 2
 *
 * @param parent_height 父容器高度
 * @param child_height 子元素高度
 * @return 居中后的Y坐标
 */
uint32_t ui_layout_center_y(uint32_t parent_height, uint32_t child_height)
{
    /* Step 1: 检查父容器高度是否小于子元素高度
     * 如果父容器不够高，无法居中
     * 返回0表示上对齐作为fallback策略 */
    if (parent_height <= child_height) {
        return 0; /* 返回0，上对齐 */
    }

    /* Step 2: 计算垂直居中位置
     * 与水平居中相同逻辑，只是方向不同
     * 垂直居中Y = (父容器高度 - 子元素高度) / 2 */
    return (parent_height - child_height) / 2;
}

/**
 * @brief 计算在父容器中居中的坐标点实现
 *
 * 同时计算水平和垂直居中的位置
 * 返回一个UIPoint结构体，包含居中后的X和Y坐标
 *
 * @param parent_width 父容器宽度
 * @param parent_height 父容器高度
 * @param child_width 子元素宽度
 * @param child_height 子元素高度
 * @return 居中后的坐标点
 */
UIPoint ui_layout_center_in_parent(uint32_t parent_width, uint32_t parent_height,
                                   uint32_t child_width, uint32_t child_height)
{
    /* 声明一个UIPoint结构体用于存储结果
     * UIPoint包含x和y两个uint32_t成员 */
    UIPoint pt;

    /* Step 1: 计算水平居中X坐标
     * 调用ui_layout_center_x函数
     * 传入父容器宽度和子元素宽度
     * 结果赋值给pt.x */
    pt.x = ui_layout_center_x(parent_width, child_width);

    /* Step 2: 计算垂直居中Y坐标
     * 调用ui_layout_center_y函数
     * 传入父容器高度和子元素高度
     * 结果赋值给pt.y */
    pt.y = ui_layout_center_y(parent_height, child_height);

    /* Step 3: 返回包含居中坐标的点结构体
     * 调用者可以直接使用pt.x和pt.y作为居中后的坐标 */
    return pt;
}

/**
 * @brief 计算网格布局中指定项的X坐标实现
 *
 * 假设元素从左到右排列
 * 计算公式：start_x + index * (item_width + spacing)
 *
 * 例如：start_x=0, item_width=100, spacing=10
 * - index=0: X = 0 + 0 * 110 = 0
 * - index=1: X = 0 + 1 * 110 = 110
 * - index=2: X = 0 + 2 * 110 = 220
 *
 * @param start_x 起始X坐标（第一个元素的左边界）
 * @param item_width 单个元素宽度
 * @param spacing 元素之间的间距
 * @param index 元素索引（从0开始）
 * @return 该元素的X坐标
 */
uint32_t ui_layout_grid_x(uint32_t start_x, uint32_t item_width, uint32_t spacing, uint32_t index)
{
    /* 计算公式：start_x + index * (item_width + spacing)
     *
     * 解释：
     * - 第一个元素(index=0)从start_x开始
     * - 每个后续元素的起始位置 = 前一个元素起始位置 + 元素宽度 + 间距
     * - 即：start_x + index * (item_width + spacing)
     *
     * 示例：
     * start_x = 10, item_width = 80, spacing = 20
     * index=0: 10 + 0*(80+20) = 10
     * index=1: 10 + 1*(80+20) = 110
     * index=2: 10 + 2*(80+20) = 210
     */
    return start_x + index * (item_width + spacing);
}

/**
 * @brief 计算网格布局中指定项的Y坐标实现
 *
 * 假设元素从上到下排列
 * 计算公式：start_y + index * (item_height + spacing)
 *
 * 用于单列垂直排列的场景
 * 如果需要多行多列，应该使用ui_layout_grid_position
 *
 * @param start_y 起始Y坐标
 * @param item_height 单个元素高度
 * @param spacing 元素之间的间距
 * @param index 元素索引（从0开始）
 * @return 该元素的Y坐标
 */
uint32_t ui_layout_grid_y(uint32_t start_y, uint32_t item_height, uint32_t spacing, uint32_t index)
{
    /* 计算公式：start_y + index * (item_height + spacing)
     *
     * 与ui_layout_grid_x逻辑相同
     * 只是方向从水平改为垂直
     *
     * 示例：
     * start_y = 50, item_height = 60, spacing = 15
     * index=0: Y = 50 + 0*(60+15) = 50
     * index=1: Y = 50 + 1*(60+15) = 125
     * index=2: Y = 50 + 2*(60+15) = 200 */
    return start_y + index * (item_height + spacing);
}

/**
 * @brief 计算网格布局中指定项的坐标实现
 *
 * 支持多列网格布局
 * 这是最通用的网格计算函数
 *
 * 计算公式：
 * - x = start_x + (index % cols) * (item_width + spacing_x)
 * - y = start_y + (index / cols) * (item_height + spacing_y)
 *
 * 公式解释：
 * - index % cols：计算index在哪一列（从0开始）
 * - index / cols：计算index在哪一行
 * - X坐标 = 起始X + 列号 * (元素宽度 + 列间距)
 * - Y坐标 = 起始Y + 行号 * (元素高度 + 行间距)
 *
 * 示例：cols=3, start_x=0, start_y=0, item_width=100, item_height=80, spacing=10
 * - index=0: 列=0%3=0, 行=0/3=0 → x=0+(0*110)=0, y=0+(0*90)=0
 * - index=1: 列=1%3=1, 行=1/3=0 → x=0+(1*110)=110, y=0
 * - index=2: 列=2%3=2, 行=2/3=0 → x=0+(2*110)=220, y=0
 * - index=3: 列=3%3=0, 行=3/3=1 → x=0+(0*110)=0, y=0+(1*90)=90
 * - index=4: 列=4%3=1, 行=4/3=1 → x=0+(1*110)=110, y=90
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
                                uint32_t cols, uint32_t index)
{
    /* 声明UIPoint结构体存储计算结果 */
    UIPoint pt;

    /* Step 1: 计算X坐标
     * 列号 = index % cols（取余，得到列位置）
     * X坐标 = start_x + 列号 * (item_width + spacing_x)
     *
     * index % cols 的含义：
     * - 第0个元素：0 % 3 = 0（第0列）
     * - 第1个元素：1 % 3 = 1（第1列）
     * - 第2个元素：2 % 3 = 2（第2列）
     * - 第3个元素：3 % 3 = 0（第0列，回到第一行）
     * - 以此类推...
     */
    pt.x = start_x + (index % cols) * (item_width + spacing_x);

    /* Step 2: 计算Y坐标
     * 行号 = index / cols（整数除法，得到行位置）
     * Y坐标 = start_y + 行号 * (item_height + spacing_y)
     *
     * index / cols 的含义：
     * - 第0,1,2个元素：0/3=0（第0行）
     * - 第3,4,5个元素：3/3=1（第1行）
     * - 第6,7,8个元素：6/3=2（第2行）
     * - 以此类推...
     */
    pt.y = start_y + (index / cols) * (item_height + spacing_y);

    /* 返回计算得到的坐标 */
    return pt;
}

/**
 * @brief 计算文本占据的尺寸实现
 *
 * 根据文本长度和字符尺寸计算文本占据的区域
 * 主要用于计算需要预留的绘制空间
 *
 * @param text 文本内容
 * @param char_width 单个字符宽度（像素）
 * @param char_height 单个字符高度（像素）
 * @return 文本占据的尺寸（UISize结构体）
 */
UISize ui_layout_fit_text(const char* text, uint32_t char_width, uint32_t char_height)
{
    /* 声明UISize结构体存储结果 */
    UISize sz;

    /* Step 1: 初始化宽度为0
     * 初始化为0作为默认值
     * 如果text为空，将返回(0, char_height) */
    sz.width = 0;

    /* Step 2: 设置高度为固定字符高度
     * 文本高度等于单字符高度
     * 不考虑多行文本的情况 */
    sz.height = char_height;

    /* Step 3: 检查text是否为NULL
     * 如果text为NULL，直接返回默认尺寸
     * 避免对空指针进行解引用 */
    if (!text) {
        return sz;
    }

    /* Step 4: 计算文本长度
     * 初始化长度为0
     * 遍历字符串，统计字符数
     * 同时限制最大长度为128，防止缓冲区溢出 */
    uint32_t len = 0;
    while (text[len] && len < 128) {
        len++; /* 每遍历一个字符，计数器加1 */
    }

    /* Step 5: 计算总宽度
     * 总宽度 = 字符数 * 单个字符宽度
     * 假设计字是等宽的（每个字符宽度相同）
     * 例如：文本"hello"有5个字符，每个字符宽度8
     * 总宽度 = 5 * 8 = 40像素 */
    sz.width = len * char_width;

    /* 返回计算得到的尺寸 */
    return sz;
}

/**
 * @brief 检测点是否在矩形内实现
 *
 * 执行矩形碰撞检测
 * 判断给定的屏幕坐标是否落在指定矩形区域内
 *
 * 使用左闭右开区间：
 * - X范围：[rect.x, rect.x + rect.width)
 * - Y范围：[rect.y, rect.y + rect.height)
 *
 * @param rect 矩形区域结构体
 * @param x 待检测X坐标
 * @param y 待检测Y坐标
 * @return true表示点在矩形内
 */
bool ui_layout_rect_contains(UIRect rect, int32_t x, int32_t y)
{
    /* 矩形碰撞检测逻辑：
     *
     * 判断条件（需要同时满足）：
     * 1. x >= rect.x：点的X不小于矩形左边界
     * 2. x <= rect.x + rect.width：点的X不大于矩形右边界
     * 3. y >= rect.y：点的Y不小于矩形上边界
     * 4. y <= rect.y + rect.height：点的Y不大于矩形下边界
     *
     * 注意：
     * - rect.x + rect.width 是矩形的右边界
     * - rect.y + rect.height 是矩形的下边界
     * - 使用int32_t类型允许负坐标
     *
     * 返回值：
     * - true：点(x,y)在矩形内
     * - false：点(x,y)在矩形外
     *
     * 示例：
     * rect = {x:10, y:20, width:100, height:50}
     * - 点(50, 40)：10<=50<=110 && 20<=40<=70 → true
     * - 点(5, 40)：5<10 → false（在左边界外）
     * - 点(150, 40)：150>110 → false（在右边界外） */
    return (x >= rect.x && x <= rect.x + rect.width &&
            y >= rect.y && y <= rect.y + rect.height);
}

/**
 * @brief 构造矩形结构体实现
 *
 * 创建一个UIRect结构体，包含指定的位置和尺寸
 * 这是一个简单的构造器函数，提供了更清晰的API
 *
 * @param x 左上角X坐标
 * @param y 左上角Y坐标
 * @param width 矩形宽度
 * @param height 矩形高度
 * @return 构造的矩形结构体
 */
UIRect ui_layout_rect_make(int32_t x, int32_t y, int32_t width, int32_t height)
{
    /* 声明一个UIRect结构体 */
    UIRect r;

    /* 设置矩形的各个属性
     * 这些值直接来自函数参数
     *
     * x: 矩形左上角的X坐标
     * y: 矩形左上角的Y坐标
     * width: 矩形的宽度
     * height: 矩形的高度 */
    r.x = x;
    r.y = y;
    r.width = width;
    r.height = height;

    /* 返回构造好的矩形结构体
     * 返回的是结构体的副本，不是指针
     * 调用者可以直接使用这个结构体 */
    return r;
}
