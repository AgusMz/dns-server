#pragma once
#include <string>       // std::string
#include <cstdint>      // uint8_t, uint16_t

namespace dns
{
    class UdpSocket 
    {
        private:
            int file_descriptor;        // Save the output number of socket() (Linux) -> 1 or -1

        public:
            UdpSocket(const std::string& ip, uint16_t port);

            ~UdpSocket();     

            UdpSocket(const UdpSocket&) = delete;
            UdpSocket& operator = (const UdpSocket&) = delete;

            void receive();
    };
}   // namespace dns