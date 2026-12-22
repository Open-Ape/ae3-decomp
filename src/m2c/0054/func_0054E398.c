#include "common.h"
#include "m2c_macros.h"

void func_002565D8();
void func_002569E0();
s32 func_00256AD8();
s32 func_00256B50();
s32 func_00256BA4();
s32 *func_002716BC();
s32 func_002CF278();
s32 func_002CF2B8();
void func_0036C630();
void func_0036C74C();
s32 func_0036EDAC();
void func_0036EDE8();
s32 func_003713C8();
void *memcpy(void *, const void *, u32);
void *memset(void *, s32, u32);
s32 sprintf(char *, const char *, ...);
extern s32 D_00693A28[12];
extern M2C_UNK D_006FCDB0;
extern M2C_UNK D_006FCDB8;
extern M2C_UNK D_006FCE10;
extern M2C_UNK D_006FCE38;
extern M2C_UNK D_006FCE68;
extern s8 D_0072C798;
extern u8 D_00771530[];

static inline void *storage(void)
{
    if (D_0072C798 == 0) {
        func_002565D8(D_00771530);
        D_0072C798 = 1;
    }
    return D_00771530;
}

/* The older version has no error field at 0x90, so the three buffers after it sit 4 bytes lower. It has one language
   and names the files directly. */
#ifdef VERSION_SCPS_15096
enum { ICON_BUFFER = 0x94, SYSTEM_BUFFER = 0x98, SAVE_BUFFER = 0x9C, ICON_SIZE = 0xEFB8 };
#define FOLDER_NAME (s32)"BISCPS-15096-M00"
#define SAVE_NAME "BISCPS-15096-M0%d"
#else
enum { ICON_BUFFER = 0x98, SYSTEM_BUFFER = 0x9C, SAVE_BUFFER = 0xA0, ICON_SIZE = 0xEDE6 };
#define FOLDER_NAME func_002CF278()
#define SAVE_NAME func_002CF2B8()
#endif

