typedef union {
    int word[28];
    float scalar[28];
    unsigned short half[56];
    unsigned char byte[112];
} Channel;
typedef struct {
    int unknown, owner;
    char pad[0x2B8];
    Channel channels[16];
} Player;

unsigned char *D_0072C618;
int D_0072C61C;
void func_004037C0(int);
Player *func_00403410(int);
void func_003FAB98(int);
void func_003FF3D0(int, int);

void func_003FA640(void)
{
    func_004037C0(D_0072C61C);
    Player *p = func_00403410(D_0072C61C);
    short pair[2];
    int byte = D_0072C618[0];
    int ch = byte & 15;
    unsigned mode = D_0072C618[2];
    register int valid __asm__("t5") = mode < 4;
    if (!valid)
        pair[0] = pair[1] = -1;
    else if (mode == 2) {
        pair[0] = 1;
        pair[1] = -1;
    } else if (mode == 1) {
        pair[1] = 1;
        pair[0] = -1;
    } else
        pair[0] = pair[1] = 1;
    p->channels[ch].half[28] = pair[0];
    p->channels[ch].half[29] = pair[1];
}

int func_003FE108(int *, int, int);
void func_003FEC18(int, int, int);
int func_00400890(int);
void func_003FFA08(int, unsigned);

void func_003FA868(void)
{
    int list[48];
    func_004037C0(D_0072C61C);
    Player *p = func_00403410(D_0072C61C);
    int ch = D_0072C618[0];
    int i;
    for (i = func_003FE108(list, p->owner, ch & 15) - 1; i >= 0; i--) {
        int bank = func_00400890(list[i]) >= 24;
        unsigned mask = func_00400890(list[i]) < 24
            ? 1u << func_00400890(list[i])
            : 1u << (func_00400890(list[i]) - 24);
        func_003FFA08(bank, mask);
    }
}

void func_003FA780(void)
{
    int list[48];
    func_004037C0(D_0072C61C);
    Player *p = func_00403410(D_0072C61C);
    int ch = D_0072C618[0];
    int i;
    for (i = func_003FE108(list, p->owner, ch & 15) - 1; i >= 0; i--) {
        func_003FEC18(list[i], 0, 8);
        int bank = func_00400890(list[i]) >= 24;
        unsigned mask = func_00400890(list[i]) < 24
            ? 1u << func_00400890(list[i])
            : 1u << (func_00400890(list[i]) - 24);
        func_003FFA08(bank, mask);
    }
}
