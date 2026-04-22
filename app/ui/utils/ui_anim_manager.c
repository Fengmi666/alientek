/**
 * @file ui_anim_manager.c
 * @brief 动画管理器实现
 *
 * 统一管理所有活跃的动画
 * 支持在主循环中批量更新
 */

#include <string.h>
#include "ui_anim_manager.h"

/**
 * @brief 全局动画管理器实例
 *
 * 整个系统只有一个动画管理器
 * 使用static保证只有本文件可以访问
 * 通过ui_anim_manager_*函数向外提供接口
 */
static UIAnimManager g_anim_manager = {{0}, 0};

/**
 * @brief 初始化动画管理器实现
 *
 * 将动画管理器状态清零
 * 通常在系统启动时调用一次
 */
void ui_anim_manager_init(void)
{
    /* 使用memset将g_anim_manager结构体清零
     * 这会重置：
     * - animations数组所有元素清零
     * - count设置为0（表示没有活跃动画）
     *
     * 清零后的状态：
     * - count = 0
     * - 所有animations[i].active = false
     * - 所有animations[i].callback = NULL
     * - 所有animations[i].user_data = NULL */
    memset(&g_anim_manager, 0, sizeof(UIAnimManager));
}

/**
 * @brief 更新所有动画实现
 *
 * 遍历所有活跃动画，更新状态
 * 动画结束时调用回调并标记为非活跃
 * 同时压缩数组，移除已结束的动画
 *
 * 这个函数通常在主循环的每一帧调用
 *
 * @param delta_ms 增量时间（毫秒）
 */
