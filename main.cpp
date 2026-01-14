#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>

#pragma comment(lib, "Ws2_32.lib")

std::string load_file(const std::string& path) {
    std::ifstream file(path, std::ios::binary);
    if (!file.is_open()) {
        return "";
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

int main() {
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "WSAStartup failed" << std::endl;
        return 1;
    }

    SOCKET server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == INVALID_SOCKET) {
        std::cerr << "Socket creation failed" << std::endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    if (bind(server_socket, (sockaddr*)&server_addr, sizeof(server_addr)) == SOCKET_ERROR) {
        std::cerr << "Bind failed" << std::endl;
        closesocket(server_socket);
        WSACleanup();
        return 1;
    }

    if (listen(server_socket, SOMAXCONN) == SOCKET_ERROR) {
        std::cerr << "Listen failed" << std::endl;
        closesocket(server_socket);
        WSACleanup();
        return 1;
    }

    std::cout << "Server is listening on port 8080..." << std::endl;

    while (true) {
        SOCKET client_socket = accept(server_socket, nullptr, nullptr);
        if (client_socket == INVALID_SOCKET) {
            std::cerr << "Accept failed" << std::endl;
            continue;
        }

        char buffer[4096];
        int bytes_received = recv(client_socket, buffer, sizeof(buffer) - 1, 0);

        if (bytes_received > 0) {
            buffer[bytes_received] = '\0';
            std::string request(buffer);

            std::stringstream ss(request);
            std::string method, url, version;
            ss >> method >> url >> version;

            std::string response;

            if (method == "GET") {
                if (url == "/") {
                    url = "/index.html";
                }

                std::string file_path = url.substr(1);
                std::string content = load_file(file_path);

                if (!content.empty()) {
                    std::cout << "200 OK: " << file_path << std::endl;
                    response = "HTTP/1.1 200 OK\r\n";
                    response += "Content-Type: text/html\r\n";
                    response += "Content-Length: " + std::to_string(content.size()) + "\r\n";
                    response += "\r\n";
                    response += content;
                } else {
                    std::cout << "404 Not Found: " << file_path << std::endl;
                    std::string not_found_msg = "File Not Found";
                    response = "HTTP/1.1 404 Not Found\r\n";
                    response += "Content-Type: text/plain\r\n";
                    response += "Content-Length: " + std::to_string(not_found_msg.size()) + "\r\n";
                    response += "\r\n";
                    response += not_found_msg;
                }
            } else {
                std::cout << "405 Method Not Allowed: " << method << std::endl;
                std::string body = "Method Not Allowed";
                response = "HTTP/1.1 405 Method Not Allowed\r\n";
                response += "Content-Type: text/plain\r\n";
                response += "Content-Length: " + std::to_string(body.size()) + "\r\n";
                response += "\r\n";
                response += body;
            }

            send(client_socket, response.c_str(), response.size(), 0);
        }

        closesocket(client_socket);
    }

    closesocket(server_socket);
    WSACleanup();
    return 0;
}