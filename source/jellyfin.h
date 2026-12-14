#ifndef JELLYFIN_H
#define JELLYFIN_H
#define MAX_ITEMS 100
struct server { char ip[64]; int port; char token[128], user[64]; };
struct item { char id[64], name[96], type[32]; int folder; };
int jf_login(struct server *s, const char *name, const char *password);
/* parent == NULL lists the user's libraries. Returns item count or -1. */
int jf_list(const struct server *s, const char *parent, struct item *items);
void jf_stream_url(const struct server *s, const char *id, char *out, int cap);
#endif
