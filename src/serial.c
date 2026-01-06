#include "serial.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <termios.h>
#include <sys/ioctl.h>
#include <poll.h>
//#include <asm-generic/termbits.h>不要添加会造成termios重复定义

// 补充可能缺失的定义（安全方式）termios.h中可能没有定义CRTSCTS
#ifndef CRTSCTS
#define CRTSCTS 0x80000000
#endif

// 私有结构体定义（仅本文件可见）
struct serial_port {
    int fd;
    char last_error[256];
};

// 将整数波特率映射为 termios 速度常量
static speed_t get_baud_rate(int rate) {
    switch (rate) {
        case 9600:   return B9600;
        case 19200:  return B19200;
        case 38400:  return B38400;
        case 57600:  return B57600;
        case 115200: return B115200;
        case 230400: return B230400;
        case 460800: return B460800;
        case 921600: return B921600;
        default:     return 0;
    }
}

// 设置错误信息
static void set_error(serial_port_t* sp, const char* fmt, ...) {
    if (!sp) return;
    va_list args;
    va_start(args, fmt);
    vsnprintf(sp->last_error, sizeof(sp->last_error), fmt, args);
    va_end(args);
}

// 打开串口设备
serial_port_t* serial_open(
    const char* device,
    int baudrate,
    int databits,
    char parity,
    int stopbits,
    int blocking
) {
    if (!device) {
        return NULL;
    }
    // 分配实例
    serial_port_t* sp = calloc(1, sizeof(struct serial_port));
    if (!sp) {
        return NULL;
    }
    // 打开串口设备文件
    int flags = O_RDWR | O_NOCTTY;
    if (!blocking) {
        flags |= O_NONBLOCK;
    }
    sp->fd = open(device, flags);
    if (sp->fd < 0) {
        set_error(sp, "open %s failed: %s", device, strerror(errno));
        free(sp);
        return NULL;
    }
    // 配置串口参数
    struct termios tty;
    if (tcgetattr(sp->fd, &tty) != 0) {
        set_error(sp, "tcgetattr failed: %s", strerror(errno));
        close(sp->fd);
        free(sp);
        return NULL; // 获取属性失败
    }
    // 设置原始模式
    cfmakeraw(&tty);

    // 设置波特率
    speed_t speed = get_baud_rate(baudrate);
    if (speed == 0) {
        set_error(sp, "unsupported baudrate: %d", baudrate);
        close(sp->fd);
        free(sp);
        return NULL;
    }
    cfsetispeed(&tty, speed);
    cfsetospeed(&tty, speed);
    // 数据位

    tty.c_cflag &= ~CSIZE;
    switch (databits) {
        case 5: tty.c_cflag |= CS5; break;
        case 6: tty.c_cflag |= CS6; break;
        case 7: tty.c_cflag |= CS7; break;
        case 8: tty.c_cflag |= CS8; break;
        default:
            set_error(sp, "invalid databits: %d", databits);
            close(sp->fd);
            free(sp);
            return NULL;
    }
    // 校验位
    tty.c_cflag &= ~(PARENB | PARODD);
    if (parity == 'E') {
        tty.c_cflag |= PARENB;
    } else if (parity == 'O') {
        tty.c_cflag |= PARENB | PARODD;
    }
    // 'N' or others: no parity
    // 停止位
    if (stopbits == 2) {
        tty.c_cflag |= CSTOPB;
    } else {
        tty.c_cflag &= ~CSTOPB;
    }
    // 禁用流控
    tty.c_cflag &= ~CRTSCTS;
    // 应用配置
    if (tcsetattr(sp->fd, TCSANOW, &tty) != 0) {
        set_error(sp, "tcsetattr failed: %s", strerror(errno));
        close(sp->fd);
        free(sp);
        return NULL;
    }
    return sp; // 成功
}

void serial_close(serial_port_t* sp) {
    if (sp) {
        if (sp->fd >= 0) {
            close(sp->fd);
        }
        free(sp);
    }
}

ssize_t serial_read(serial_port_t* sp, uint8_t* buffer, size_t len, int timeout_ms) {
    if (!sp || sp->fd < 0 || !buffer || len == 0) {
        return -1;
    }
    if (timeout_ms >= 0) {
        struct pollfd pfd = { .fd = sp->fd, .events = POLLIN };
        int ret = poll(&pfd, 1, timeout_ms);
        if (ret <= 0) {
            return ret; // 0=timeout, -1=error
        }
    }
    ssize_t n = read(sp->fd, buffer, len);
    return n;
}

ssize_t serial_write(serial_port_t* sp, const uint8_t* buffer, size_t len) {
    if (!sp || sp->fd < 0 || !buffer || len == 0) {
        return -1;
    }
    return write(sp->fd, buffer, len);
}

const char* serial_get_error(serial_port_t* sp) {

    if (sp) {
        return sp->last_error[0] ? sp->last_error : "no error";
    }
    return "invalid serial port handle";
}