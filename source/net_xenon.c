#include <string.h>
#include <lwip/tcp.h>
#include <network/network.h>
#include <time/time.h>
#include "net.h"

struct xfer { const char *req; char *out; size_t cap, len; int done, err, idle; };

int net_init(void) { network_init(); return 0; }

static err_t on_recv(void *arg, struct tcp_pcb *pcb, struct pbuf *p, err_t e) {
    struct xfer *x = arg;
    if (!p) { x->done = 1; return ERR_OK; }
    if (x->len + p->tot_len >= x->cap) x->err = x->done = 1;   /* too big */
    else x->len += pbuf_copy_partial(p, x->out + x->len, p->tot_len, 0);
    x->idle = 0;
    tcp_recved(pcb, p->tot_len);
    pbuf_free(p);
    return ERR_OK;
}
static err_t on_connect(void *arg, struct tcp_pcb *pcb, err_t e) {
    struct xfer *x = arg;
    if (tcp_write(pcb, x->req, strlen(x->req), TCP_WRITE_FLAG_COPY) != ERR_OK)
        x->err = x->done = 1;
    else tcp_output(pcb);
    return ERR_OK;
}
static void on_err(void *arg, err_t e) {      /* lwIP has already freed the pcb */
    struct xfer *x = arg; x->err = x->done = 2;
}

int net_exchange(const char *ip, int port, const char *req, char *out, size_t cap) {
    struct xfer x = { req, out, cap, 0, 0, 0, 0 };
    ip_addr_t addr;
    if (!ipaddr_aton(ip, &addr)) return -1;
    struct tcp_pcb *pcb = tcp_new();
    if (!pcb) return -1;
    tcp_arg(pcb, &x); tcp_recv(pcb, on_recv); tcp_err(pcb, on_err);
    if (tcp_connect(pcb, &addr, port, on_connect) != ERR_OK) { tcp_abort(pcb); return -1; }
    while (!x.done && x.idle++ < 10000) { network_poll(); mdelay(1); }
    if (x.err != 2) {
        tcp_arg(pcb, NULL); tcp_recv(pcb, NULL); tcp_err(pcb, NULL);
        if (x.err || !x.done || tcp_close(pcb) != ERR_OK) tcp_abort(pcb);
    }
    if (x.err || !x.done) return -1;
    out[x.len] = 0;
    return (int)x.len;
}
