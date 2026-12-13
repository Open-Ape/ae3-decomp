extern int sceMcOpen(int port, int slot, const char *path, int flags);
extern int pendingCommand __asm__("D_0069E608");

int func_004138D8(int port, int slot, const char *path)
{
    int result = sceMcOpen(port, slot, path, 0x40);
    if (result == 0)
        pendingCommand = 11;
    return result;
}
