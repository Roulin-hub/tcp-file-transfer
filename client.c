#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    FILE *fp;
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if(sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    if(connect(sock,
        (struct sockaddr*)&server_addr,
        sizeof(server_addr)) < 0) {
        perror("Connection failed");
        exit(1);
    }
    fp = fopen("sample.txt", "r");
    if(fp == NULL) {
        perror("File opening failed");
        exit(1);
    }
    int bytes_read;
    while((bytes_read =
        fread(buffer, 1, BUFFER_SIZE, fp)) > 0) {
        send(sock, buffer, bytes_read, 0);
    }
    printf("File Transfer Successful\n");
    fclose(fp);
    close(sock);
    return 0;
}
