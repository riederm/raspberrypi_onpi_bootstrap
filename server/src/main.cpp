#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cerrno>
#include <cstring>
#include <iostream>
#include <string>

namespace {
constexpr int kDefaultPort = 5555;
constexpr int kBacklog = 8;
constexpr size_t kBufferSize = 1024;
}  // namespace

int main(int argc, char** argv) {
    int port = kDefaultPort;
    if (argc >= 2) {
        port = std::stoi(argv[1]);
    }

    int server_fd = ::socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        std::cerr << "socket: " << std::strerror(errno) << "\n";
        return 1;
    }

    int opt = 1;
    ::setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);

    if (::bind(server_fd, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
        std::cerr << "bind: " << std::strerror(errno) << "\n";
        ::close(server_fd);
        return 1;
    }

    if (::listen(server_fd, kBacklog) < 0) {
        std::cerr << "listen: " << std::strerror(errno) << "\n";
        ::close(server_fd);
        return 1;
    }

    std::cout << "server listening on port " << port << std::endl;

    while (true) {
        sockaddr_in client_addr{};
        socklen_t client_len = sizeof(client_addr);
        int client_fd = ::accept(server_fd, reinterpret_cast<sockaddr*>(&client_addr), &client_len);
        if (client_fd < 0) {
            std::cerr << "accept: " << std::strerror(errno) << "\n";
            continue;
        }

        char ip[INET_ADDRSTRLEN];
        ::inet_ntop(AF_INET, &client_addr.sin_addr, ip, sizeof(ip));
        std::cout << "client connected: " << ip << std::endl;

        char buffer[kBufferSize];
        ssize_t n;
        while ((n = ::recv(client_fd, buffer, sizeof(buffer), 0)) > 0) {
            ::send(client_fd, buffer, static_cast<size_t>(n), 0);
        }

        ::close(client_fd);
        std::cout << "client disconnected" << std::endl;
    }
}
