//
// Created by 30501 on 2026/4/25.
//
#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <signal.h>
using namespace std;
#define PORT 8080
#define SERVER_IP "127.0.0.1"
int main(int argc, char *argv[]) {
    // 忽略SIGPIPE 信号，防止写入终止
    signal(SIGPIPE, SIG_IGN);
    int clientFd = socket(AF_INET, SOCK_STREAM, 0);
    if (clientFd < 0) {
        perror("socket failed");
        exit(1);
    }
    struct sockaddr_in server;
    memset(&server, '\0', sizeof(server));
    server.sin_family = AF_INET;
    inet_pton(AF_INET, SERVER_IP, &server.sin_addr);
    server.sin_port = htons(PORT);
    struct sockaddr_in client;
    memset(&client, '\0', sizeof(client));
    // 连接服务端
    connect(clientFd, (struct sockaddr*)&server, sizeof(server));
    // 开始交互
    cout << "=== Echo Client ===" << endl;
    cout << "Starting conversation with server..." << endl;
    char buffer[1024];
    while (true) {
        cout<<"input:";
        cin.getline(buffer,sizeof(buffer));
        if (strcmp(buffer,"quit") == 0 || strcmp(buffer,"exit") == 0) {
            break;
        }
        write(clientFd, buffer, strlen(buffer));
        int n = read(clientFd, buffer, sizeof(buffer)-1);
        while (n<=0) {
            // 重连
            perror("connect failed");
            close(clientFd);
            clientFd = socket(AF_INET, SOCK_STREAM, 0);
            if (clientFd < 0) {
                perror("socket failed");
                exit(1);
            }
            if (connect(clientFd, (struct sockaddr*)&server, sizeof(server)) < 0) {
                perror("connect failed");
                exit(1);
            }
            cout<<"reconnected successfully"<<endl;
            write(clientFd, buffer, strlen(buffer));
            n = read(clientFd, buffer, sizeof(buffer)-1);
        }

        buffer[n] = '\0';
        char* token = strtok(buffer, "\n");
        while (token != NULL) {
            cout << "server: " << token << endl;
            token = strtok(NULL, "\n");
        }
    }
    close(clientFd);
}