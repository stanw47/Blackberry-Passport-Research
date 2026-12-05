#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv)
{
    int x, y, fd, i;
    struct sockaddr_in sa;
    char b[64];
    if (argc < 3) {
        printf("usage: touchsend x y [action]\n");
        return 2;
    }
    x = atoi(argv[1]);
    y = atoi(argv[2]);
    fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) { perror("socket"); return 1; }
    memset(&sa, 0, sizeof(sa));
    sa.sin_family = AF_INET;
    sa.sin_port = htons(4462);
    sa.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    if (connect(fd, (struct sockaddr *)&sa, sizeof(sa)) != 0) {
        perror("connect");
        return 1;
    }
    for (i = 0; i < 3; i++) {
        int action = (i == 0) ? 0 : (i == 1 ? 2 : 1);
        int n = snprintf(b, sizeof(b), "T %d %d %d\n", x, y, action);
        if (send(fd, b, (size_t)n, 0) != n) { perror("send"); break; }
        usleep(120000);
    }
    close(fd);
    printf("touch %d %d sent\n", x, y);
    return 0;
}
