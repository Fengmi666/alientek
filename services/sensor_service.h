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
 *
 * 存储各类传感器采集的数据
 * 包括温度、湿度和4个通用传感器数据
 */
typedef struct {
    float temperature; /**< 温度值（摄氏度） */
    float humidity;    /**< 湿度值（百分比） */
    int sensor1;       /**< 通用传感器1数据 */
    int sensor2;       /**< 通用传感器2数据 */
    int sensor3;       /**< 通用传感器3数据 */
    int sensor4;       /**< 通用传感器4数据 */
    int data_valid;    /**< 数据有效标志：1=有效，0=无效 */
} SensorData;

/**
 * @brief 传感器接口结构体
 *
 * 定义获取各类传感器数据的函数指针
 * 使用回调模式实现与具体硬件的解耦
 *
 * 设计模式：策略模式 + 依赖注入
 * - 将传感器读取逻辑抽象为函数指针
 * - 具体实现由调用者提供（依赖注入）
 * - 便于单元测试和硬件切换
 */
typedef struct {
    float (*get_temperature)(void); /**< 获取温度的函数指针，无参数返回float */
    float (*get_humidity)(void);    /**< 获取湿度的函数指针，无参数返回float */
    int (*get_sensor1)(void);       /**< 获取传感器1数据的函数指针 */
    int (*get_sensor2)(void);       /**< 获取传感器2数据的函数指针 */
    int (*get_sensor3)(void);       /**< 获取传感器3数据的函数指针 */
    int (*get_sensor4)(void);       /**< 获取传感器4数据的函数指针 */
} SensorInterface;

/**
 * @brief 初始化传感器服务
 *
 * 初始化传感器服务的内部状态
 * 重置接口和数据缓存
 *
 * 调用时机：
 * - 程序启动时
 * - 传感器重新连接时
 */
void sensor_service_init(void);

/**
 * @brief 获取当前传感器数据
 *
 * 获取所有传感器的最新数据
 *
 * @return SensorData结构体指针
 *
 * 数据更新流程：
 * 1. 检查接口是否有效
 * 2. 调用各传感器的读取函数
 * 3. 更新数据缓存
 * 4. 设置data_valid标志
 *
 * 返回值说明：
 * - 始终返回有效指针
 * - 如果接口未设置，数据将为0，data_valid为0
 */
SensorData* sensor_service_get_data(void);

/**
 * @brief 设置传感器接口
 *
 * 注册各类传感器的读取函数
 * 实现与具体硬件的解耦
 *
 * @param iface 传感器接口结构体指针
 *
 * 使用示例：
 * @code
 * // 定义具体传感器读取函数
 * float read_temp() { return read_temperature_sensor(); }
 * float read_humi() { return read_humidity_sensor(); }
 *
 * // 创建接口实例
 * SensorInterface iface = {
 *     .get_temperature = read_temp,
 *     .get_humidity = read_humi,
 *     // 其他设为NULL
 * };
 *
 * // 注册接口
 * sensor_service_set_interface(&iface);
 * @endcode
 */
void sensor_service_set_interface(SensorInterface *iface);

#endif
