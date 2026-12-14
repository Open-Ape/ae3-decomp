#include "common.h"

void func_0010D13C(void *, void *, void *, s32, s32);
void func_0010D1AC(void *, char *);
void func_0010D6D4(void *, void *, void *, s32);
int sprintf(char *, const char *, ...);

extern char D_006BA770[], D_006BA808[], D_006BA818[], D_006BA828[], D_006BA840[], D_006BA888[], D_006BA8A0[];
extern char D_006BADB0[], D_006BAE60[], D_006BAE78[], D_006BAE90[], D_006BAEA8[], D_006BAEB8[], D_006BAEC8[];

void func_004548D0(u8 *arg0)
{
    char name[32];
    u8 *temp_s0;
    s32 var_s1;

    for (var_s1 = 0; var_s1 < 3; var_s1++) {
        temp_s0 = arg0 + (var_s1 * 0xE0);
        func_0010D13C(temp_s0 + 0x260, arg0, D_006BA808, 8, 8);
        func_0010D13C(temp_s0 + 0x500, arg0, D_006BA818, 8, 8);
        sprintf(name, D_006BAE60, var_s1 + 1);
        func_0010D1AC(temp_s0 + 0x260, name);
        func_0010D1AC(temp_s0 + 0x500, name);
    }
    func_0010D13C(arg0 + 0x7A0, arg0, D_006BA828, 0, 0x10);
    func_0010D13C(arg0 + 0x880, arg0, D_006BA840, 8, 8);
    func_0010D1AC(arg0 + 0x880, D_006BAE78);
    func_0010D13C(arg0 + 0x960, arg0, D_006BA770, 0, 0x10);
    func_0010D13C(arg0 + 0xA40, arg0, D_006BA888, 8, 8);
    func_0010D1AC(arg0 + 0xA40, D_006BAE78);
    func_0010D13C(arg0 + 0xB20, arg0, D_006BA8A0, 0, 0x10);
    func_0010D6D4(arg0 + 0xC00, arg0, D_006BAE90, 0);
    func_0010D6D4(arg0 + 0xC80, arg0, D_006BADB0, 0);
    func_0010D6D4(arg0 + 0xD00, arg0, D_006BAEA8, 0);
    func_0010D6D4(arg0 + 0xE00, arg0, D_006BAEB8, 0);
    func_0010D6D4(arg0 + 0xD80, arg0, D_006BAEC8, 0);
}
