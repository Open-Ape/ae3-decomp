#include "common.h"
#include "m2c_macros.h"

/* Warning: missing "jr $ra" in last block of func_00626C34 (initial). */
/* Warning: missing "jr $ra" in last block of func_0062702C (initial). */
/* Warning: missing "jr $ra" in last block of func_006270C8 (initial). */
/* Warning: missing "jr $ra" in last block of func_006274EC (initial). */
/* Warning: missing "jr $ra" in last block of func_006277C8 (initial). */
M2C_UNK free();                                     /* extern */
M2C_UNK func_00100000();                            /* extern */
M2C_UNK func_00415828();                   /* extern */
M2C_UNK func_00415988();                   /* extern */
M2C_UNK func_004159F8();                   /* extern */
M2C_UNK func_00416420();                      /* extern */
M2C_UNK func_0041A3B0();                      /* extern */
M2C_UNK func_00426670();                         /* extern */
u32 *func_0044E280();                            /* extern */
u32 **func_0049C0A4();     /* extern */
M2C_UNK func_004CDAAC();       /* extern */
M2C_UNK func_004CDD80(); /* extern */
u32 *func_004CDE24();       /* extern */
M2C_UNK func_00509B70();      /* extern */
u32 *func_00626C78();                         /* extern */
s32 func_00626D00();                /* extern */
M2C_UNK func_00626F38();        /* extern */
u32 *malloc(u32);                                   /* extern */
s32 memchr(void *, s8, s32);                        /* extern */
s32 memcmp(void *, void *, u32);                    /* extern */
M2C_UNK memcpy(u32 *, u32 *, u32);                  /* extern */
M2C_UNK memmove(u32 *, u32 *, u32);                 /* extern */
M2C_UNK memset(u32 *, s8, u32);                     /* extern */
s32 strlen(s32);                                    /* extern */
void func_00626EF0();                    /* static */
void func_00627688();  /* static */
u32 **func_00627A78(); /* static */
u32 *func_00627B28();   /* static */
u32 *func_00627F00();                /* static */
void func_00627FC0(void *);                   /* static */
u32 *func_00627FE0(); /* static */
u32 *func_00628158(); /* static */
extern M2C_UNK D_006B7C80;
extern M2C_UNK D_006B7D28;
extern M2C_UNK D_00729008;
extern M2C_UNK D_00729020;
extern M2C_UNK D_00729038;
extern M2C_UNK D_00729050;
extern M2C_UNK D_00729068;
extern M2C_UNK D_00729080;
extern M2C_UNK D_00729098;
extern M2C_UNK D_007290F8;
extern M2C_UNK D_00729130;
extern u32 D_0072BFB0;
extern u8 D_0072BFB4;
extern M2C_UNK D_00772900;

typedef struct { s32 a; s32 b; s32 c; } S626D48;
void func_00626D48(S626D48 *arg0, void *allocator) {
    s32 old = arg0->c;
    arg0->c = old - 1;
    if (old <= 0) {
        func_00627FC0(arg0);
    }
}
