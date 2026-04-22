/**
 * @file sensor_service.c
 * @brief 传感器服务实现
 *
 * 实现传感器数据采集的统一接口
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sensor_service.h"

/**
 * @brief 传感器接口实例
 *
 * 存储已注册的传感器读取函数指针
 * 全局变量，在整个程序生命周期内有效
 *
 * 初始化：
 * - 使用{0}初始化，所有函数指针默认为NULL
 * - 调用sensor_service_set_interface后填充具体函数
 */
static SensorInterface g_sensor_iface = {0};

/**
 * @brief 传感器数据缓存
 *
 * 存储最近一次采集的传感器数据
 * 避免每次获取数据时都去读取传感器
 *
 * 设计考虑：
 * - 使用全局变量存储，便于随时访问
 * - 每次调用sensor_service_get_data时更新
 */
static SensorData g_sensor_data = {0};

/**
 * @brief 接口有效性标志
 *
 * 标记传感器接口是否已正确设置
 * - 0：接口未设置（无效）
 * - 1：接口已设置（有效）
 *
 * 使用场景：
 * - 防止在接口未设置时获取数据
 * - 判断传感器是否已初始化
 */
static int g_interface_valid = 0;

/**
 * @brief 初始化传感器服务
 *
 * 重置传感器服务的内部状态
 * 包括接口指针、数据缓存和有效性标志
 *
 * 调用时机：
 * - 程序启动时
 * - 需要重置传感器状态时
 *
 * 重置效果：
 * - 清零接口结构体
 * - 清零数据缓存
 * - 标记接口为无效
 */
void sensor_service_init(void)
{
    /* 第1步：重置传感器接口结构体 */
    /* 使用memset将结构体全部置0 */
    /* 清零后所有函数指针都为NULL */
    memset(&g_sensor_iface, 0, sizeof(g_sensor_iface));

    /* 第2步：重置传感器数据缓存 */
    /* 清零后所有数据都为0 */
    memset(&g_sensor_data, 0, sizeof(g_sensor_data));

    /* 第3步：标记接口为无效 */
    /* 表示还没有设置具体的传感器读取函数 */
    g_interface_valid = 0;
}

/**
 * @brief 获取当前传感器数据
 *
 * 获取所有传感器的最新数据
 * 如果接口有效，会调用注册的函数读取实际数据
 *
 * @return SensorData结构体指针
 *
 * 数据更新流程：
 * 1. 检查接口是否有效
 * 2. 如果有效，调用各传感器的读取函数
 * 3. 更新数据缓存的对应字段
 * 4. 设置data_valid标志
 *
 * 空指针保护：
 * - 如果函数指针为NULL，跳过该传感器
 * - 不会导致程序崩溃
 *
 * 错误处理：
 * - 接口无效时，返回全0数据
 * - 单个传感器读取失败时，该数据为0
 */
SensorData* sensor_service_get_data(void)
{
    /* 第1步：检查接口是否有效 */
    if (g_interface_valid) {
        /* 第2步：读取温度数据 */
        /* 使用条件表达式：如果函数指针不为NULL则调用，否则返回0 */
        g_sensor_data.temperature = g_sensor_iface.get_temperature ?
                                    g_sensor_iface.get_temperature() : 0;

        /* 第3步：读取湿度数据 */
        g_sensor_data.humidity = g_sensor_iface.get_humidity ?
                                 g_sensor_iface.get_humidity() : 0;

        /* 第4步：读取传感器1数据 */
        g_sensor_data.sensor1 = g_sensor_iface.get_sensor1 ?
                                g_sensor_iface.get_sensor1() : 0;

        /* 第5步：读取传感器2数据 */
        g_sensor_data.sensor2 = g_sensor_iface.get_sensor2 ?
                                g_sensor_iface.get_sensor2() : 0;

        /* 第6步：读取传感器3数据 */
        g_sensor_data.sensor3 = g_sensor_iface.get_sensor3 ?
                                g_sensor_iface.get_sensor3() : 0;

        /* 第7步：读取传感器4数据 */
        g_sensor_data.sensor4 = g_sensor_iface.get_sensor4 ?
                                g_sensor_iface.get_sensor4() : 0;

        /* 第8步：标记数据为有效 */
        g_sensor_data.data_valid = 1;
    }

    /* 第9步：返回数据缓存指针 */
    return &g_sensor_data;
}

/**
 * @brief 设置传感器接口
 *
 * 注册各类传感器的读取函数
 * 实现与具体硬件的解耦
 *
 * @param iface 传感器接口结构体指针
 *
 * 设置流程：
 * 1. 检查参数是否有效（非NULL）
 * 2. 复制接口结构体到全局变量
 * 3. 标记接口为有效
 *
 * 特殊情况处理：
 * - 如果iface为NULL：
 *   - 清零接口结构体
 *   - 标记接口为无效
 *
 * 设计优势：
 * - 调用者可以一次性设置所有传感器接口
 * - 也可以在后续单独更新某个传感器接口
 * - 支持部分传感器（未使用的设为NULL即可）
 */
void sensor_service_set_interface(SensorInterface *iface)
{
    /* 第1步：检查参数有效性 */
    if (iface != NULL) {
        /* 第2步：复制接口结构体到全局变量 */
        /* 使用赋值运算符复制整个结构体 */
        g_sensor_iface = *iface;

        /* 第3步：标记接口为有效 */
        /* 表示传感器接口已设置，可以开始获取数据 */
        g_interface_valid = 1;
    } else {
        /* 参数无效时的处理 */

        /* 清零接口结构体 */
        memset(&g_sensor_iface, 0, sizeof(g_sensor_iface));

        /* 标记接口为无效 */
        g_interface_valid = 0;
    }
}
