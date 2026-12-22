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
    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8080);

    if (bind(server_fd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        return 1;
    }
    printf("Bound to port 8080\n");
    // 4. listen()
    if (listen(server_fd, 10) == -1) {
        perror("listen");
        return 1;
    }
    printf("Listening on port 8080\n");
    pause();   // temporary: keeps the server running
    // 5. loop forever:
    //      accept()
    //      read() the request into a buffer and print it
    //      write() the HTTP response
    //      close() the client socket

    return 0;
}