void ui_anim_manager_update(uint32_t delta_ms)
{
    /* Step 1: 声明循环变量
     * i用于遍历所有已注册的动画
     * 类型为uint32_t因为数组索引是非负数 */
    uint32_t i;

    /* Step 2: 第一次遍历 - 更新所有活跃动画
     *
     * 遍历g_anim_manager.animations数组
     * 只处理active=true的动画
     * count表示当前注册了多少个动画 */
    for (i = 0; i < g_anim_manager.count; i++) {
        /* 获取当前动画条目的指针
         * animations是一个数组
         * g_anim_manager.animations[i]是第i个元素
         * &获取其地址，类型为UIAnimEntry* */
        UIAnimEntry* entry = &g_anim_manager.animations[i];

        /* 检查动画是否活跃
         * 如果不活跃（active=false），跳过这个动画
         * 使用continue跳过后续代码，开始下一次循环 */
        if (!entry->active) {
            continue;
        }

        /* 记录动画更新前的运行状态
         * was_running = true表示更新前正在运行
         * 用于后面判断动画是否刚结束 */
        bool was_running = ui_anim_is_running_float(&entry->base);

        /* 调用ui_anim_update_float更新动画时间
         * 传入delta_ms增量时间
         * 函数内部会增加elapsed_ms
         * 如果时间超过duration，running会被设置为false */
        ui_anim_update_float(&entry->base, delta_ms);

        /* 获取动画更新后的运行状态
         * is_running = false表示更新后已停止（动画完成） */
        bool is_running = ui_anim_is_running_float(&entry->base);

        /* Step 2c: 检查动画是否刚结束
         * was_running && !is_running 表示：
         * - 之前在运行
         * - 现在停止了
         * 这意味着动画刚刚完成
         *
         * 同时检查callback是否有效
         * 如果设置了回调，应该调用它通知动画结束 */
        if (was_running && !is_running && entry->callback) {
            /* 调用动画结束回调
             * 传入用户数据指针
             * 回调函数负责处理动画结束后的逻辑
             * 例如：触发下一个动画、播放音效等 */
            entry->callback(entry->user_data);

            /* 标记动画为非活跃
             * 动画结束后不再需要处理
             * 后续会从数组中移除 */
            entry->active = false;
        }
    }

    /* Step 3: 第二次遍历 - 压缩数组，移除已结束的动画
     *
     * 这是一个数组压缩操作
     * 将所有active=true的动画移动到数组前面
     * 同时保持它们的相对顺序
     *
     * 使用双指针技术：
     * - write_idx: 写指针，指向下一个有效元素应该存放的位置
     * - read_idx: 读指针，指向当前要检查的元素 */

    /* 初始化写指针为0
     * 第一个有效元素会放在数组起始位置 */
    uint32_t write_idx = 0;

    /* 声明读指针（稍后在循环中初始化） */
    uint32_t read_idx;

    /* 遍历所有已注册的动画（从read_idx=0开始） */
    for (read_idx = 0; read_idx < g_anim_manager.count; read_idx++) {
        /* 检查当前动画是否活跃
         * 只有active=true的才需要保留 */
        if (g_anim_manager.animations[read_idx].active) {
            /* 当前动画是活跃的，需要保留
             *
             * 检查是否需要移动位置
             * 如果write_idx != read_idx
             * 说明之间有已移除的动画
             * 需要将当前元素移动到write_idx位置 */
            if (write_idx != read_idx) {
                /* 将read_idx位置的元素复制到write_idx位置
                 * 这包括：base, callback, user_data, active
                 * 使用结构体赋值，整体复制 */
                g_anim_manager.animations[write_idx] = g_anim_manager.animations[read_idx];
            }

            /* 写指针前移一位
             * 为下一个有效元素做准备
             * 如果没有移除任何元素，write_idx会等于read_idx
             * 如果有移除，write_idx会落后于read_idx */
            write_idx++;
        }
        /* 如果当前动画不活跃（active=false）
         * 不做任何操作，read_idx递增继续检查下一个
         * 这样不活跃的动画会被跳过，实现移除效果 */
    }

    /* Step 4: 更新动画数量
     * write_idx表示压缩后有效动画的数量
     * 将count设置为write_idx
     * 这样数组长度就更新为实际活跃的动画数量
     *
     * 例如：原来count=5，其中index=2和4的动画结束
     * 压缩后，有效元素在0,1,3位置（按顺序排列）
     * write_idx=3，count更新为3
     * 数组内容变为：[anim0, anim1, anim3, ?, ?]
     * 最后两个?表示未使用的空间 */
    g_anim_manager.count = write_idx;
}

/**
 * @brief 添加动画实现
 *
 * 将新动画添加到管理器
 * 动画会被标记为活跃并开始运行
 *
 * @param anim 动画结构体指针（复制到管理器）
 * @param callback 动画结束回调（可为NULL）
 * @param user_data 用户数据指针（传递给回调）
 * @return 动画ID（用于后续移除），-1表示失败（数组已满）
 */
int ui_anim_manager_add(UIAnimFloat* anim, AnimationEndCallback callback, void* user_data)
{
    /* Step 1: 检查是否数组已满
     * count >= MAX_ANIMATIONS表示已没有空间
     * 返回-1表示添加失败
     *
     * MAX_ANIMATIONS定义在头文件中
     * 用于防止数组越界 */
    if (g_anim_manager.count >= MAX_ANIMATIONS) {
        return -1; /* 添加失败 */
    }

    /* Step 2: 计算新动画的ID
     * ID等于当前count的值
     * 因为数组索引从0开始
     * 如果count=3，说明已有3个动画，新动画ID=3 */
    int id = g_anim_manager.count;

    /* Step 3: 获取新动画条目的指针
     * animations[id]是新动画应该存放的位置
     * &获取其地址 */
    UIAnimEntry* entry = &g_anim_manager.animations[id];

    /* Step 4: 复制动画数据到管理器
     * anim是指向UIAnimFloat结构体的指针
     * *anim表示解引用，得到结构体本身
     * 将其赋值给entry->base，即复制整个结构体
     *
     * 复制内容包括：
     * - start_value, end_value, duration_ms, elapsed_ms, ease, running */
    entry->base = *anim;

    /* Step 5: 设置回调函数指针
     * 动画结束时如果callback不为NULL，会被调用
     * 允许设置为NULL表示不需要回调 */
    entry->callback = callback;

    /* Step 6: 设置用户数据指针
     * 这个指针会在回调被调用时传递
     * 可以用于传递任意上下文数据
     * 例如：动画所属的UI组件指针 */
    entry->user_data = user_data;

    /* Step 7: 设置活跃标志为true
     * true表示这是一个有效的、需要管理的动画
     * 只有active=true的动画才会被update处理 */
    entry->active = true;

    /* Step 8: 增加管理器中的动画计数
     * ++是前置递增运算符
     * count++ 返回原值，然后count加1
     * 相当于 count = count + 1
     *
     * 配合Step 2的id计算，确保下次添加时id正确 */
    g_anim_manager.count++;

    /* Step 9: 返回新动画的ID
     * 调用者可以用这个ID来移除动画
     * 返回值不会是-1（因为前面已经检查过数组已满的情况） */
    return id;
}

