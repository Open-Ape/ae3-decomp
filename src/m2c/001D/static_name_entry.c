typedef unsigned int Quad __attribute__((mode(TI)));
typedef struct { Quad low, high; } Name;
typedef struct { char flag; Name name; short value; } Entry;
/* D_00735B80 is the name field at D_00735B70 + 0x10. */
extern Name D_00735B80;
extern Entry D_00735B70;
extern const char D_006DB430[];
extern void Octaword_fromText(Name *, const char *);

void func_001DE5B8(int init, int priority)
{
    if (((priority ^ 65535) | (init ^ 1)) == 0) {
        Name name;
        D_00735B70.flag = 0;
        Octaword_fromText(&name, D_006DB430);
        D_00735B80.low = name.low;
        D_00735B70.name.high = name.high;
        D_00735B70.value = -21;
    }
}
