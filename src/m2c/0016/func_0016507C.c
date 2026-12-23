typedef float (*Handler)(float);
float func_0049C590(void);
float func_0049EA94();
float func_0049EAA8(float);
float func_0049EAB0(float);
float func_0049EAB8(float);
float func_0049EAC4(float);

Handler func_0016507C(unsigned i)
{
    switch (i) {
    case 2: return func_0049EAA8;
    case 0:
    default: return (Handler)func_0049C590;
    case 1: return (Handler)func_0049EA94;
    case 3: return func_0049EAB0;
    case 4: return func_0049EAB8;
    case 5: return func_0049EAC4;
    }
}
