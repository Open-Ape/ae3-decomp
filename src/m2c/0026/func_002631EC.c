#include "common.h"
#include "m2c_macros.h"

s32 func_0036EDAC(s32, void *, void *);
void func_0050F944(s32, s32, void *);
void *func_0050FC88(s32, void *, s32, s32);
void func_00512110(s32, void *, void *);
void func_00512334(void *, s8 *);
void func_00512344(void *);
void func_00512370(s32, s32, s32);
void func_005123EC(s32, s32, s32);
extern s32 D_006EC5B0;
extern s32 D_006EC600;

/* The 48-byte entries contain a key and a vector of 64-byte records.
 * Field roles are inferred from the append and reserve operations. */
s32 func_002631EC(void *object, void *key)
{
    u8 local[0x40] __attribute__((aligned(16)));
    /* matching device: retain cursor in s1 across calls. */
    register void *cursor asm("s1");
    s32 end;
    /* matching device: keep the reloaded end in t7 until the entry addresses are formed. */
    register s32 next asm("t7");
    s32 oldBegin;
    s32 allocation;
    /* matching device: retain position in s0 across calls. */
    register s32 position asm("s0");
    s32 newBegin;
    s32 begin;
    s32 records;
    void *entry;
    void *owner;

    cursor = &M2C_FIELD(local, s32 *, 0x20);
    owner = object;
    position = (s32)owner + 0x58;
    local[0x30] = 0;
    /* matching device: clear the byte before fetching the two key halves. */
    asm("" : "+r"(key));
    s128 lo = M2C_FIELD(key, s128 *, 0);
    s128 hi = M2C_FIELD(key, s128 *, 0x10);

    M2C_FIELD(local, s128 *, 0x10) = hi;
    M2C_FIELD(local, s128 *, 0) = lo;
    func_00512334(cursor, &M2C_FIELD(local, s8 *, 0x30));
    end = M2C_FIELD(owner, s32 *, 0x60);

    if (end != M2C_FIELD(owner, s32 *, 0x64)) {
        if (end != 0) {
            func_00512110(end, local, local);
        }
        M2C_FIELD(owner, s32 *, 0x60) = (s32) (M2C_FIELD(owner, s32 *, 0x60) + 0x30);
    } else {
        func_0050F944(position, end, local);
    }
    func_005123EC(M2C_FIELD(local, s32 *, 0x24), M2C_FIELD(local, s32 *, 0x28), 0);
    func_00512344(cursor);

    next = M2C_FIELD(owner, s32 *, 0x60);
    entry = (void *)(next - 0x30);
    records = next - 0x10;
    begin = M2C_FIELD(entry, s32 *, 0x24);
    if ((u32) ((s32) (M2C_FIELD(entry, s32 *, 0x2C) - begin) >> 6) < 4U) {
        cursor = M2C_FIELD(entry, s32 **, 0x28);
        allocation = func_0036EDAC(0x100, &D_006EC600, &D_006EC5B0);
        position = (s32)cursor - begin;
        newBegin = allocation;
        position = position >> 6;
        func_0050FC88(begin, cursor, allocation, 0);
        position <<= 6;
        position = newBegin + position;
        func_005123EC(M2C_FIELD(entry, s32 *, 0x24), M2C_FIELD(entry, s32 *, 0x28), 0);
        oldBegin = M2C_FIELD(entry, s32 *, 0x24);
        func_00512370(records, oldBegin, (s32) (M2C_FIELD(entry, s32 *, 0x2C) - oldBegin) >> 6);
        M2C_FIELD(entry, s32 **, 0x28) = (s32 *) position;
        M2C_FIELD(entry, s32 *, 0x2C) = (s32) (newBegin + 0x100);
        /* matching device: publish the allocation base after its end and limit. */
        __asm__("" ::: "memory");
        M2C_FIELD(entry, s32 *, 0x24) = newBegin;
    }

    return (((s32) (M2C_FIELD(owner, s32 *, 0x60) - M2C_FIELD(owner, s32 *, 0x5C)) >> 4) * 0xAAAAAAAB) - 1;
}
