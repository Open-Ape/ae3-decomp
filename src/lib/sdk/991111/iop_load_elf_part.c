#include "common.h"
typedef struct { u32 entry, gp; char path[252], section[252]; } ElfRequest;
typedef struct { u32 entry, gp; } ExecInfo;
extern ElfRequest elf __asm__("D_0076D980");
extern char client[] __asm__("D_0076DB80");
int _lf_bind(void);
int func_0043E3E0(void);
int sceSifCallRpc(void *, u32, u32, void *, int, void *, int, void *, void *);
char *strncpy(char *, const char *, u32);
int _sceSifLoadElfPart(const char *path, const char *section, ExecInfo *info, int function)
{
    if (_lf_bind() < 0)
        return -0x10000;
    if (func_0043E3E0())
        return -0x10004;
    strncpy(elf.path, path, 252);
    elf.path[251] = 0;
    strncpy(elf.section, section, 252);
    elf.section[251] = 0;
    if (sceSifCallRpc(client, function, 0, &elf, 512, &elf, 16, 0, 0) < 0)
        return -0x10001;
    if (!elf.entry)
        return -0x10003;
    info->entry = elf.entry;
    info->gp = elf.gp;
    return 0;
}
