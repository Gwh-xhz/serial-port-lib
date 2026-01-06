#include "serialpp.hpp"
namespace serial {
SerialPort::SerialPort(
    const std::string& device,
    int baudrate,
    int databits,
    char parity,
    int stopbits,
    bool blocking
) {
    port_ = serial_open(
        device.c_str(),
        baudrate,
        databits,
        parity,
        stopbits,
        blocking ? 1 : 0
    );
    if (!port_) {
        throw_serial_error();
    }
}
SerialPort::SerialPort(SerialPort&& other) noexcept
    : port_(other.port_) {
    other.port_ = nullptr;
}
SerialPort& SerialPort::operator=(SerialPort&& other) noexcept {
    if (this != &other) {
        if (port_) {
            serial_close(port_);
        }
        port_ = other.port_;
        other.port_ = nullptr;
    }
    return *this;
}

SerialPort::~SerialPort() {
    if (port_) {
        serial_close(port_);
        port_ = nullptr;
    }
}

size_t SerialPort::read(uint8_t* buffer, size_t len, int timeout_ms) {
    if (!port_) {
        throw_serial_error();
    }   
    ssize_t n = serial_read(port_, buffer, len, timeout_ms);
    if (n < 0) {
        throw_serial_error(port_);
    }
    return static_cast<size_t>(n);
}

std::vector<uint8_t> SerialPort::read(int timeout_ms) {
    if (!port_) {
        throw_serial_error();   
    }
    std::vector<uint8_t> data;
    const size_t chunk_size = 256;
    uint8_t buffer[chunk_size];
    while (true) {
        ssize_t n = serial_read(port_, buffer, chunk_size, timeout_ms);
        if (n < 0) {
            throw_serial_error(port_);
        } else if (n == 0) {
            break; // 超时或无数据
        }
        data.insert(data.end(), buffer, buffer + n);
        if (static_cast<size_t>(n) < chunk_size) {
            break; // 读完所有数据
        }
    }
    return data;
}

void SerialPort::write(const uint8_t* buffer, size_t len) {
    if (!port_) {   
        throw_serial_error();
    }
    ssize_t n = serial_write(port_, buffer, len);
    if (n < 0 || static_cast<size_t>(n) != len) {
        throw_serial_error(port_);
    }
}

void SerialPort::write(const std::vector<uint8_t>& data) {
    write(data.data(), data.size());
}       
}
