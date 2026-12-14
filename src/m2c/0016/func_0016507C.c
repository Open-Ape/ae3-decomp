typedef void (*Handler)(void);
void func_0049C590(void);
void func_0049EA94(void);
void func_0049EAA8(void);
void func_0049EAB0(void);
void func_0049EAB8(void);
void func_0049EAC4(void);

Handler func_0016507C(unsigned i)
{
    switch (i) {
    case 2: return func_0049EAA8;
    case 0:
    default: return func_0049C590;
    case 1: return func_0049EA94;
    case 3: return func_0049EAB0;
    case 4: return func_0049EAB8;
    case 5: return func_0049EAC4;
    }
}
