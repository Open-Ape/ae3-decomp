#include "common.h"
typedef struct { s128 lo, hi; } Name;

s32 *func_002716BC(void);
void func_00371424(s32 *, s32, s32);
extern Name D_006E93F0;
extern Name D_006E9410;
extern Name D_006E9430;
extern Name D_006E9450;
extern Name D_006E9470;
extern Name D_006E9490;
extern Name D_006E94B0;
extern Name D_006E94D0;

void func_00237758(void)
{
    Name key;
    s32 *table = func_002716BC();
    key = D_006E93F0;
    func_00371424(table, (s32)&key, 1);
    key = D_006E9410;
    func_00371424(table, (s32)&key, 1);
    key = D_006E9430;
    func_00371424(table, (s32)&key, 1);
    key = D_006E9450;
    func_00371424(table, (s32)&key, 1);
    key = D_006E9470;
    func_00371424(table, (s32)&key, 1);
    key = D_006E9490;
    func_00371424(table, (s32)&key, 1);
    key = D_006E94B0;
    func_00371424(table, (s32)&key, 1);
    /* matching device: stage the last enable argument in a2. */
    register s32 enabled asm("a2") = 1;
    key = D_006E94D0;
    func_00371424(table, (s32)&key, enabled);
}
