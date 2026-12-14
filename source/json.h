/* Tiny read-only JSON walker; values are pointers into the response text. */
#include <string.h>
static const char *ws(const char *p) { while (*p && strchr(" \t\r\n,:", *p)) p++; return p; }
static const char *skip(const char *p) {
    int depth = 0;
    p = ws(p);
    do {
        if (*p == '"') { for (p++; *p && *p != '"'; p++) if (*p == '\\' && p[1]) p++; }
        else if (*p == '{' || *p == '[') depth++;
        else if (*p == '}' || *p == ']') depth--;
        else if (!depth) { while (*p && !strchr(",:}] \r\n\t", *p)) p++; return p; }
        if (*p) p++;
    } while (*p && depth > 0);
    return p;
}
/* Value of key at the top level of object o, or NULL. */
static const char *json_get(const char *o, const char *key) {
    if (!o || *(o = ws(o)) != '{') return NULL;
    size_t n = strlen(key);
    for (o = ws(o + 1); *o == '"'; o = ws(skip(o))) {
        const char *k = o + 1;
        o = ws(skip(o));
        if (!strncmp(k, key, n) && k[n] == '"') return o;
    }
    return NULL;
}
/* Copy a string as printable ASCII (the libxenon console has no Unicode). */
static void json_str(const char *v, char *out, size_t cap) {
    size_t i = 0;
    if (v && *v == '"')
        for (v++; *v && *v != '"' && i + 1 < cap; v++) {
            unsigned char c = *v;
            if (c == '\\' && v[1]) {
                c = *++v;
                if (c == 'u') { c = '?'; for (int j = 0; j < 4 && v[1]; j++) v++; }
                else if (c == 'n' || c == 't') c = ' ';
            } else if (c >= 0x80) { while ((v[1] & 0xC0) == 0x80) v++; c = '?'; }
            out[i++] = c;
        }
    out[i] = 0;
}
