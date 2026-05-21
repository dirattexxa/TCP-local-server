#include <iostream>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h> 
#include <cstring>


int main() {
    int client_fd = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8080);
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    if(client_fd <= 0) {
        std::cerr << "Error" << std::endl;
        return -1;
    }
    if (inet_pton(AF_INET, "127.0.0.1", & serv_addr.sin_addr) <= 0) {
        std::cerr << "Invalid address" << std::endl;
        return -1;
    }
    if(connect(client_fd,(struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        std::cerr << "Connection failed" << std::endl;
        return -1;
    }
    char buffer[1024] = {0};
    recv(client_fd, buffer, 1024, 0);
    std::cout << buffer << std::endl;

    while (true ) {
        std::string input;
        std::cout << "You: ";
        std::getline(std::cin, input);
        send(client_fd, input.c_str(), input.length(), 0);
        if(input == "exit") {
            break;
        }
        char reply[1024] = {0};
        recv(client_fd, reply, 1024, 0);
        std::cout << "Server: " << reply << std::endl;

    }
    close(client_fd);
    return 0;
    
}