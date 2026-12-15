#include <iostream>
#include <winsock2.h>
#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsaData;
    int code = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (code != 0) {
        std::cout << "ERORR WHILE INITIOLIZING WINSOCK2" << std::endl;
        return 1;
    }

    WSACleanup();
    std::cout << "SUCCESSFULY INITIOLIZED WINSOCK2" << std::endl;
    return 0;
}