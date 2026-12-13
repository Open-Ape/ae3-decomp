typedef struct {
    int time, value, pad[4], velocity, note, pad2[6], mode, unk, index, pad3[9], handle, result;
} Channel;

typedef struct {
    int id, owner;
    char pad[0x2AC];
    Channel ch[16];
} Player;

unsigned char *D_0072C618;
int D_0072C61C;
void func_004037C0(int);
Player *func_00403410(int);

void func_003F9DF8(void) {
    func_004037C0(D_0072C61C);
    Player *p = func_00403410(D_0072C61C);
    p->ch[D_0072C618[0] & 15].value = D_0072C618[2];
}
