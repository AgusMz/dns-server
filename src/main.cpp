#include "../include/dns/socket.hpp"

#include <iostream>     // std::cout, std::cin
#include <stdexcept>    // std::runtime_error

int main()
{
    std::cout << "Select a port: ";
    
    uint16_t port;

    std::cin >> port;

    try {
        dns::UdpSocket server("127.0.0.1", port);
        server.receive();
    } catch (const std::runtime_error& e) {
        std::cout << "[ERROR]: " << e.what() << "\n";
    }
}
