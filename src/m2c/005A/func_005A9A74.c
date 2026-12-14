typedef struct {
    char pad[0x204];
    float a,b,c,d,e,f;
    int flags;
    float g,h;
} State;

void func_005A9A74(void *self, State *p) {
    p->flags &= ~0x40;
    p->b = 0.1f;
    p->f = 50.0f;
    p->g = 30.0f;
    p->h = 0.4f;
    p->a = -200.0f;
    p->d = 100.0f;
    p->c = 10.0f;
    p->e = 0.1f;
}
