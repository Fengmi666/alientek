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
 */
static SensorInterface g_sensor_iface = {0};

/**
 * @brief 传感器数据缓存
 */
static SensorData g_sensor_data = {0};

/**
 * @brief 接口有效性标志
 */
static int g_interface_valid = 0;

/**
 * @brief 初始化传感器服务
 */
void sensor_service_init(void)
{
    memset(&g_sensor_iface, 0, sizeof(g_sensor_iface));
    memset(&g_sensor_data, 0, sizeof(g_sensor_data));
    g_interface_valid = 0;
}

/**
 * @brief 获取当前传感器数据
 * @return 传感器数据指针
 *
 * 通过注册的接口函数获取各传感器数据
 */
SensorData* sensor_service_get_data(void)
{
    if (g_interface_valid) {
        g_sensor_data.temperature = g_sensor_iface.get_temperature ? g_sensor_iface.get_temperature() : 0;
        g_sensor_data.humidity = g_sensor_iface.get_humidity ? g_sensor_iface.get_humidity() : 0;
        g_sensor_data.sensor1 = g_sensor_iface.get_sensor1 ? g_sensor_iface.get_sensor1() : 0;
        g_sensor_data.sensor2 = g_sensor_iface.get_sensor2 ? g_sensor_iface.get_sensor2() : 0;
        g_sensor_data.sensor3 = g_sensor_iface.get_sensor3 ? g_sensor_iface.get_sensor3() : 0;
        g_sensor_data.sensor4 = g_sensor_iface.get_sensor4 ? g_sensor_iface.get_sensor4() : 0;
        g_sensor_data.data_valid = 1;
    }
    return &g_sensor_data;
}

/**
 * @brief 设置传感器接口
 * @param iface 传感器接口结构体指针
 *
 * 注册各传感器的读取函数，实现与具体硬件的解耦
 */
void sensor_service_set_interface(SensorInterface *iface)
{
    if (iface != NULL) {
        g_sensor_iface = *iface;
        g_interface_valid = 1;
    } else {
        g_interface_valid = 0;
        memset(&g_sensor_iface, 0, sizeof(g_sensor_iface));
    }
}