#ifndef NET_H
#define NET_H
#include <stddef.h>
int net_init(void);
/* Send req to an IPv4 host, read until the server closes. Returns bytes or -1. */
int net_exchange(const char *ip, int port, const char *req, char *out, size_t cap);
#endif
