/* matching device: a pending list length of 3 keeps the first packed store before the handle clear. */
#include "common.h"
#include "m2c_macros.h"

s32 func_0035E474(u32);
s32 func_0035E638(u32, s32);
void func_00362C1C(s32);
void func_00362D14(s32, u8);
void func_00362D64(s32);
void func_00363028(s32);
void func_0036398C(void);
s32 func_00368388(void);
void func_003695E4(void **);
extern u8 D_006354FB;
extern void *D_006477E8;
extern void **D_006981D0;

void func_00203660(void)
{
    s128 slots[2];
    s32 handle;
    u8 *resource;
    void *channel;
    void *stream;
    void *player;

    resource = D_006477E8;
    handle = M2C_FIELD(resource, s32 *, 0x48);
    if (handle >= 0) {
        func_0035E638(handle, 1);
        func_0035E474(M2C_FIELD(resource, s32 *, 0x48));
        M2C_FIELD(resource, s32 *, 0x48) = -1;
    }

    player = D_006477E8;
    if (M2C_FIELD(player, u8 *, 0x34) != 0) {
        func_00362D14(M2C_FIELD(player, s32 *, 0x30), 0);
        M2C_FIELD(player, s8 *, 0x34) = 0;
    }
    func_00362C1C(M2C_FIELD(player, s32 *, 0x30));
    func_00363028(M2C_FIELD(player, s32 *, 0x30));

    channel = D_006477E8;
    slots[1] = 0;
    slots[0] = 0;
    M2C_FIELD(player, s128 *, 0x10) = slots[0];
    M2C_FIELD(player, s32 *, 0x30) = 0;
    /* matching device: reload the high half from its stack slot. */
    __asm__("" : "+m"(slots[1]));
    M2C_FIELD(player, s128 *, 0x20) = slots[1];
    func_00362D64(M2C_FIELD(channel, s32 *, 0x40));
    func_00368388();
    M2C_FIELD(channel, s32 *, 0x40) = 0;
    /* matching device: release t7 before reloading the manager. */
    asm volatile("" ::: "t7");
    stream = D_006477E8;
    func_0036398C();
    M2C_FIELD(stream, s32 *, 0x38) = 0;
    if (M2C_FIELD(stream, u8 *, 0x3C) != 0) {
        func_003695E4(D_006981D0);
        M2C_FIELD(stream, u8 *, 0x3C) = 0U;
    }
    if (D_006354FB == 0) {
        M2C_FIELD(D_006477E8, s32 *, 4) = 0;
    }
}
