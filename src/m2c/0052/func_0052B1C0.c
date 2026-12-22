#include "common.h"
#include "m2c_macros.h"
void func_0029AD68();
s32 func_0038872C();
void func_003887E8();
void func_0052C7E4();
#ifdef VERSION_SCPS_15096
extern s32 D_006354CC;
static inline s32 IsModeOne(void) { return D_006354CC == 1; }
#else
extern u8 D_00647930;
#endif
extern u8 D_00649910[];
extern M2C_UNK D_006F1598;
extern M2C_UNK D_006F15A0;
extern M2C_UNK D_006F15B0;

/* Each 24-byte record indexes a run of flag bytes. */
void func_0052B1C0(void *self)
{
    int count;
    s32 length;
    s32 index;
    s32 offset;
    void *row;
    void *record;
    void *entry;

    func_0029AD68(self, 1);
#ifdef VERSION_SCPS_15096
    if (!IsModeOne()) {
#else
    if (D_00647930 == 0) {
#endif
        M2C_FIELD(M2C_FIELD(self, void **, 0), void (**)(void *), 0x10)(self);
        M2C_FIELD(self, s32 *, 0x1BC) = 0;
        u8 *table = D_00649910;
        count = M2C_FIELD(self, s32 *, 8);
        index = 0;
        if (count > 0) {
            do {
                row = (void *)(index + (u32)self);
                M2C_FIELD(row, _Bool *, 0x100) = 0;
                record = M2C_FIELD(self, void **, 4) + (index * 0x18);
                length = M2C_FIELD(record, s32 *, 8);
                offset = 0;
                if (length > 0) {
                    do {
                        entry = (u8 *)(M2C_FIELD(record, s32 *, 0x14) + offset + (u32)table);
                        offset += 1;
                        if (M2C_FIELD(entry, _Bool *, 0x306) != 0) {
                            M2C_FIELD(row, _Bool *, 0x100) = 1;
                            M2C_FIELD(self, s32 *, 0x1BC)++;
                            break;
                        }
                    } while (offset < length);
                }
                index += 1;
            } while (index < count);
        }
        func_0052C7E4(self);
    }

#ifdef VERSION_SCPS_15096
    if (IsModeOne()) {
#else
    if (D_00647930 != 0) {
#endif
        func_003887E8(self + 0x1B4, &D_006F1598, &D_006F15A0);
        return;
    }
    func_0038872C(self + 0x1B4, &D_006F15B0);
}
