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

void func_003FA290(void)
{
    int ch = D_0072C618[0];
    ch &= 15;
    Player *p = func_00403410(D_0072C61C);
    p->channels[ch].word[2] = D_0072C618[2];
    func_003FAB98(ch);
}

void func_003FA2E0(void)
{
    int ch = D_0072C618[0];
    ch &= 15;
    Player *p = func_00403410(D_0072C61C);
    p->channels[ch].word[0] = D_0072C618[2];
    func_003FAB98(ch);
}

void func_003FA330(void)
{
    int ch = D_0072C618[0];
    ch &= 15;
    Player *p = func_00403410(D_0072C61C);
    p->channels[ch].word[5] = D_0072C618[2];
    func_003FAB98(ch);
}

void func_003FA408(void)
{
    func_004037C0(D_0072C61C);
    Player *p = func_00403410(D_0072C61C);
    int ch = D_0072C618[0];
    ch &= 15;
    p->channels[ch].word[11] = D_0072C618[2];
}

void func_003FA5F8(void)
{
    func_004037C0(D_0072C61C);
    Player *p = func_00403410(D_0072C61C);
    int ch = D_0072C618[0];
    ch &= 15;
    p->channels[ch].word[6] = D_0072C618[2];
}

void func_003FA6F0(void)
{
    func_004037C0(D_0072C61C);
    Player *p = func_00403410(D_0072C61C);
    int ch = D_0072C618[0];
    ch &= 15;
    p->channels[ch].byte[89] = D_0072C618[2];
}

void func_003FA738(void)
{
    func_004037C0(D_0072C61C);
    Player *p = func_00403410(D_0072C61C);
    int ch = D_0072C618[0];
    ch &= 15;
    p->channels[ch].byte[88] = D_0072C618[2];
}

void func_003FA0A0(void)
{
    func_004037C0(D_0072C61C);
    Player *p = func_00403410(D_0072C61C);
    int ch = D_0072C618[0];
    ch &= 15;
    p->channels[ch].scalar[12] = D_0072C618[2] * 0.08333333f;
}

void func_003FA4B8(void)
{
    func_004037C0(D_0072C61C);
    Player *p = func_00403410(D_0072C61C);
    int ch = D_0072C618[0];
    ch &= 15;
    if (D_0072C618[2] > 15)
        D_0072C618[2] = 15;
    p->channels[ch].half[41] = (D_0072C618[2] << 1) & 0xF0;
}

void func_003FA520(void)
{
    func_004037C0(D_0072C61C);
    Player *p = func_00403410(D_0072C61C);
    int ch = D_0072C618[0];
    ch &= 15;
    if (D_0072C618[2] > 31)
        D_0072C618[2] = 31;
    unsigned long value = D_0072C618[2];
    value >>= 2;
    /* Keep the EE's 64-bit right shift before narrowing the low word. */
    unsigned bits;
    __asm__("" : "=r"(bits) : "0"(value));
    p->channels[ch].half[43] = bits & 31;
}

void func_003FA588(void)
{
    func_004037C0(D_0072C61C);
    Player *p = func_00403410(D_0072C61C);
    int ch = D_0072C618[0];
    ch &= 15;
    if (D_0072C618[2] > 127)
        D_0072C618[2] = 127;
    p->channels[ch].half[40] = (D_0072C618[2] << 8) & 0x7F00;
}

void func_003FA390(void)
{
    int ch = D_0072C618[0];
    ch &= 15;
    func_004037C0(D_0072C61C);
    Player *p = func_00403410(D_0072C61C);
    if (D_0072C618[2] < 126) {
        p->channels[ch].word[9] = 0;
        func_003FF3D0(p->owner, ch);
    } else {
        p->channels[ch].word[9] = 1;
    }
}

void func_003FA450(void)
{
    func_004037C0(D_0072C61C);
    Player *p = func_00403410(D_0072C61C);
    int ch = D_0072C618[0] & 15;
    int value = D_0072C618[2] * 2 - 128;
    if (value < 0)
        value |= 0x100;
    p->channels[ch].half[42] = ((unsigned)value << 6) & 0x7FC0;
}

int D_0072C614;
void func_003F9158(int, int, int, int);
void func_003F6540(int, int);
void func_003F65A8(int, int);
void func_003F6698(int, int);
void func_003F6700(int, int);
void func_003F6768(int);

void func_003FA100(void)
{
    func_004037C0(D_0072C61C);
    Player *p = func_00403410(D_0072C61C);
    int ch = D_0072C618[0] & 15;
    signed char *params = (signed char *)&p->channels[ch].byte[88];
    p->channels[ch].byte[90] = D_0072C618[2];
    switch (params[0]) {
    case 0:
        switch (params[1]) {
        case 0: func_003F6540(0, params[2]); break;
        case 1: func_003F65A8(0, params[2]); break;
        case 2: func_003F6698(0, params[2]); break;
        case 3: func_003F6700(0, params[2]); break;
        case 127: func_003F6768(0); break;
        }
        break;
    case 1:
        switch (params[1]) {
        case 0: func_003F6540(1, params[2]); break;
        case 1: func_003F65A8(1, params[2]); break;
        case 2: func_003F6698(1, params[2]); break;
        case 3: func_003F6700(1, params[2]); break;
        case 127: func_003F6768(1); break;
        }
        break;
    case 2:
        if (!params[1])
            func_003F9158(D_0072C614, 0x800, params[2], 0);
        break;
    }
}
