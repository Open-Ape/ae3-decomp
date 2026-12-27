typedef unsigned int Quad __attribute__((mode(TI)));
typedef struct { Quad low, high; } Name;
extern void Octaword_fromText(Name *, const char *);

void StationAkiePart_setNext(void **p, const char *key)
{
    Name name;
    Quad *target = p[1];
    Octaword_fromText(&name, key);
    target[7] = name.low;
    target[8] = name.high;
}
