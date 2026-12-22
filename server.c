#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main(void) {
    // 1. socket(): create a TCP socket (AF_INET, SOCK_STREAM)
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("socket");
        return 1;
    }
    printf("Socket created, fd = %d\n", server_fd);
    // 2. fill a struct sockaddr_in: family, address, port 8080
    //    hint: look up htons() and INADDR_ANY

    // 3. bind()

    // 4. listen()

    // 5. loop forever:
    //      accept()
    //      read() the request into a buffer and print it
    //      write() the HTTP response
    //      close() the client socket

    return 0;
}
