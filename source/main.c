#include <stdio.h>
#include <string.h>
#include "jellyfin.h"
#include "net.h"
#include "platform.h"

static struct item items[MAX_ITEMS];

int main(void) {
    struct server s = { .port = 8096 };
    char user[64] = "", pass[128] = "", stack[16][64];
    int depth = 0, sel = 0, n;

    plat_init();
    FILE *f = fopen(CFG_PATH, "r");
    if (!f || fscanf(f, "%63s %d", s.ip, &s.port) != 2 || !fgets(user, sizeof user, f)
        || !fgets(user, sizeof user, f)) { plat_fatal("Cannot read " CFG_PATH); return 1; }
    if (!fgets(pass, sizeof pass, f)) pass[0] = 0;
    fclose(f);
    user[strcspn(user, "\r\n")] = 0; pass[strcspn(pass, "\r\n")] = 0;

    net_init();
    if (jf_login(&s, user, pass)) { plat_fatal("Sign-in failed"); return 1; }

    for (;;) {
        n = jf_list(&s, depth ? stack[depth - 1] : NULL, items);
        if (n < 0) { plat_fatal("Could not load list"); return 1; }
        for (sel = 0;;) {
            plat_clear();
            printf("Jellyfin 360   A: open  B: back  Start: quit\n\n");
            for (int i = sel / 20 * 20; i < n && i < sel / 20 * 20 + 20; i++)
                printf("%c %s%s\n", i == sel ? '>' : ' ', items[i].name, items[i].folder ? "/" : "");
            if (!n) printf("  (empty)\n");
            int k = plat_key();
            if (k == KEY_QUIT) return 0;
            if (k == KEY_UP && sel > 0) sel--;
            if (k == KEY_DOWN && sel < n - 1) sel++;
            if (k == KEY_BACK && depth) { depth--; break; }
            if (k == KEY_OK && n) {
                if (items[sel].folder && depth < 16) { strcpy(stack[depth++], items[sel].id); break; }
                char url[512];
                jf_stream_url(&s, items[sel].id, url, sizeof url);
                plat_clear();
                printf("Playback is not implemented yet. Stream URL:\n\n%s\n\nPress a button.\n", url);
                plat_key();
            }
        }
    }
}
