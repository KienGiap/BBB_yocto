#include <arpa/inet.h>
#include <cerrno>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <sstream>
#include <string>
#include <sys/socket.h>
#include <unistd.h>
#include <vector>
///////////////////////////MACOS SIDE///////////////////////////////////////
// Use this file on macos, change IP, and run.
#define IP_ADDRESS "172.16.136.138"
#define PORT 13400 // DIAGNOSTIC UDS

bool send_all(int socket_fd, const std::uint8_t* data, std::size_t size)
{
    std::size_t sent = 0;
    while (sent < size) {
        const ssize_t count = send(socket_fd, data + sent, size - sent, 0);
        if (count < 0 && errno == EINTR) continue;
        if (count <= 0) return false;
        sent += static_cast<std::size_t>(count);
    }
    return true;
}

int main()
{
    const int client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket < 0) {
        std::cerr << "socket failed\n";
        return 1;
    }

    sockaddr_in server_address{};
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(13400);
    server_address.sin_addr.s_addr = inet_addr(IP_ADDRESS);

    if (connect(client_socket, reinterpret_cast<sockaddr*>(&server_address),
                sizeof(server_address)) < 0) {
        std::cerr << "connect failed: " << std::strerror(errno) << '\n';
        close(client_socket);
        return 1;
    }

    std::cout << "Enter hex bytes separated by spaces (example: 0a ff 20): ";
    std::string line;
    std::getline(std::cin, line);

    std::istringstream input(line);
    std::vector<std::uint8_t> bytes;
    unsigned int value;
    while (input >> std::hex >> value) {
        bytes.push_back(static_cast<std::uint8_t>(value));
    }

    if (!send_all(client_socket, bytes.data(), bytes.size())) {
        std::cerr << "send failed: " << std::strerror(errno) << '\n';
        close(client_socket);
        return 1;
    }
    shutdown(client_socket, SHUT_WR);

    std::cout << "Echo received: ";
    std::uint8_t buffer[1024];
    for (;;) {
        const ssize_t count = recv(client_socket, buffer, sizeof(buffer), 0);
        if (count == 0) break;
        if (count < 0 && errno == EINTR) continue;
        if (count < 0) {
            std::cerr << "\nrecv failed: " << std::strerror(errno) << '\n';
            close(client_socket);
            return 1;
        }
        for (ssize_t i = 0; i < count; ++i) {
            std::cout << std::hex << static_cast<int>(buffer[i]) << ' ';
        }
    }
    std::cout << '\n';

    close(client_socket);
    return 0;
}
