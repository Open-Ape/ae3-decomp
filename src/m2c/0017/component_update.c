typedef struct { int pad[2]; char *data; } Owner;
void func_0017D92C(void *);
void func_00199AE0(void *);
void func_00199EA4(void *);
void func_0019A108(void *);
void func_001A7134(void *);
void func_0019A4C4(void *);

void func_00174CB0(Owner *p)
{
    int i;
    func_0017D92C(p->data + 0x610);
    for (i = 0; i < 2; i++)
        func_00199AE0(p->data + i * 0x1C + 0x6E0);
    func_00199EA4(p->data + 0x720);
    func_0019A108(p->data + 0x780);
    for (i = 0; i < 3; i++)
        func_001A7134(p->data + i * 0x60 + 0x790);
    func_0019A4C4(p->data + 0x8B0);
    /* The EE caller returns here instead of tail-calling the final update. */
    __asm__ volatile("" ::: "memory");
}
