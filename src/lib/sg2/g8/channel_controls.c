typedef struct {
    int values[4];
    char pad[0x60];
} Ch;

typedef struct {
    int unk0;
    int owner;
    char pad[0x2F8];
    Ch ch[16];
} Player;

unsigned char *D_0072C618;
int D_0072C61C;
void func_004037C0(int);
Player *func_00403410(int);
int func_003FE108(int *, int, int);
void func_003FEEA8(int, int);

void func_003F9E40(void) {
    int list[48];
    int ch = D_0072C618[0];
    ch &= 15;
    Player *p;

    func_004037C0(D_0072C61C);
    p = func_00403410(D_0072C61C);
    p->ch[ch].values[1] = D_0072C618[2];
    int i = func_003FE108(list, p->owner, ch) - 1;
    __asm__("" : "+r"(i));
    for (; i >= 0; i--) {
        func_003FEEA8(list[i], D_0072C618[2]);
    }
}

void func_003FEDF8(int, int);

void func_003F9ED8(void) {
    int list[48];
    int ch = D_0072C618[0];
    ch &= 15;
    Player *p;

    func_004037C0(D_0072C61C);
    p = func_00403410(D_0072C61C);
    p->ch[ch].values[0] = D_0072C618[2];
    int i = func_003FE108(list, p->owner, ch) - 1;
    __asm__("" : "+r"(i));
    for (; i >= 0; i--) {
        func_003FEDF8(list[i], D_0072C618[2]);
    }
}

void func_003FF088(int, int);

void func_003F9F70(void) {
    int list[48];
    int ch = D_0072C618[0];
    ch &= 15;
    Player *p;

    func_004037C0(D_0072C61C);
    p = func_00403410(D_0072C61C);
    p->ch[ch].values[3] = D_0072C618[2];
    int i = func_003FE108(list, p->owner, ch) - 1;
    __asm__("" : "+r"(i));
    for (; i >= 0; i--) {
        func_003FF088(list[i], D_0072C618[2]);
    }
}

void func_003FEFA0(int, int);

void func_003FA008(void) {
    int list[48];
    int ch = D_0072C618[0];
    ch &= 15;
    Player *p;

    func_004037C0(D_0072C61C);
    p = func_00403410(D_0072C61C);
    p->ch[ch].values[2] = D_0072C618[2];
    int i = func_003FE108(list, p->owner, ch) - 1;
    __asm__("" : "+r"(i));
    for (; i >= 0; i--) {
        func_003FEFA0(list[i], D_0072C618[2]);
    }
}
