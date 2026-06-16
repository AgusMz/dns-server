#include "../include/dns/socket.hpp"

#include <netinet/in.h> // std::sockaddr_in
#include <arpa/inet.h>  // std::inet_addr, std::htons
#include <unistd.h>     // std::close
#include <stdexcept>    // std::runtime_error
#include <sys/socket.h> // socket(), bind()
#include <cstdint>      // uint8_t, uint16_t
#include <string>       // std::string
#include <iostream>     // std::cout

dns::UdpSocket::UdpSocket(const std::string& ip, uint16_t port)
{
    std::cout << "[DEBUG] trying to open socket on IP " << ip << " and port " << port << std::endl;

    file_descriptor = socket(AF_INET, SOCK_DGRAM, 0);

    if (file_descriptor < 0) {
        throw std::runtime_error("error creating the socket.\n");
    }

    // Defining structure
    struct sockaddr_in address;
    address.sin_family        = AF_INET;                    // For IPv4
    address.sin_port          = htons(port);     // Translate the port to net language (Big Endian)
    address.sin_addr.s_addr   = inet_addr(ip.c_str());  // Translate 127.0.0.1 to byts

    int result = bind(file_descriptor, (struct sockaddr*)&address, sizeof(address));

    if (result < 0) {
        throw std::runtime_error("the port is occupied by another service\n");
    }
}

dns::UdpSocket::~UdpSocket()
{
    if (file_descriptor >= 0) {
        close(file_descriptor);     // Closing the socket
    }
}

void dns::UdpSocket::receive()
{
    uint8_t buffer[512];

    struct sockaddr_in client_address;
    socklen_t client_len = sizeof(client_address);

    ssize_t bytes_received = recvfrom(
        file_descriptor,        
        buffer,
        sizeof(buffer),
        0,
        (struct sockaddr*)&client_address,
        &client_len
    );

    if (bytes_received < 0) {
        throw std::runtime_error("error in the bytes reception.\n");
    }

    if (bytes_received > 0) {
        std::cout << "[DEBUG] Received " << bytes_received << " bytes!\n";
    }

    
}