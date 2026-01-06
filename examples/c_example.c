// c_example.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "serial.h"  // ← 你的 C 串口接口
#include <unistd.h>

int main() {
    const char* device = "/dev/ttyUSB0";  // Linux
    // const char* device = "COM3";       // Windows（如果你支持）
    int baudrate = 115200;
    int databits = 8;
    char parity = 'N';   // 'N' = None, 'E' = Even, 'O' = Odd
    int stopbits = 1;
    int blocking = 1;    // 1 = 阻塞, 0 = 非阻塞

    // 1. 打开串口
    serial_port_t* sp = serial_open(device, baudrate, databits, parity, stopbits, blocking);
    if (!sp) {
        fprintf(stderr, "Failed to open serial port %s\n", device);
        return -1;
    }

    printf("Serial port opened successfully.\n");
    // 2. 读取数据
    const uint8_t tx_data[] = {0x01, 0x02, 0x03, 0x04};
    ssize_t written = serial_write(sp, tx_data, sizeof(tx_data));
    if (written < 0) {
        fprintf(stderr, "Write error: %s\n", serial_get_error(sp));
        serial_close(sp);
        return -1;
    }
    printf("Sent %zd bytes.\n", written);

    // 3. 读取数据（最多 64 字节，超时 1000ms）
    uint8_t rx_buffer[64];
    int timeout_ms = 1000;  // 1秒超时
    ssize_t nread = serial_read(sp, rx_buffer, sizeof(rx_buffer), timeout_ms);

    if (nread > 0) {
        printf("Received %zd bytes: ", nread);
        for (ssize_t i = 0; i < nread; i++) {
            printf("%02X ", rx_buffer[i]);
        }
        printf("\n");
    } else if (nread == 0) {
        printf("No data received (timeout or connection closed).\n");
    } else {
        fprintf(stderr, "Read error: %s\n", serial_get_error(sp));
    }

    // 4. 关闭串口（释放资源）
    serial_close(sp);
    printf("Serial port closed.\n");

    return 0;
}
