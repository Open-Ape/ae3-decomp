/* matching device: -fno-sched-interblock keeps the first receiver in the guard branch slot. */
#include "common.h"
#include "m2c_macros.h"

int func_0018B5E8(void *, s32);
void func_001AC620(void *);
void *func_00207F78(void);
s32 *func_002716BC(void);
typedef struct { s128 lo, hi; } Name;
Name Octaword_fromText(const char *);
void func_00371424(s32 *, Name *, s32);
int snprintf(char *, u32, const char *, ...);
extern M2C_UNK D_006AC4E8;
extern char D_006D3CF0[];
extern s8 D_007349C8;
extern M2C_UNK *D_007349D0;

/* The table, state and name fields are inferred from their use below. */
s32 func_001AB340(void *self)
{
    char buffer[0x20] __attribute__((aligned(16)));
    Name name;
    s32 *target;
    s32 item;
    void *table;
    void *state;

    void *head = self + 0x18E0;
    if (D_007349C8 == 0) {
        D_007349C8 = 1;
        D_007349D0 = &D_006AC4E8;
    }
    M2C_FIELD(self, s8 *, 0x1A98) = 0;
    func_001AC620(head);
    func_001AC620(self + 0x1990);
    s32 limit = 2;
    table = M2C_FIELD(self, void **, 0xB0);
    state = self + 0x640;
    item = 0;
    if (M2C_FIELD(table, s32 *, 0x3C) > limit) {
        item = M2C_FIELD(M2C_FIELD(table, void **, 0x38), s32 *, 8);
    }
    M2C_FIELD(state, s32 *, 0x20) = item;
    M2C_FIELD(state, s8 *, 0x2A) = 1;
    M2C_FIELD(state, s8 *, 0x28) = 0;
    M2C_FIELD(state, s32 *, 0x24) = 0;
    M2C_FIELD(self, s32 *, 0x674) = 0;
    func_0018B5E8(self + 0x680, 3);
    M2C_FIELD(self, f32 *, 0x6C8) = 0.1f;
    M2C_FIELD(self, s32 *, 0x6CC) = 0x1E;
    M2C_FIELD(self, f32 *, 0x6C4) = 0.1f;
    M2C_FIELD(self, M2C_UNK ***, 0x6D8) = &D_007349D0;
    func_0018B5E8(self + 0x6DC, 3);

    snprintf(buffer, 0x20, D_006D3CF0, func_00207F78());
    target = func_002716BC();
    name = Octaword_fromText(buffer);
    func_00371424(target, &name, 1);
    return 0;
}
