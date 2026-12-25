#include <stdio.h>
#include <signal.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main(void) {
    // Create a TCP socket
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) { perror("socket"); return 1; }

    // Allow a quick restart on the same port
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    // Set the address and port
    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8080);

    // Claim the port and start listening
    if (bind(server_fd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        return 1;
    }
    if (listen(server_fd, 10) == -1) { perror("listen"); return 1; }
    printf("Listening on port 8080\n");

    signal(SIGCHLD, SIG_IGN);   // clean up finished children

    while (1) {
        int client_fd = accept(server_fd, NULL, NULL);
        if (client_fd == -1) { perror("accept"); continue; }

        // One child process per client
        pid_t pid = fork();
        if (pid == -1) { perror("fork"); close(client_fd); continue; }
        if (pid > 0) { close(client_fd); continue; }  // parent: wait for next client
        close(server_fd);                             // child: handle this client

        char buffer[4096];
        ssize_t n = read(client_fd, buffer, sizeof(buffer) - 1);
        if (n > 0) {
            buffer[n] = '\0';

            // Get the method and path from the request
            char method[8] = "", path[1024] = "";
            sscanf(buffer, "%7s %1023s", method, path);
            printf("Method: %s, Path: %s\n", method, path);

            const char *status = "200 OK";
            const char *type = "text/plain";
            const char *body;
            char page[8192];

            // Choose the reply
            if (strcmp(path, "/") == 0) {
                FILE *f = fopen("www/index.html", "r");
                if (f) {
                    size_t len = fread(page, 1, sizeof(page) - 1, f);
                    page[len] = '\0';
                    fclose(f);
                    body = page;
                    type = "text/html";
                } else {
                    status = "500 Internal Server Error";
                    body = "Could not read file";
                }
            } else if (strcmp(path, "/about") == 0) {
                body = "About: HTTP server written in C";
            } else if (strcmp(path, "/contact") == 0) {
                body = "Contact: Anubhav Tyagi";
            } else {
                status = "404 Not Found";
                body = "Page not found";
            }

            // Send the headers, then the body
            char header[256];
            snprintf(header, sizeof(header),
                     "HTTP/1.1 %s\r\n"
                     "Content-Type: %s\r\n"
                     "Content-Length: %zu\r\n"
                     "Connection: close\r\n"
                     "\r\n",
                     status, type, strlen(body));
            write(client_fd, header, strlen(header));
            write(client_fd, body, strlen(body));
        }
        close(client_fd);
        _exit(0);   // child is finished
    }
}

