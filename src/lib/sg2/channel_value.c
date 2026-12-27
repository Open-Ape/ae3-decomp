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
void sh_assertValid(int);
Player *sh_getPointer(int);

void Sg2Midi_ControlChange_bankSelect(void) {
    sh_assertValid(D_0072C61C);
    Player *p = sh_getPointer(D_0072C61C);
    p->ch[D_0072C618[0] & 15].value = D_0072C618[2];
}
