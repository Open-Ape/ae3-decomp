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
void sh_assertValid(int);
Player *sh_getPointer(int);
int Sg2Slot_listOfOwnerChannel(int *, int, int);
int vab_getProgram(int, int);
int vab_getTones(int);
void Sg2Slot_setPitchBend(int, int);

void Sg2Midi_programChange(void) {
    sh_assertValid(D_0072C61C);
    Player *p = sh_getPointer(D_0072C61C);
    int ch = D_0072C618[0] & 15;
    p->ch[ch].program = D_0072C618[1];
    p->ch[ch].instrument = vab_getProgram(p->bank, D_0072C618[1]);
    p->ch[ch].data = vab_getTones(p->ch[ch].instrument);
}

void Sg2Midi_pitchBend(void) {
    int list[48];
    sh_assertValid(D_0072C61C);
    Player *p = sh_getPointer(D_0072C61C);
    int ch = D_0072C618[0];
    ch &= 15;
    int bend = (D_0072C618[1] + (D_0072C618[2] << 7));
    bend >>= 7;
    p->ch[ch].bend = bend;
    int i = Sg2Slot_listOfOwnerChannel(list, p->owner, ch) - 1;
    __asm__("" : "+r"(bend));
    for (; i >= 0; i--) {
        Sg2Slot_setPitchBend(list[i], bend);
    }
}
