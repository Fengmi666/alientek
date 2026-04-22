/**
 * @file sensor_service.h
 * @brief 传感器服务头文件
 *
 * 提供传感器数据采集的统一接口
 */

#ifndef __SENSOR_SERVICE_H__
#define __SENSOR_SERVICE_H__

#include <stdint.h>

/**
 * @brief 传感器数据结构体
 */
typedef struct {
    float temperature; /**< 温度值 */
    float humidity;    /**< 湿度值 */
    int sensor1;       /**< 传感器1数据 */
    int sensor2;       /**< 传感器2数据 */
    int sensor3;       /**< 传感器3数据 */
    int sensor4;       /**< 传感器4数据 */
    int data_valid;    /**< 数据有效标志 */
} SensorData;

/**
 * @brief 传感器接口结构体
 */
typedef struct {
    float (*get_temperature)(void); /**< 获取温度的函数指针 */
    float (*get_humidity)(void);    /**< 获取湿度的函数指针 */
    int (*get_sensor1)(void);       /**< 获取传感器1数据的函数指针 */
    int (*get_sensor2)(void);       /**< 获取传感器2数据的函数指针 */
    int (*get_sensor3)(void);       /**< 获取传感器3数据的函数指针 */
    int (*get_sensor4)(void);       /**< 获取传感器4数据的函数指针 */
} SensorInterface;

/**
 * @brief 初始化传感器服务
 */
void sensor_service_init(void);

/**
 * @brief 获取当前传感器数据
 * @return 传感器数据指针
 */
SensorData* sensor_service_get_data(void);

/**
 * @brief 设置传感器接口
 * @param iface 传感器接口结构体指针
 */
void sensor_service_set_interface(SensorInterface *iface);

#endif