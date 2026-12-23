extern int _sceSifSendCmd(int, int, void *, int, void *, void *, int);

int sceSifSendCmd(int cmd, void *packet, int packet_size, void *src, void *dest, int size)
{
    return _sceSifSendCmd(cmd, 0, packet, packet_size, src, dest, size);
}
