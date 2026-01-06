// examples/cpp_example.cpp
#include <iostream>
#include <vector>
#include <string>
#include "serialpp.hpp"  // ← 你的 C++ 串口封装头文件

using namespace serial;  // 可选：避免写 serial::SerialPort

int main() {
    try {
        // 1. 打开串口（自动 RAII 管理）
        // 参数: 设备路径, 波特率, 数据位, 校验位, 停止位, 阻塞模式
        SerialPort sp("/dev/ttyUSB0", 115200, 8, 'N', 1, true);

        std::cout << "Serial port opened successfully.\n";

        // 2. 发送数据（方式1：std::vector）
        std::vector<uint8_t> tx_data = {0x01, 0x02, 0x03, 0x04};
        sp.write(tx_data);
        std::cout << "Sent " << tx_data.size() << " bytes.\n";

        // 3. 发送数据（方式2：原始缓冲区）
        const uint8_t cmd[] = "AT\r\n";
        sp.write(cmd, sizeof(cmd) - 1);  // -1 排除 '\0'
        std::cout << "Sent AT command.\n";

        // 4. 读取响应（默认读所有可用数据，超时 1000ms）
        auto rx_data = sp.read(1000);  // 返回 std::vector<uint8_t>
        if (!rx_data.empty()) {
            std::cout << "Received " << rx_data.size() << " bytes: ";
            for (uint8_t b : rx_data) {
                std::cout << std::hex << (int)b << " ";
            }
            std::cout << "\n";
        } else {
            std::cout << "No data received (timeout).\n";
        }

        // 5. 发送字符串（如果支持 write_string）
        // sp.write_string("Hello World!\r\n");

        // 6. 对象离开作用域时，自动调用 ~SerialPort()
        //    → 自动关闭串口，无需手动 close()

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return -1;
    }

    std::cout << "Done.\n";
    return 0;
}