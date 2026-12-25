# HTTP Server in C

A small web server I built to learn how sockets and HTTP work.

## What it does
- Serves a home page from `www/index.html`
- Has `/about` and `/contact` pages
- Returns 404 for unknown paths
- Handles several clients at once

## How to run (Linux or WSL)
```
gcc -Wall -Wextra -g server.c -o server
./server
```
Then open http://localhost:8080

## How it works
socket -> bind -> listen -> accept -> fork -> read -> write -> close

The server waits on port 8080. When a client connects, `accept` gives a new
socket and `fork` creates a child process for that client. The child reads the
request, picks a reply from the path and sends it. The parent goes back to
waiting.

## A problem I solved
One idle client blocked everyone because the server was stuck in `read`,
waiting for that client to send data. I fixed it by using `fork`, so each
client gets its own process.

## Limitations
- Reads each request with a single `read`
- Does not check the method, so POST is treated like GET
- HTML page must be smaller than 8 KB
- Cannot serve images or other files
- One process per client, which will not scale to many users
- No timeout for idle clients
