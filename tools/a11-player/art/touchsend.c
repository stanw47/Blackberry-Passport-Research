#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

int main(int argc, char **argv)
{
    struct sockaddr_in sa;
    char b[64];
    int x = argc > 1 ? atoi(argv[1]) : 640;
    int y = argc > 2 ? atoi(argv[2]) : 360;
    int a = argc > 3 ? atoi(argv[3]) : 0;
    int fd, n;
    fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) {
        perror("socket");
        return 1;
    }
    memset(&sa, 0, sizeof(sa));
    sa.sin_family = AF_INET;
    sa.sin_port = htons(4462);
    sa.sin_addr.s_addr = htonl(0x7f000001);
    if (connect(fd, (struct sockaddr *)&sa, sizeof(sa)) != 0) {
        perror("connect");
        close(fd);
        return 2;
    }
    n = snprintf(b, sizeof(b), "T %d %d %d\n", x, y, a);
    if (write(fd, b, (size_t)n) != n) {
        perror("write");
        close(fd);
        return 3;
    }
    close(fd);
    printf("sent %s", b);
    return 0;
}
