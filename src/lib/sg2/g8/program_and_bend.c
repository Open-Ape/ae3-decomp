typedef struct {
    int program;
    char pad[0x28];
    int bend;
    char pad2[0x30];
    int instrument;
    int data;
    char pad3[8];
} Ch;

typedef struct {
    int bank;
    int owner;
    char pad[0x2B4];
    Ch ch[16];
} Player;

unsigned char *D_0072C618;
int D_0072C61C;
void func_004037C0(int);
Player *func_00403410(int);
int func_003FE108(int *, int, int);
int func_00402CF8(int, int);
int func_00402D90(int);
void func_003FE9E8(int, int);

void func_003FA980(void) {
    func_004037C0(D_0072C61C);
    Player *p = func_00403410(D_0072C61C);
    int ch = D_0072C618[0] & 15;
    p->ch[ch].program = D_0072C618[1];
    p->ch[ch].instrument = func_00402CF8(p->bank, D_0072C618[1]);
    p->ch[ch].data = func_00402D90(p->ch[ch].instrument);
}

void func_003FA9F0(void) {
    int list[48];
    func_004037C0(D_0072C61C);
    Player *p = func_00403410(D_0072C61C);
    int ch = D_0072C618[0];
    ch &= 15;
    int bend = (D_0072C618[1] + (D_0072C618[2] << 7));
    bend >>= 7;
    p->ch[ch].bend = bend;
    int i = func_003FE108(list, p->owner, ch) - 1;
    __asm__("" : "+r"(bend));
    for (; i >= 0; i--) {
        func_003FE9E8(list[i], bend);
    }
}
