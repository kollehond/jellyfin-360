#include <arpa/inet.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include "net.h"
int net_init(void) { return 0; }
int net_exchange(const char *ip, int port, const char *req, char *out, size_t cap) {
    struct sockaddr_in a = { .sin_family = AF_INET, .sin_port = htons(port) };
    if (inet_pton(AF_INET, ip, &a.sin_addr) != 1) return -1;
    int s = socket(AF_INET, SOCK_STREAM, 0);
    size_t len = 0; ssize_t n = -1;
    if (s >= 0 && !connect(s, (void *)&a, sizeof a) && send(s, req, strlen(req), 0) == (ssize_t)strlen(req))
        while (len < cap - 1 && (n = recv(s, out + len, cap - 1 - len, 0)) > 0) len += n;
    if (s >= 0) close(s);
    if (n != 0) return -1;
    out[len] = 0;
    return (int)len;
}
