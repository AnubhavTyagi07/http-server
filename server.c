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
    // 5. loop forever:
    //      accept()
    //      read() the request into a buffer and print it
    //      write() the HTTP response
    //      close() the client socket
    while (1) {
        int client_fd = accept(server_fd, NULL, NULL);
        if (client_fd == -1) {
            perror("accept");
            continue;
        }

        char buffer[4096];
        ssize_t n = read(client_fd, buffer, sizeof(buffer) - 1);
        if (n > 0) {
            buffer[n] = '\0';
            printf("%s\n", buffer);

            const char *response =
                "HTTP/1.1 200 OK\r\n"
                "Content-Type: text/plain\r\n"
                "Content-Length: 5\r\n"
                "\r\n"
                "Hello";
            write(client_fd, response, strlen(response));        }
        close(client_fd);
    }
    return 0;
}
