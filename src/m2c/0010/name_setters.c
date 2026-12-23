typedef unsigned int Quad __attribute__((mode(TI)));
typedef struct { Quad low, high; } Name;
extern void Octaword_fromText(Name *, const char *);

void func_0010D104(Name *self, const char *key)
{
    Name name;
    Octaword_fromText(&name, key);
    self[2] = name;
}

void func_00618A70(void **p, const char *key)
{
    Name name;
    Quad *target = p[1];
    Octaword_fromText(&name, key);
    target[7] = name.low;
    target[8] = name.high;
}
