// Group 4 - Application #4: Client
// Usage: ./client_app <Proxy IP Address> <Proxy Port>
#include "socket_utils.h"
#include "input_utils.h"
#include <iostream>
#include <string>
#include <cstdlib>

int main(int argc, char* argv[]) {
    if (!start_socket_library()) return 1;
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " <Proxy IP Address> <Proxy Port>\n";
        stop_socket_library(); return 1;
    }
    int proxy_port = std::atoi(argv[2]);
    std::string proxy_ip = argv[1];
    if (!ipv4_ok(proxy_ip) || !port_ok(proxy_port)) {
        std::cerr << "Invalid Proxy IP address or port.\n";
        stop_socket_library(); return 1;
    }

    while (true) {
        std::cout << "\n1. Domain -> IP\n2. IP -> Domain\n3. Exit\nChoice: ";
        int choice;
        if (!(std::cin >> choice)) break;
        if (choice == 3) break;
        if (choice != 1 && choice != 2) { std::cout << "Invalid choice.\n"; continue; }
        std::string key;
        std::cout << (choice == 1 ? "Enter domain: " : "Enter IP: ");
        std::cin >> key;
        uint32_t type = static_cast<uint32_t>(choice);
        if (!lookup_key_ok(type, key)) { std::cout << "Invalid lookup input.\n"; continue; }

        socket_handle sock = connect_to_host(proxy_ip, static_cast<uint16_t>(proxy_port));
        if (sock == INVALID_SOCKET_HANDLE) { std::cerr << "Cannot connect to Proxy Server.\n"; continue; }
        bool ok = send_message(sock, type, key);
        WireMessage response{};
        if (ok) ok = receive_message(sock, response);
        if (!ok) std::cerr << "Communication failure.\n";
        else if (response.type == RESP_OK) std::cout << "Response Type 3: " << response.text << "\n";
        else if (response.type == RESP_ERROR) std::cout << "Response Type 4: " << response.text << "\n";
        else std::cout << "Unexpected response type: " << response.type << "\n";
        shutdown(sock, SHUTDOWN_BOTH);
        CLOSE_SOCKET(sock);
    }
    stop_socket_library();
    return 0;
}
