#include "common.h"

void func_0035C44C(s32, s32);
void func_0035D4A4(s32);
void func_0035D518(s32);
void func_0035D528(s32);
void func_0035D5CC(s32, s32);
void func_0035D610(s32, s32);
void func_0035D700(s32, s32);
void func_0035D744(s32, s32);
s32 func_003704E8(s32);
s32 func_0037052C(s32);

void func_003627D4(s32 handle, s32 argument)
{
    if ((func_0037052C(handle) & 0xFF) != 0) {
        func_0035C44C(func_003704E8(handle), argument);
        /* matching device: keep the last call from becoming a tail jump. */
        __asm__ volatile ("");
    }
}

void func_00362C94(s32 handle)
{
    if ((func_0037052C(handle) & 0xFF) != 0) {
        func_0035D4A4(func_003704E8(handle));
        /* matching device: keep the last call from becoming a tail jump. */
        __asm__ volatile ("");
    }
}

void func_00362CD4(s32 handle)
{
    if ((func_0037052C(handle) & 0xFF) != 0) {
        func_0035D528(func_003704E8(handle));
        /* matching device: keep the last call from becoming a tail jump. */
        __asm__ volatile ("");
    }
}

void func_00362D64(s32 handle)
{
    if ((func_0037052C(handle) & 0xFF) != 0) {
        func_0035D518(func_003704E8(handle));
        /* matching device: keep the last call from becoming a tail jump. */
        __asm__ volatile ("");
    }
}

void func_00362DF4(s32 handle, s32 argument)
{
    if ((func_0037052C(handle) & 0xFF) != 0) {
        func_0035D5CC(func_003704E8(handle), argument);
        /* matching device: keep the last call from becoming a tail jump. */
        __asm__ volatile ("");
    }
}

void func_00362E44(s32 handle, s32 argument)
{
    if ((func_0037052C(handle) & 0xFF) != 0) {
        func_0035D610(func_003704E8(handle), argument);
        /* matching device: keep the last call from becoming a tail jump. */
        __asm__ volatile ("");
    }
}

void func_00362F44(s32 handle, s32 argument)
{
    if ((func_0037052C(handle) & 0xFF) != 0) {
        func_0035D700(func_003704E8(handle), argument);
        /* matching device: keep the last call from becoming a tail jump. */
        __asm__ volatile ("");
    }
}

void func_00362F94(s32 handle, s32 argument)
{
    if ((func_0037052C(handle) & 0xFF) != 0) {
        func_0035D744(func_003704E8(handle), argument);
        /* matching device: keep the last call from becoming a tail jump. */
        __asm__ volatile ("");
    }
}
