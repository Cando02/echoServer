//
// Created by 30501 on 2026/4/25.
//
#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
using namespace std;

const int PORT = 8080;
const int BUFFER_SIZE = 1024;

int main(int argc,char* argv[]) {
    // 信箱 AddressFamilyInternet协议族为IPV4，SOCK_STREAM传输类型为字节流，0自动推导
    int serverFd = socket(AF_INET, SOCK_STREAM, 0);
    // setsockopt(serverFd,SOL_SOCKET,SO_REUSEADDR,(const char*)&PORT,sizeof(PORT));
    if (serverFd < 0) {
        perror("socket failed");
        return -1;  // 失败后直接退出
    }
    // 信件
    struct sockaddr_in serverAddr;
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = htonl(INADDR_ANY);
    if (bind(serverFd, (struct sockaddr*)&serverAddr, sizeof(serverAddr))==-1) {
        perror("bind failed");
        close(serverFd);
    }
    if (listen(serverFd,1024)==-1) {
        perror("listen failed");
        close(serverFd);
    }

    while (true) {
        struct sockaddr_in clientAddr;
        socklen_t clientAddrLen = sizeof(clientAddr);
        // 获取客户端 IP 和端口放入缓冲区
        int clientFd = accept(serverFd, (struct sockaddr*)&clientAddr,&clientAddrLen);
        if (clientFd==-1) {
            perror("accept failed");
        }
        char clientIP[64];
        char buffer[BUFFER_SIZE];
        // 从缓冲区获取客户端的IP,网络字节序转换为字符串
        cout<<"client ip:"
        <<inet_ntop(AF_INET, &clientAddr.sin_addr.s_addr, clientIP, sizeof(clientIP))
        <<" port:"
        <<htons(clientAddr.sin_port)
        <<endl;
        // 长连接
        while (true) {
            memset(buffer, 0, sizeof(buffer));  // 先清零
            int len = read(clientFd, buffer, BUFFER_SIZE-1);
            if (len<=0) {
                break;
            }
            buffer[len] = '\0';
            cout<<"client data:"<<buffer<<endl;
            if (strcmp(buffer,"Do you like C++?")==0) {
                strcpy(buffer,"Yes,I do.");
                len = write(clientFd, buffer, strlen(buffer));
            }else if (strcmp(buffer,"Why do you like C++?")==0) {
                strcpy(buffer,"Because I can use it to write programs.\n");
                write(clientFd, buffer, strlen(buffer));
                strcpy(buffer,"And you?\n");
                write(clientFd, buffer, strlen(buffer));
                break;
            }else {
                len = write(clientFd, buffer, len);
            }
            cout<<"client data len:"<<len<<endl;
        }
        close(clientFd);
    }
    close(serverFd);
}