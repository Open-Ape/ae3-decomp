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

float func_0026FAA0(Status *p, float delta)
{
    float e = p->gear.energy + delta;
    __asm__("max.s %0,%1,%2" : "=f"(e) : "f"(e), "f"(0.0f));
    float cap = p->gear.capacity;
    __asm__("min.s %0,%1,%2" : "=f"(e) : "f"(e), "f"(cap));
    p->gear.energy = e;
    return e;
}

