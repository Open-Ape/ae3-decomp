typedef struct {
    char pad[0x204];
    float a,b,c,d,e,f;
    int flags;
    float g,h;
} State;

void func_005890C4(void *self, State *p) {
    p->flags &= ~0x40;
    p->b = 5.0f;
    p->f = 4.0f;
    p->g = 60.0f;
    p->h = 10.0f;
    p->a = 20.0f;
    p->d = 35.0f;
    p->c = 2.0f;
    p->e = 5.0f;
}
