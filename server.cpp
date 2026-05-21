#include <iostream>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <cstring>
#include <thread>


void handle_client(int client_fd) {
    const char* welcome_msg = "Welcome my friend\n";
    send(client_fd, welcome_msg, strlen(welcome_msg), 0);

    while (true) {
        char buffer[1024] = {0};
        ssize_t bytes_received = recv(client_fd, buffer, 1024, 0);

        if (bytes_received <= 0) {
            std::cout << "Client disconnected!" << std::endl;
            close(client_fd);
            return; 
        }

        if (strncmp(buffer, "exit", 4) == 0) {
            send(client_fd, "Goodbye\n", 8, 0);
            close(client_fd);
            return; 
        }

        std::cout << "Received: " << buffer << std::endl;
        send(client_fd, "Command accepted\n", 17, 0);
    }
}

int main() {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        std::cerr << "Error socket" << std::endl;
        return -1;
    }

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_fd, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        std::cerr << "Error bind" << std::endl;
        close(server_fd);
        return 1;
    }

    if (listen(server_fd, 3) < 0) {
        std::cerr << "Listen error" << std::endl;
        close(server_fd);
        return 1;
    }

    std::cout << "OK TCP-server running on port 8080. Waiting.\n" << std::endl;

    while (true) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        
        int client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &client_len);
        if (client_fd < 0) {
            std::cerr << "Error client accept" << std::endl;
            continue;
        }

        std::cout << "Client connected" << std::endl;
        
        std::thread(handle_client, client_fd).detach();
    }

    close(server_fd);
    return 0;
}