#include "common.h"
#include "m2c_macros.h"

typedef struct { u128 lo, hi; } Name;

Name Octaword_fromText(const char *);
void Entity_construct_base(void *, const char *, s32, const Name *, s32);
void Entity_kill(void *);
u8 func_00288498(s32, s32, s32);
const char *func_00207F78(void);
void *_Znwj(u32);
void func_0038BF50(void *);
void func_0038BF68(void *, s32, s32);
s32 func_0038FCC4(void *, const char *, const char *, const char *);
void *memset(void *, int, u32);
char *strcat(char *, const char *);
extern void *D_006A3320;
extern char boss_Cutin_vtable[];
extern u32 D_006B9A18[];

void boss_Cutin_construct_base(void *self, const char *name, u8 flag, f32 time)
{
    /* The name and the later path both occupy the first 32 bytes of the frame. */
    union { Name key; char path[32]; } local;

    local.key = Octaword_fromText("Cutin");
    Entity_construct_base(self, "boss::Cutin", 0x70, &local.key, 1);
    M2C_FIELD(self, f32 *, 0x60) = time;
    M2C_FIELD(self, u8 *, 0x64) = flag;
    M2C_FIELD(self, void **, 0) = boss_Cutin_vtable;
    M2C_FIELD(self, void **, 0x58) = boss_Cutin_vtable + 0x3C;
    M2C_FIELD(self, u8 *, 0x65) = 0;
    M2C_FIELD(self, u8 *, 0x66) = 0;
    if (!func_00288498(19, 24, 24)) {
        M2C_FIELD(self, f32 *, 0x60) = 2000.0f;
        Entity_kill(self);
        M2C_FIELD(self, void **, 0x5C) = NULL;
    } else {
        void *handle;
        /* D_006B9A18 contains the stage path prefix and its terminator. */
        __builtin_memcpy(local.path, D_006B9A18, 7);
        memset(local.path + 7, 0, 25);
        strcat(local.path, func_00207F78());
        handle = _Znwj(20);
        func_0038BF50(handle);
        M2C_FIELD(self, void **, 0x5C) = handle;
        if (!D_006A3320)
            D_006A3320 = _Znwj(1);
        func_0038BF68(M2C_FIELD(self, void **, 0x5C),
                      func_0038FCC4(D_006A3320, name, local.path, "character"), 19);
    }
}
