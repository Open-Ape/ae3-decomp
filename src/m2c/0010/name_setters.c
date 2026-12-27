typedef unsigned int Quad __attribute__((mode(TI)));
typedef struct { Quad low, high; } Name;
extern void Octaword_fromText(Name *, const char *);

