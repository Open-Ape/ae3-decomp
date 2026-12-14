typedef struct { int x, y; } Pair;
extern Pair D_0070A0F0;
int func_00351218(void *);

int func_00582CE0(char *self) {
    /* matching device: keep both transferred words live through the loads */
    register Pair *p asm("t6") = &D_0070A0F0;
    register int x asm("t7") = D_0070A0F0.x;
    register int y asm("t6") = p->y;
    asm("" : "+r"(x));
    ((Pair *)(self + 0x2C))->x = x;
    ((Pair *)(self + 0x2C))->y = y;
    return func_00351218(self);
}
