/**
 * @file serialpp.hpp
 * @brief C++ RAII 封装串口库（基于 C 接口）
 */

#ifndef SERIALPP_HPP
#define SERIALPP_HPP

#include "serial.h"  // 包含底层 C 接口
#include <string>
#include <memory>
#include <vector>
#include <stdexcept>

namespace serial {

class SerialPort {
public:
    /**
     * @brief 构造函数：打开串口
     * @throws std::runtime_error 如果打开失败
     */
    SerialPort(
        const std::string& device,
        int baudrate,
        int databits = 8,
        char parity = 'N',
        int stopbits = 1,
        bool blocking = true
    );

    // 禁用拷贝（不可复制）
    SerialPort(const SerialPort&) = delete;
    SerialPort& operator=(const SerialPort&) = delete;

    // 允许移动（可转移所有权）
    SerialPort(SerialPort&& other) noexcept;
    SerialPort& operator=(SerialPort&& other) noexcept;

    // 析构函数：自动关闭串口
    ~SerialPort();

    // 读写接口
    std::vector<uint8_t> read(int timeout_ms = -1);  // 读取所有可用数据
    size_t read(uint8_t* buffer, size_t len, int timeout_ms = -1);
    void write(const std::vector<uint8_t>& data);
    void write(const uint8_t* buffer, size_t len);

    // 获取底层 C 句柄（高级用法）
    serial_port_t* get() const { return port_; }

private:
    serial_port_t* port_ = nullptr;
};

// 辅助函数：抛出异常
[[noreturn]] inline void throw_serial_error(serial_port_t* sp = nullptr) {
    const char* msg = sp ? serial_get_error(sp) : "unknown serial error";
    throw std::runtime_error(msg);
}

} // namespace serial

#endif // SERIALPP_HPP