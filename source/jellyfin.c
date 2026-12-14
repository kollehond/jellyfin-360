#include <stdio.h>
#include <stdlib.h>
#include "json.h"
#include "jellyfin.h"
#include "net.h"

static char resp[1024 * 1024];

/* HTTP/1.0 keeps the server from using chunked replies. */
static const char *http(const struct server *s, const char *method, const char *path, const char *body) {
    char req[2048], tok[160] = "";
    if (s->token[0]) snprintf(tok, sizeof tok, ", Token=\"%s\"", s->token);
    int n = snprintf(req, sizeof req,
        "%s %s HTTP/1.0\r\nHost: %s:%d\r\n"
        "Authorization: MediaBrowser Client=\"Jellyfin 360\", Device=\"Xbox 360\", "
        "DeviceId=\"xenon-1\", Version=\"0.1\"%s\r\n"
        "Content-Type: application/json\r\nContent-Length: %zu\r\n\r\n%s",
        method, path, s->ip, s->port, tok, strlen(body), body);
    if (n >= (int)sizeof req) return NULL;
    if (net_exchange(s->ip, s->port, req, resp, sizeof resp) < 0) return NULL;
    char *sp = strchr(resp, ' '), *b = strstr(resp, "\r\n\r\n");
    if (!sp || !b || atoi(sp + 1) != 200) return NULL;
    return b + 4;
}

static void escape(const char *in, char *out, size_t cap) {
    size_t i = 0;
    for (; *in && i + 3 < cap; in++) {
        if (*in == '"' || *in == '\\') out[i++] = '\\';
        out[i++] = *in;
    }
    out[i] = 0;
}

int jf_login(struct server *s, const char *name, const char *password) {
    char u[256], p[256], body[600];
    escape(name, u, sizeof u); escape(password, p, sizeof p);
    snprintf(body, sizeof body, "{\"Username\":\"%s\",\"Pw\":\"%s\"}", u, p);
    s->token[0] = 0;
    const char *j = http(s, "POST", "/Users/AuthenticateByName", body);
    if (!j) return -1;
    json_str(json_get(j, "AccessToken"), s->token, sizeof s->token);
    json_str(json_get(json_get(j, "User"), "Id"), s->user, sizeof s->user);
    return s->token[0] && s->user[0] ? 0 : -1;
}

int jf_list(const struct server *s, const char *parent, struct item *items) {
    char path[256];
    if (parent) snprintf(path, sizeof path, "/Items?userId=%s&parentId=%s&sortBy=SortName&limit=%d",
                         s->user, parent, MAX_ITEMS);
    else snprintf(path, sizeof path, "/UserViews?userId=%s", s->user);
    const char *a = json_get(http(s, "GET", path, ""), "Items");
    if (!a || *a != '[') return -1;
    int n = 0;
    for (a = ws(a + 1); *a == '{' && n < MAX_ITEMS; a = ws(skip(a)), n++) {
        struct item *it = &items[n];
        json_str(json_get(a, "Id"), it->id, sizeof it->id);
        json_str(json_get(a, "Name"), it->name, sizeof it->name);
        json_str(json_get(a, "Type"), it->type, sizeof it->type);
        const char *f = json_get(a, "IsFolder");
        it->folder = f && *f == 't';
    }
    return n;
}

/* Ask the server to transcode to something the 360 has a chance of decoding. */
void jf_stream_url(const struct server *s, const char *id, char *out, int cap) {
    snprintf(out, cap, "http://%s:%d/Videos/%s/stream.ts?mediaSourceId=%s&videoCodec=h264"
        "&profile=baseline&maxWidth=1280&maxHeight=720&videoBitRate=4000000"
        "&audioCodec=aac&audioChannels=2&ApiKey=%s", s->ip, s->port, id, id, s->token);
}
