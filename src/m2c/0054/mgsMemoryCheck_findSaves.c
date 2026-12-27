#include "save_names.h"
#include "m2c_macros.h"

void MemoryCard_construct();
void MemoryCard_setFolder();
s32 MemoryCard_list();
int mgsMemoryCheck_hasFile();
int sprintf(char *, const char *, ...);
extern M2C_UNK D_006FABB8;
extern M2C_UNK D_006FABC0;
extern M2C_UNK D_006FABD0;
extern s8 D_0072C798;
extern M2C_UNK D_00771530;
/* Lists the files on the memory card and notes in a mask which of the five Mesal Gear Solid saves exist; takes several
 * frames. */
void mgsMemoryCheck_findSaves(void *self)
{
    s8 *table;
    /* matching device: align the local storage to a quadword. */
    char buffer[0x20] __attribute__((aligned(16)));
    s32 state;
    const char *source;
    s32 count;
    s32 i;
    state = M2C_FIELD(self, s32 *, 0x84);
    switch (state) {
        case 0: {
            source = MGS_TITLE_FOLDER_NAME;
            if (D_0072C798 == 0)
            {
                MemoryCard_construct(&D_00771530);
                D_0072C798 = 1;
            }
            void *out = self + 0xC0;
            MemoryCard_setFolder(&D_00771530, source);
            s32 *format = &D_006FABD0;
            if (D_0072C798 == 0)
            {
                MemoryCard_construct(&D_00771530);
                D_0072C798 = 1;
            }
            if (MemoryCard_list(&D_00771530, format, 0, 0xA, out) & 0xFF)
            {
                M2C_FIELD(self, s32 *, 0x84)++;
            }
            break;
        }
        case 1: {
            if (D_0072C798 == 0)
            {
                MemoryCard_construct(&D_00771530);
                D_0072C798 = (s8) state;
            }
            table = (s8 *) (&D_00771530);
            if ((*((s32 *) (table + 0x20))) >= 0)
            {
                if (D_0072C798 == 0)
                {
                    MemoryCard_construct(&D_00771530);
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
                M2C_FIELD(self, s32 *, 0x9C) = mgsMemoryCheck_hasFile(self, &D_006FABB8, M2C_FIELD(self, s32 *, 0x94));
                M2C_FIELD(self, s32 *, 0xA0) = mgsMemoryCheck_hasFile(self, &D_006FABC0, M2C_FIELD(self, s32 *, 0x94));
                do
                {
                    sprintf(buffer, MGS_TITLE_SAVE_NAME, i);
                    if (mgsMemoryCheck_hasFile(self, buffer, M2C_FIELD(self, s32 *, 0x94)) != 0)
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
