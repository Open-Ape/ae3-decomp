#include "common.h"

s32 D_0072C61C, D_0072C614;
u8 *D_0072C618;

void func_004037C0(s32);
u8 *func_00403410(s32);
s32 func_00402C68(s32, s32);
s32 func_00402D90(s32);
void func_003F8690(s32);
void func_003FF698(s32, s32, s32);

void func_003F9D40(void)
{
    u8 *player;
    s32 *channel;
    u8 *base;

    func_004037C0(D_0072C61C);
    player = func_00403410(D_0072C61C);
    int ch = D_0072C618[0];
    if (D_0072C618[2]) {
        base = player + (ch & 15) * 0x70;
        channel = (s32 *)(base + 0x2B4);
        channel[0] = D_0072C614;
        channel[7] = D_0072C618[1];
        channel[6] = D_0072C618[2];
        channel[16] = D_0072C618[3];
        channel[26] = func_00402C68(*(s32 *)player, D_0072C618[3]);
        channel[27] = func_00402D90(*(volatile s32 *)(base + 0x31C));
        func_003F8690(0);
    } else {
        func_003FF698(*(s32 *)player, D_0072C618[3], D_0072C618[1]);
    }
}

void func_003FACB8(int);
void func_003FB1F0(int);
void func_003FF530(int, int, int);

void func_003F9C90(void)
{
    func_004037C0(D_0072C61C);
    u8 *player = func_00403410(D_0072C61C);
    int status = D_0072C618[0];
    int ch = status & 15;
    u8 *base = player + ch * 0x70;
    s32 *channel = (s32 *)(base + 0x2B4);
    if (D_0072C618[2]) {
        int active = *(s32 *)(base + 0x2EC);
        channel[0] = D_0072C614;
        channel[7] = D_0072C618[1];
        channel[6] = D_0072C618[2];
        channel[16] = -1;
        if (!active)
            func_003FACB8(ch);
        else
            func_003FB1F0(ch);
    } else {
        func_004037C0(D_0072C61C);
        player = func_00403410(D_0072C61C);
        int byte = D_0072C618[0];
        func_003FF530(((s32 *)player)[1], byte & 15, D_0072C618[1]);
    }
}
