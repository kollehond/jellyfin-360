#include <stdio.h>
#include "platform.h"
void plat_init(void) {}
void plat_clear(void) { puts("----"); }
int plat_key(void) {   /* w/s move, e open, b back, q quit; then Enter */
    for (int c; (c = getchar()) != EOF;) {
        if (c == 'w') return KEY_UP;
        if (c == 's') return KEY_DOWN;
        if (c == 'e') return KEY_OK;
        if (c == 'b') return KEY_BACK;
        if (c == 'q') return KEY_QUIT;
    }
    return KEY_QUIT;
}
void plat_fatal(const char *msg) { puts(msg); }
