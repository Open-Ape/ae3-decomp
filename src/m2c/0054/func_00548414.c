#include "common.h"
#include "m2c_macros.h"

void func_002565D8();
void func_002569E0();
s32 func_00256BF8();
s32 func_002C50C0();
s32 func_002C5100();
int func_005485FC();
int sprintf(char *, const char *, ...);
extern M2C_UNK D_006FABB8;
extern M2C_UNK D_006FABC0;
extern M2C_UNK D_006FABD0;
extern s8 D_0072C798;
extern M2C_UNK D_00771530;
void func_00548414(void *self)
{
    s8 *table;
    /* matching device: align the local storage to a quadword. */
    char buffer[0x20] __attribute__((aligned(16)));
    s32 state;
    s32 source;
    s32 count;
    s32 i;
    state = M2C_FIELD(self, s32 *, 0x84);
    switch (state) {
        case 0: {
#ifdef VERSION_SCPS_15096
            source = (s32)"BISCPS-15096-M00";
#else
            source = func_002C50C0();
#endif
            if (D_0072C798 == 0)
            {
                func_002565D8(&D_00771530);
                D_0072C798 = 1;
            }
            void *out = self + 0xC0;
            func_002569E0(&D_00771530, source);
            s32 *format = &D_006FABD0;
            if (D_0072C798 == 0)
            {
                func_002565D8(&D_00771530);
                D_0072C798 = 1;
            }
            if (func_00256BF8(&D_00771530, format, 0, 0xA, out) & 0xFF)
            {
                M2C_FIELD(self, s32 *, 0x84)++;
            }
            break;
        }
        case 1: {
            if (D_0072C798 == 0)
            {
                func_002565D8(&D_00771530);
                D_0072C798 = (s8) state;
            }
            table = (s8 *) (&D_00771530);
            if ((*((s32 *) (table + 0x20))) >= 0)
            {
                if (D_0072C798 == 0)
                {
                    func_002565D8(&D_00771530);
                    D_0072C798 = (s8) state;
                }
                count = *((s32 *) (table + 0x20));
                M2C_FIELD(self, s32 *, 0xA4) = state;
                M2C_FIELD(self, s32 *, 0x94) = count;
                /* matching device: preserve the countdown in the original loop. */
                if (count > 0)
                {
                    do
                    {
                        count -= 1;
                    }
                    while (count != 0);
                }
                i = 0;
                M2C_FIELD(self, s32 *, 0x9C) = func_005485FC(self, &D_006FABB8, M2C_FIELD(self, s32 *, 0x94));
                M2C_FIELD(self, s32 *, 0xA0) = func_005485FC(self, &D_006FABC0, M2C_FIELD(self, s32 *, 0x94));
                do
                {
#ifdef VERSION_SCPS_15096
                    sprintf(buffer, "BISCPS-15096-M0%d", i);
#else
                    sprintf(buffer, (const char *)func_002C5100(), i);
#endif
                    if (func_005485FC(self, buffer, M2C_FIELD(self, s32 *, 0x94)) != 0)
                    {
                        M2C_FIELD(self, s32 *, 0xA8) = (s32) ((M2C_FIELD(self, s32 *, 0xA8)) | (1 << i));
                    }
                    i += 1;
                }
                while (i < 5);
            }
            M2C_FIELD(self, s32 *, 0x84) = 0;
            M2C_FIELD(self, s32 *, 0x88) = 3;
            break;
        }
    }
}
