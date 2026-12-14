enum { KEY_NONE, KEY_UP, KEY_DOWN, KEY_OK, KEY_BACK, KEY_QUIT };
#ifdef XENON
#define CFG_PATH "uda0:/jellyfin.cfg"
#else
#define CFG_PATH "jellyfin.cfg"
#endif
void plat_init(void);
void plat_clear(void);
int plat_key(void);
void plat_fatal(const char *msg);
