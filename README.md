# Jellyfin 360 (early prototype)

A native libxenon client for Jellyfin, inspired by jellyfin-desktop. It shares no
code with it: Qt WebEngine and libmpv are not available on libxenon.

## Status
- Sign-in, library and folder browsing: tested on a PC against a mock server only.
- Xbox 360 layer (`net_xenon.c`, `platform_xenon.c`, `Makefile`): **never compiled or run**.
- Video/audio playback: **not implemented** (a stream URL is shown).
- Plain HTTP and numeric IPv4 only. First 100 items per folder.

## Use
Needs a JTAG/RGH console with XeLL and wired Ethernet.
Put `jellyfin.cfg` on a FAT USB drive, three lines:

    192.168.1.10 8096
    username
    password

The password is stored in plain text, so use a dedicated low-privilege account.
Build with `make`, or `make -f Makefile.host` to try it on a PC.

## Next: playback
FFmpeg H.264/AAC decode on separate hardware threads, Xenos YUV shader, audio DMA.
Study xmplayer (LibXenonProject/xmplayer) and Xenonlight (roderick-neuhoff/Xenonlight).

## License
GPL-2.0, as upstream. Not affiliated with the Jellyfin project.
