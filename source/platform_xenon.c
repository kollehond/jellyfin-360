#include <stdio.h>
#include <console/console.h>
#include <diskio/ata.h>
#include <input/input.h>
#include <libfat/fat.h>
#include <time/time.h>
#include <usb/usbmain.h>
#include <xenon_soc/xenon_power.h>
#include <xenos/xenos.h>
#include "platform.h"

void plat_init(void) {
    xenon_make_it_faster(XENON_SPEED_FULL);
    xenos_init(VIDEO_MODE_AUTO);
    console_init();
    usb_init();
    for (int i = 0; i < 2000; i++) { usb_do_poll(); mdelay(1); }
    xenon_ata_init();
    fatInitDefault();
}
void plat_clear(void) { console_clrscr(); }
int plat_key(void) {
    static struct controller_data_s old;
    for (;;) {
        struct controller_data_s c;
        usb_do_poll();
        if (get_controller_data(&c, 0)) {
            int k = c.up && !old.up ? KEY_UP : c.down && !old.down ? KEY_DOWN
                  : c.a && !old.a ? KEY_OK : c.b && !old.b ? KEY_BACK
                  : c.start && !old.start ? KEY_QUIT : KEY_NONE;
            old = c;
            if (k) return k;
        }
        mdelay(10);
    }
}
void plat_fatal(const char *msg) { printf("%s\nPress a button to exit.\n", msg); plat_key(); }
