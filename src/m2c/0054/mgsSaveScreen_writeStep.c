#include "save_names.h"
#include "m2c_macros.h"

void MemoryCard_construct();
void MemoryCard_setFolder();
s32 MemoryCard_write();
s32 MemoryCard_makeFolder();
s32 MemoryCard_remove();
s32 *getGameValues();
void GZDeflator_construct();
void GZDeflator_destruct();
s32 MemoryManager_allocate();
void MemoryManager_free();
s32 Variables_write();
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
        MemoryCard_construct(D_00771530);
        D_0072C798 = 1;
    }
    return D_00771530;
}

/* The older version has no error field at 0x90, so the three buffers after it sit 4 bytes lower. Its icon file is
   larger. */
#ifdef VERSION_SCPS_15096
enum { ICON_BUFFER = 0x94, SYSTEM_BUFFER = 0x98, SAVE_BUFFER = 0x9C, ICON_SIZE = 0xEFB8 };
#else
enum { ICON_BUFFER = 0x98, SYSTEM_BUFFER = 0x9C, SAVE_BUFFER = 0xA0, ICON_SIZE = 0xEDE6 };
#endif

/* Saves the mini game step by step: folder, icon, empty files, then the packed variables with a header, and icon.sys;
 * after list error -6 old files are removed first. */
void mgsSaveScreen_writeStep(void *arg0) {
    u8 sp[0x30] __attribute__((aligned(16)));
    const char *temp_s1;
    const char *temp_s1_2;
    const char *temp_s1_3;
    const char *temp_s1_4;
    const char *temp_s1_5;
    const char *temp_s1_8;
    const char *temp_s2;
    const char *temp_s2_2;
    const char *temp_s2_4;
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
            sprintf((char *)sp, MGS_SAVE_NAME, M2C_FIELD(temp_s0, s32 *, 0x68));
            temp_s1 = MGS_FOLDER_NAME;
            MemoryCard_setFolder(storage(), temp_s1);
            if (MemoryCard_remove(storage(), sp) & 0xFF) {
                M2C_FIELD(temp_s0, s32 *, 0x68)++;
            }
        } else if (temp_t6 < 6) {
            temp_s1_2 = MGS_FOLDER_NAME;
            MemoryCard_setFolder(storage(), temp_s1_2);
            if (MemoryCard_remove(storage(), &D_006FCDB8) & 0xFF) {
                M2C_FIELD(temp_s0, s32 *, 0x68)++;
            }
        } else {
            temp_s1_3 = MGS_FOLDER_NAME;
            MemoryCard_setFolder(storage(), temp_s1_3);
            if (MemoryCard_remove(storage(), &D_006FCDB0) & 0xFF) {
                M2C_FIELD(temp_s0, s32 *, 0x60)++;
            }
        }
        break;
    case -2:
        MemoryCard_setFolder(storage(), &D_006FCE68);
        temp_s2 = MGS_FOLDER_NAME;
        if (MemoryCard_remove(storage(), temp_s2) & 0xFF) {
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
            MemoryCard_setFolder(storage(), &D_006FCE68);
            temp_s2_2 = MGS_FOLDER_NAME;
            if (MemoryCard_makeFolder(storage(), temp_s2_2) & 0xFF) {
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
            temp_s1_4 = MGS_FOLDER_NAME;
            MemoryCard_setFolder(storage(), temp_s1_4);
            temp_s3 = M2C_FIELD(temp_s0, void **, ICON_BUFFER);
            void *key = &D_006FCDB0;
            if (MemoryCard_write(storage(), key, temp_s3, ICON_SIZE) & 0xFF) {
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
        if (((u32) M2C_FIELD(temp_s0, u32 *, 0x80) >> temp_t6_2) & 1) {
            M2C_FIELD(temp_s0, s32 *, 0x68)++;
        } else {
            if (M2C_FIELD(temp_s0, void **, SAVE_BUFFER) == NULL) {
                temp_v0 = (void *)MemoryManager_allocate(0x8000, &D_006FCE10, &D_006FCE38);
                M2C_FIELD(temp_s0, void **, SAVE_BUFFER) = temp_v0;
                memset(temp_v0, 0, 0x8000);
            }
            temp_s1_5 = MGS_FOLDER_NAME;
            MemoryCard_setFolder(storage(), temp_s1_5);
            sprintf((char *)sp, MGS_SAVE_NAME, M2C_FIELD(temp_s0, s32 *, 0x68));
            temp_s2_3 = M2C_FIELD(temp_s0, void **, SAVE_BUFFER);
            if (MemoryCard_write(storage(), sp, temp_s2_3, 0x1000) & 0xFF) {
                M2C_FIELD(temp_s0, s32 *, 0x60)++;
            }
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
            MemoryManager_free(M2C_FIELD(temp_s0, void **, SAVE_BUFFER));
            M2C_FIELD(temp_s0, void **, SAVE_BUFFER) = NULL;
        }
        break;
    case 6:
        if (M2C_FIELD(storage(), u8 *, 0x10) != 0) {
            temp_s1_6 = getGameValues();
            if (M2C_FIELD(temp_s0, void **, SAVE_BUFFER) == NULL) {
                temp_v0_2 = (void *)MemoryManager_allocate(0x8000, &D_006FCE10, &D_006FCE38);
                M2C_FIELD(temp_s0, void **, SAVE_BUFFER) = temp_v0_2;
                memset(temp_v0_2, 0, 0x8000);
            }
            GZDeflator_construct((sp + 0x20), M2C_FIELD(temp_s0, void **, SAVE_BUFFER), Variables_write(temp_s1_6, M2C_FIELD(temp_s0, void **, SAVE_BUFFER)), 6);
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
            sprintf((char *)sp, MGS_SAVE_NAME, M2C_FIELD(arg0, s32 *, 0x560));
            temp_s2_4 = MGS_FOLDER_NAME;
            MemoryCard_setFolder(storage(), temp_s2_4);
            if (MemoryCard_write(storage(), sp, temp_s1_7, 0x1000) & 0xFF) {
                M2C_FIELD(temp_s0, s32 *, 0x60) = (s32) (M2C_FIELD(temp_s0, s32 *, 0x60) + 1);
            }
            GZDeflator_destruct((sp + 0x20));
        }
        break;
    case 7:
        if (M2C_FIELD(storage(), s32 *, 0x20) < 0) {
            M2C_FIELD(temp_s0, s32 *, 0x60) = 0;
            M2C_FIELD(temp_s0, s32 *, 0x64) = 0x16;
            MemoryManager_free(M2C_FIELD(temp_s0, void **, SAVE_BUFFER));
            M2C_FIELD(temp_s0, void **, SAVE_BUFFER) = NULL;
        } else {
            M2C_FIELD(temp_s0, s32 *, 0x60)++;
        }
        break;
    case 8:
        if (M2C_FIELD(temp_s0, s32 *, 0x78) == 0) {
            temp_s1_8 = MGS_FOLDER_NAME;
            MemoryCard_setFolder(storage(), temp_s1_8);
            temp_s3_2 = M2C_FIELD(temp_s0, void **, SYSTEM_BUFFER);
            void *key = &D_006FCDB8;
            if (MemoryCard_write(storage(), key, temp_s3_2, 0x3C4) & 0xFF) {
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
        MemoryManager_free(M2C_FIELD(temp_s0, void **, SAVE_BUFFER));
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
