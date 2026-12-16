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

/* EE packed comparisons leave the signed result in the low word. */
static inline int maximum(int a, int b)
{
    int r;
    __asm__("pmaxw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b));
    __asm__("sll %0,%1,0" : "=r"(r) : "r"(r));
    return r;
}

static inline int clamp(int value, int limit)
{
    int r;
    value = maximum(value, 0);
    __asm__("pminw %0,%1,%2" : "=r"(r) : "r"(value), "0"(limit));
    __asm__("sll %0,%1,0" : "=r"(r) : "r"(r));
    return r;
}

static inline float bound(float value, float limit)
{
    __asm__("max.s %0,%1,%2" : "=f"(value) : "f"(value), "f"(0.0f));
    __asm__("min.s %0,%1,%2" : "=f"(value) : "f"(value), "f"(limit));
    return value;
}

int func_0026FA1C(Status *p, int delta)
{
    return p->left = clamp(p->left + delta, 99);
}

float func_0026FA78(Status *p, float delta)
{
    return p->life = bound(p->life + delta, 100.0f);
}

float func_0026FAA0(Status *p, float delta)
{
    float e = p->gear.energy + delta;
    __asm__("max.s %0,%1,%2" : "=f"(e) : "f"(e), "f"(0.0f));
    float cap = p->gear.capacity;
    __asm__("min.s %0,%1,%2" : "=f"(e) : "f"(e), "f"(cap));
    p->gear.energy = e;
    return e;
}

int func_0026FAC0(Status *p, int delta)
{
    return p->chips = clamp(p->chips + delta, 9999);
}