/**
 * @brief 移除动画实现
 *
 * 根据ID移除指定的动画
 * 只是标记为非活跃，不会立即从数组中删除
 * 下次update时会自动压缩数组
 *
 * @param id 动画ID（之前add时返回的值）
 */
void ui_anim_manager_remove(int id)
{
    /* Step 1: 检查ID有效性
     * id < 0：负数ID无效
     * (uint32_t)id >= count：ID大于等于动画数量越界
     * 两种情况都直接返回，不做任何操作
     *
     * 注意：需要将id强制转换为uint32_t再与count比较
     * 因为count是uint32_t类型 */
    if (id < 0 || (uint32_t)id >= g_anim_manager.count) {
        return;
    }

    /* Step 2: 标记动画为非活跃
     * 设置active=false
     * 下次调用ui_anim_manager_update时
     * 这个动画会被压缩移除
     *
     * 这种延迟删除策略的好处：
     * - 不需要在遍历过程中修改数组
     * - 避免迭代器失效问题
     * - 代码更简单 */
    g_anim_manager.animations[id].active = false;
}

/**
 * @brief 清空所有动画实现
 *
 * 立即移除所有动画
 * 包括重置计数器和清空所有动画数据
 */
void ui_anim_manager_clear(void)
{
    /* 使用memset将整个管理器结构体清零
     * 这会：
     * - count设为0
     * - 所有animations数组元素清零
     * - 所有active设为false
     * - 所有callback和user_data设为NULL
     *
     * 等价于重新调用ui_anim_manager_init()
     * 区别是可以明确表达"清空"意图 */
    memset(&g_anim_manager, 0, sizeof(UIAnimManager));
}

/**
 * @brief 检查是否有活跃动画实现
 *
 * 遍历所有动画，检查是否有任何活跃的
 * 用于判断是否需要继续调用update
 *
 * @return true表示有活跃动画，false表示没有
 */
bool ui_anim_manager_has_active(void)
{
    /* 声明循环变量 */
    uint32_t i;

    /* 遍历所有已注册的动画
     * 从i=0到i<count-1 */
    for (i = 0; i < g_anim_manager.count; i++) {
        /* 检查第i个动画是否同时满足：
         * 1. active == true（活跃）
         * 2. running == true（正在运行）
         *
         * 两者都必须满足才算"有活跃动画"
         * active=true但running=false表示动画已结束待移除 */
        if (g_anim_manager.animations[i].active &&
            ui_anim_is_running_float(&g_anim_manager.animations[i].base)) {
            /* 找到了至少一个活跃动画
             * 返回true，立即退出函数
             * 不需要继续遍历 */
            return true;
        }
    }

    /* 遍历完所有动画，没有找到活跃的
     * 返回false */
    return false;
}
