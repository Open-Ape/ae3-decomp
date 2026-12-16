#include "common.h"

typedef struct {
    int type, left;
    float life;
    struct {
        int costume, timer;
        float energy, capacity;
        int costumes[8], gadgets[12], assigned[4];
    } gear;
    int current, ammoType, ammo[3], ammoMax[3], car, cars[4], dance, dances[4], chips, maxChips;
} Status;

/* matching device: packed min/max leave the signed result in the low word. */
void func_0026FAE8(Status *p, int i, int value)
{
    int r;
    int limit = p->ammoMax[i];
    /* matching device: sign-extend the low word after forming the address. */
    u8 *e;
    __asm__("pmaxw %0,%1,%2" : "=r"(value) : "r"(value), "r"(0));
    __asm__("addu %0,%1,%2" : "=r"(e) : "r"(p), "r"(i * 4));
    __asm__("sll %0,%1,0" : "=r"(value) : "r"(value), "r"(e), "r"(limit));
    __asm__("pminw %0,%1,%2" : "=r"(r) : "r"(value), "0"(limit));
    __asm__("sll %0,%1,0" : "=r"(r) : "r"(r));
    *(int *)(e + 0x84) = r;
}