void func_0054E398(void *arg0) {
    u8 sp[0x30] __attribute__((aligned(16)));
    s32 temp_s1;
    s32 temp_s1_2;
    s32 temp_s1_3;
    s32 temp_s1_4;
    s32 temp_s1_5;
    s32 temp_s1_8;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_4;
    s32 *temp_s1_6;
    s32 temp_t6;
    s32 temp_t6_2;
    s32 temp_t6_3;
    s32 temp_t7;
    void *temp_s0;
    void *temp_s1_7;
    void *temp_s2_3;
    void *temp_s3;
    void *temp_s3_2;
    void *temp_t7_2;
    void *temp_v0;
    void *temp_v0_2;

    temp_s0 = arg0 + 0x580;
    temp_t7 = M2C_FIELD(arg0, s32 *, 0x5E0);
    switch (temp_t7) {
#ifndef VERSION_SCPS_15096
    case -3:
        temp_t6 = M2C_FIELD(temp_s0, s32 *, 0x68);
        if (temp_t6 < 5) {
            sprintf((char *)sp, (const char *)func_002CF2B8(), M2C_FIELD(temp_s0, s32 *, 0x68));
            temp_s1 = func_002CF278();
            func_002569E0(storage(), temp_s1);
            if (func_00256BA4(storage(), sp) & 0xFF) {
                M2C_FIELD(temp_s0, s32 *, 0x68)++;
            }
        } else if (temp_t6 < 6) {
            temp_s1_2 = func_002CF278();
            func_002569E0(storage(), temp_s1_2);
            if (func_00256BA4(storage(), &D_006FCDB8) & 0xFF) {
                M2C_FIELD(temp_s0, s32 *, 0x68)++;
            }
        } else {
            temp_s1_3 = func_002CF278();
            func_002569E0(storage(), temp_s1_3);
            if (func_00256BA4(storage(), &D_006FCDB0) & 0xFF) {
                M2C_FIELD(temp_s0, s32 *, 0x60)++;
            }
        }
        break;
    case -2:
        func_002569E0(storage(), &D_006FCE68);
        temp_s2 = func_002CF278();
        if (func_00256BA4(storage(), temp_s2) & 0xFF) {
            M2C_FIELD(temp_s0, s32 *, 0x60)++;
        }
        break;
    case -1:
        if (M2C_FIELD(storage(), s32 *, 0x20) == 0) {
            M2C_FIELD(temp_s0, s32 *, 0x7C) = 0;
            M2C_FIELD(temp_s0, s32 *, 0x90) = 0;
            M2C_FIELD(temp_s0, s32 *, 0x74) = 0;
            M2C_FIELD(temp_s0, s32 *, 0x78) = 0;
            M2C_FIELD(temp_s0, u32 *, 0x80) = 0U;
            M2C_FIELD(temp_s0, s32 *, 0x60) = (s32) (M2C_FIELD(temp_s0, s32 *, 0x60) + 1);
        } else {
            M2C_FIELD(temp_s0, s32 *, 0x60) = 0;
            M2C_FIELD(temp_s0, s32 *, 0x64) = 0x16;
        }
        break;
#endif
    case 0:
#ifndef VERSION_SCPS_15096
        if (M2C_FIELD(temp_s0, s32 *, 0x90) == -6) {
            M2C_FIELD(temp_s0, s32 *, 0x68) = 0;
            M2C_FIELD(temp_s0, s32 *, 0x60) -= 3;
            break;
        }
#endif
        if (M2C_FIELD(temp_s0, s32 *, 0x7C) == 0) {
            func_002569E0(storage(), &D_006FCE68);
            temp_s2_2 = FOLDER_NAME;
            if (func_00256B50(storage(), temp_s2_2) & 0xFF) {
                M2C_FIELD(temp_s0, s32 *, 0x60)++;
            }
        } else {
            M2C_FIELD(temp_s0, s32 *, 0x60) += 2;
        }
        break;
    case 1:
        if (M2C_FIELD(storage(), s32 *, 0x20) == 0) {
            M2C_FIELD(temp_s0, s32 *, 0x7C) = 1;
            M2C_FIELD(temp_s0, s32 *, 0x60)++;
        } else {
            M2C_FIELD(temp_s0, s32 *, 0x60) = 0;
            M2C_FIELD(temp_s0, s32 *, 0x64) = 0x16;
        }
        break;
    case 2:
        if (M2C_FIELD(temp_s0, s32 *, 0x74) == 0) {
            temp_s1_4 = FOLDER_NAME;
            func_002569E0(storage(), temp_s1_4);
            temp_s3 = M2C_FIELD(temp_s0, void **, ICON_BUFFER);
            void *key = &D_006FCDB0;
            if (func_00256AD8(storage(), key, temp_s3, ICON_SIZE) & 0xFF) {
                M2C_FIELD(temp_s0, s32 *, 0x60)++;
            }
        } else {
            M2C_FIELD(temp_s0, s32 *, 0x68) = 0;
            M2C_FIELD(temp_s0, s32 *, 0x60) += 2;
        }
        break;
    case 3:
        if (M2C_FIELD(storage(), s32 *, 0x20) == 0) {
            M2C_FIELD(temp_s0, s32 *, 0x74) = 1;
            M2C_FIELD(temp_s0, s32 *, 0x68) = 0;
            M2C_FIELD(temp_s0, s32 *, 0x60) = (s32) (M2C_FIELD(temp_s0, s32 *, 0x60) + 1);
        } else {
            M2C_FIELD(temp_s0, s32 *, 0x60) = 0;
            M2C_FIELD(temp_s0, s32 *, 0x64) = 0x16;
        }
        break;
    case 4:
        temp_t6_2 = M2C_FIELD(temp_s0, s32 *, 0x68);
        if (temp_t6_2 == 5) {
            M2C_FIELD(temp_s0, s32 *, 0x60) += 2;
            break;
        }
        /* Files that exist already are passed over; the others are written. */
        s32 exists = ((u32) M2C_FIELD(temp_s0, u32 *, 0x80) >> temp_t6_2) & 1;
#ifdef VERSION_SCPS_15096
        /* matching device: the Japanese version has the code for a file that exists in front of the other. */
        if (exists) {
            M2C_FIELD(temp_s0, s32 *, 0x68)++;
            break;
        }
#endif
        if (!exists) {
            if (M2C_FIELD(temp_s0, void **, SAVE_BUFFER) == NULL) {
                temp_v0 = (void *)func_0036EDAC(0x8000, &D_006FCE10, &D_006FCE38);
                M2C_FIELD(temp_s0, void **, SAVE_BUFFER) = temp_v0;
                memset(temp_v0, 0, 0x8000);
            }
            temp_s1_5 = FOLDER_NAME;
            func_002569E0(storage(), temp_s1_5);
            sprintf((char *)sp, (const char *)SAVE_NAME, M2C_FIELD(temp_s0, s32 *, 0x68));
            temp_s2_3 = M2C_FIELD(temp_s0, void **, SAVE_BUFFER);
            if (func_00256AD8(storage(), sp, temp_s2_3, 0x1000) & 0xFF) {
                M2C_FIELD(temp_s0, s32 *, 0x60)++;
            }
        } else {
            M2C_FIELD(temp_s0, s32 *, 0x68)++;
        }
        break;
    case 5:
        if (M2C_FIELD(storage(), s32 *, 0x20) >= 0) {
            temp_t6_3 = M2C_FIELD(temp_s0, s32 *, 0x68);
            M2C_FIELD(temp_s0, s32 *, 0x68) = temp_t6_3 + 1;
            M2C_FIELD(temp_s0, u32 *, 0x80) |= 1U << temp_t6_3;
            M2C_FIELD(temp_s0, s32 *, 0x60) = 4;
        } else {
            M2C_FIELD(temp_s0, s32 *, 0x60) = 0;
            M2C_FIELD(temp_s0, s32 *, 0x64) = 0x16;
            func_0036EDE8(M2C_FIELD(temp_s0, void **, SAVE_BUFFER));
            M2C_FIELD(temp_s0, void **, SAVE_BUFFER) = NULL;
        }
        break;
    case 6:
        if (M2C_FIELD(storage(), u8 *, 0x10) != 0) {
            temp_s1_6 = func_002716BC();
            if (M2C_FIELD(temp_s0, void **, SAVE_BUFFER) == NULL) {
                temp_v0_2 = (void *)func_0036EDAC(0x8000, &D_006FCE10, &D_006FCE38);
                M2C_FIELD(temp_s0, void **, SAVE_BUFFER) = temp_v0_2;
                memset(temp_v0_2, 0, 0x8000);
            }
            func_0036C630((sp + 0x20), M2C_FIELD(temp_s0, void **, SAVE_BUFFER), func_003713C8(temp_s1_6, M2C_FIELD(temp_s0, void **, SAVE_BUFFER)), 6);
            temp_s1_7 = M2C_FIELD(temp_s0, void **, SAVE_BUFFER);
            memcpy(temp_s1_7 + 0x10, M2C_FIELD(sp, void **, 0x20), M2C_FIELD(sp, s32 *, 0x24));
            M2C_FIELD(temp_s1_7, s32 *, 0) = M2C_FIELD(sp, s32 *, 0x24);
            s32 *config = D_00693A28;
            s32 flags = M2C_FIELD(config, s32 *, 0x24);
            /* matching device: retain a full-word load before narrowing to the header field. */
            __asm__("" : "+r"(flags));
            s32 first = M2C_FIELD(config, s32 *, 8);
            /* matching device: order the halfword and word stores without delaying the loads. */
            M2C_FIELD(temp_s1_7, volatile s16 *, 0xE) = (s16)flags;
            __asm__("" : "+r"(first) : "m"(M2C_FIELD(temp_s1_7, s16 *, 0xE)));
            M2C_FIELD(temp_s1_7, s32 *, 4) = first;
            M2C_FIELD(temp_s1_7, s32 *, 8) = (s32) M2C_FIELD(config, s32 *, 0x28);
            /* matching device: read the full last word before narrowing it. */
            M2C_FIELD(temp_s1_7, s16 *, 0xC) = (s16) M2C_FIELD(config, volatile s32 *, 0x2C);
            if (M2C_FIELD(arg0, s32 *, 0x568) == 2) {
                /* matching device: keep the original and marked flags in separate registers. */
                register s32 marked asm("t7") = flags | 0x8000;
                __asm__("" : "+r"(marked));
                M2C_FIELD(temp_s1_7, s16 *, 0xE) = (s16)marked;
            }
            M2C_FIELD(temp_s0, s32 *, 0x50) = (s32) M2C_FIELD(temp_s1_7, s32 *, 0);
            M2C_FIELD(temp_s0, s32 *, 0x54) = (s32) M2C_FIELD(temp_s1_7, s32 *, 4);
            M2C_FIELD(temp_s0, s32 *, 0x58) = (s32) M2C_FIELD(temp_s1_7, s32 *, 8);
            M2C_FIELD(temp_s0, s32 *, 0x5C) = (s32) M2C_FIELD(temp_s1_7, s32 *, 0xC);
            sprintf((char *)sp, (const char *)SAVE_NAME, M2C_FIELD(arg0, s32 *, 0x560));
            temp_s2_4 = FOLDER_NAME;
            func_002569E0(storage(), temp_s2_4);
            if (func_00256AD8(storage(), sp, temp_s1_7, 0x1000) & 0xFF) {
                M2C_FIELD(temp_s0, s32 *, 0x60) = (s32) (M2C_FIELD(temp_s0, s32 *, 0x60) + 1);
            }
            func_0036C74C((sp + 0x20));
        }
        break;
    case 7:
        if (M2C_FIELD(storage(), s32 *, 0x20) < 0) {
            M2C_FIELD(temp_s0, s32 *, 0x60) = 0;
            M2C_FIELD(temp_s0, s32 *, 0x64) = 0x16;
            func_0036EDE8(M2C_FIELD(temp_s0, void **, SAVE_BUFFER));
            M2C_FIELD(temp_s0, void **, SAVE_BUFFER) = NULL;
        } else {
            M2C_FIELD(temp_s0, s32 *, 0x60)++;
        }
        break;
    case 8:
        if (M2C_FIELD(temp_s0, s32 *, 0x78) == 0) {
            temp_s1_8 = FOLDER_NAME;
            func_002569E0(storage(), temp_s1_8);
            temp_s3_2 = M2C_FIELD(temp_s0, void **, SYSTEM_BUFFER);
            void *key = &D_006FCDB8;
            if (func_00256AD8(storage(), key, temp_s3_2, 0x3C4) & 0xFF) {
                M2C_FIELD(temp_s0, s32 *, 0x60)++;
            }
        } else {
            M2C_FIELD(temp_s0, s32 *, 0x68) = 0;
            M2C_FIELD(temp_s0, s32 *, 0x60) += 2;
        }
        break;
    case 9:
        if (M2C_FIELD(storage(), s32 *, 0x20) >= 0) {
            M2C_FIELD(temp_s0, s32 *, 0x78) = 1;
            M2C_FIELD(temp_s0, s32 *, 0x68) = 0;
            M2C_FIELD(temp_s0, s32 *, 0x60)++;
        } else {
            M2C_FIELD(temp_s0, s32 *, 0x60) = 0;
            M2C_FIELD(temp_s0, s32 *, 0x64) = 0x16;
        }
        break;
    case 10:
        func_0036EDE8(M2C_FIELD(temp_s0, void **, SAVE_BUFFER));
        M2C_FIELD(temp_s0, void **, SAVE_BUFFER) = NULL;
        temp_t7_2 = (void *)(16 * M2C_FIELD(arg0, s32 *, 0x560) + (u32)temp_s0);
        M2C_FIELD(temp_t7_2, s32 *, 0) = (s32) M2C_FIELD(temp_s0, s32 *, 0x50);
        M2C_FIELD(temp_t7_2, s32 *, 4) = (s32) M2C_FIELD(temp_s0, s32 *, 0x54);
        M2C_FIELD(temp_t7_2, s32 *, 8) = (s32) M2C_FIELD(temp_s0, s32 *, 0x58);
        M2C_FIELD(temp_t7_2, s32 *, 0xC) = (s32) M2C_FIELD(temp_s0, s32 *, 0x5C);
        M2C_FIELD(temp_s0, s32 *, 0x60) = 0;
        M2C_FIELD(temp_s0, s32 *, 0x64) = 0x10;
        break;
    }
}
