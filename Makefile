# Xbox 360 build (needs DEVKITXENON and the libxenon "libs" step)
ifeq ($(strip $(DEVKITXENON)),)
$(error Set DEVKITXENON first)
endif
include $(DEVKITXENON)/rules

SRC := source/main.c source/jellyfin.c source/net_xenon.c source/platform_xenon.c
CFLAGS = -std=gnu99 -O2 -Wall -DXENON $(MACHDEP) -I$(DEVKITXENON)/usr/include
LDFLAGS = $(MACHDEP) -T$(DEVKITXENON)/app.lds -L$(DEVKITXENON)/usr/lib -L$(DEVKITXENON)/xenon/lib/32

jellyfin360.elf32: $(SRC)
	xenon-gcc $(CFLAGS) $(SRC) $(LDFLAGS) -lfat -lxenon -lm -o jellyfin360.elf
	xenon-objcopy -O elf32-powerpc --adjust-vma 0x80000000 jellyfin360.elf $@
