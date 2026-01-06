/**
 * @file serial.h
 * @brief Linux 串口通信库 - C 接口
 * @author Your Name
 * @date 2026
 *
 * 提供跨平台（Linux）串口打开、配置、读写、关闭功能。
 * 支持 C/C++ 调用，线程安全（每个实例独立使用）。
 */

#ifndef SERIAL_H
#define SERIAL_H
/* ==================== C++ 兼容性支持 ==================== */
#ifdef __cplusplus
extern "C" {
#endif

/* ==================== 标准头文件依赖 ==================== */
#include <stdint.h>   // uint8_t, size_t
#include <stddef.h>   // size_t
#include <unistd.h>   // ssize_t
/* ==================== 类型声明 ==================== */
/**
 * @brief 串口句柄（不透明指针）
 *
 * 代表一个已打开的串口设备实例。
 * 用户不应直接访问其内部成员。
 */
typedef struct serial_port serial_port_t;
/* ==================== 函数声明 ==================== */
/**
 * @brief 打开并配置串口设备
 * @param device    设备路径，如 "/dev/ttyUSB0"
 * @param baudrate  波特率（如 9600, 115200）
 * @param databits  数据位（5~8）
 * @param parity    校验位：'N'（无）, 'E'（偶）, 'O'（奇）
 * @param stopbits  停止位：1 或 2
 * @param blocking  阻塞模式：1=阻塞，0=非阻塞
 * @return          成功返回串口句柄，失败返回 NULL
 * @note 支持的标准波特率：9600, 19200, 38400, 57600, 115200, 230400, 460800, 921600
 */
serial_port_t* serial_open(
    const char* device,
    int baudrate,
    int databits,
    char parity,
    int stopbits,
    int blocking
);

/**
 * @brief 关闭串口并释放资源
 * @param sp 串口句柄（可为 NULL，安全）
 */
void serial_close(serial_port_t* sp);

/**
 * @brief 从串口读取数据（带超时）
 * @param sp       串口句柄
 * @param buffer   接收缓冲区
 * @param len      最大读取字节数
 * @param timeout_ms 超时时间（毫秒），0 表示非阻塞，-1 表示无限等待
 * @return         实际读取字节数（>=0），失败返回 -1
 */

ssize_t serial_read(
    serial_port_t* sp,
    uint8_t* buffer,
    size_t len,
    int timeout_ms
);

/**
 * @brief 向串口写入数据
 * @param sp     串口句柄
 * @param buffer 发送缓冲区
 * @param len    写入字节数
 * @return       实际写入字节数（>=0），失败返回 -1
 */
ssize_t serial_write(
    serial_port_t* sp,
    const uint8_t* buffer,
    size_t len
);

/**
 * @brief 获取最近一次操作的错误信息
 * @param sp 串口句柄
 * @return   错误描述字符串（静态或线程局部存储，无需 free）
 * @note 若 sp 为 NULL，返回通用错误信息
 */
const char* serial_get_error(serial_port_t* sp);
/* ==================== C++ 兼容性结束 ==================== */
#ifdef __cplusplus
}
#endif
#endif /* SERIAL_H */