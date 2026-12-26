#include <cerrno>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#define IP_ADDRESS "172.16.136.1" //VMWARE IP
#define PORT_UDS 13400 // DIAGNOSTIC UDS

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
    const int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        std::cerr << "socket failed\n";
        return 1;
    }

    sockaddr_in server_address{};
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = htonl(INADDR_ANY); // Any Ip can send, only use port
    server_address.sin_port = htons(PORT_UDS); // DIAGNOSTIC UDS

    if (bind(server_socket, reinterpret_cast<sockaddr*>(&server_address),
             sizeof(server_address)) < 0) {
        std::cerr << "bind failed: " << std::strerror(errno) << '\n';
        close(server_socket);
        return 1;
    }
    if (listen(server_socket, 5) < 0) {
        std::cerr << "listen failed: " << std::strerror(errno) << '\n';
        close(server_socket);
        return 1;
    }

    std::cout << "Listening on port 13400...\n";
    std::uint8_t buffer[1024];
    for (;;) {
        int client_socket;
        do {
            client_socket = accept(server_socket, nullptr, nullptr);
        } while (client_socket < 0 && errno == EINTR);
        if (client_socket < 0) {
            std::cerr << "accept failed: " << std::strerror(errno) << '\n';
            close(server_socket);
            return 1;
        }

        std::cout << "Client connected.\n";
        for (;;) {
            const ssize_t count = recv(client_socket, buffer, sizeof(buffer), 0);
            if (count == 0) break;
            if (count < 0 && errno == EINTR) continue;
            if (count < 0) {
                std::cerr << "recv failed: " << std::strerror(errno) << '\n';
                break;
            }
            std::cout << "Received bytes: ";
            for (ssize_t i = 0; i < count; ++i) {
                std::cout << std::hex << static_cast<int>(buffer[i]) << ' ';
            }
            std::cout << std::dec << '\n';
            if (!send_all(client_socket, buffer, static_cast<std::size_t>(count))) {
                std::cerr << "send failed: " << std::strerror(errno) << '\n';
                break;
            }
        }
        std::cout << "Client disconnected; waiting for next client.\n";
        close(client_socket);
    }
}
