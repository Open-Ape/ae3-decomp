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
void sh_assertValid(int);
Player *sh_getPointer(int);
int Sg2Slot_listOfOwnerChannel(int *, int, int);
void Sg2Slot_setVibratoDepth(int, int);

void Sg2Midi_ControlChange_vibratoDepth(void) {
    int list[48];
    int ch = D_0072C618[0];
    ch &= 15;
    Player *p;

    sh_assertValid(D_0072C61C);
    p = sh_getPointer(D_0072C61C);
    p->ch[ch].values[1] = D_0072C618[2];
    int i = Sg2Slot_listOfOwnerChannel(list, p->owner, ch) - 1;
    __asm__("" : "+r"(i));
    for (; i >= 0; i--) {
        Sg2Slot_setVibratoDepth(list[i], D_0072C618[2]);
    }
}

void Sg2Slot_setVibratoSpeed(int, int);

void Sg2Midi_ControlChange_vibratoSpeed(void) {
    int list[48];
    int ch = D_0072C618[0];
    ch &= 15;
    Player *p;

    sh_assertValid(D_0072C61C);
    p = sh_getPointer(D_0072C61C);
    p->ch[ch].values[0] = D_0072C618[2];
    int i = Sg2Slot_listOfOwnerChannel(list, p->owner, ch) - 1;
    __asm__("" : "+r"(i));
    for (; i >= 0; i--) {
        Sg2Slot_setVibratoSpeed(list[i], D_0072C618[2]);
    }
}

void Sg2Slot_setSecondModulationDepth(int, int);

void Sg2Midi_ControlChange_secondModulationDepth(void) {
    int list[48];
    int ch = D_0072C618[0];
    ch &= 15;
    Player *p;

    sh_assertValid(D_0072C61C);
    p = sh_getPointer(D_0072C61C);
    p->ch[ch].values[3] = D_0072C618[2];
    int i = Sg2Slot_listOfOwnerChannel(list, p->owner, ch) - 1;
    __asm__("" : "+r"(i));
    for (; i >= 0; i--) {
        Sg2Slot_setSecondModulationDepth(list[i], D_0072C618[2]);
    }
}

void Sg2Slot_setSecondModulationSpeed(int, int);

void Sg2Midi_ControlChange_secondModulationSpeed(void) {
    int list[48];
    int ch = D_0072C618[0];
    ch &= 15;
    Player *p;

    sh_assertValid(D_0072C61C);
    p = sh_getPointer(D_0072C61C);
    p->ch[ch].values[2] = D_0072C618[2];
    int i = Sg2Slot_listOfOwnerChannel(list, p->owner, ch) - 1;
    __asm__("" : "+r"(i));
    for (; i >= 0; i--) {
        Sg2Slot_setSecondModulationSpeed(list[i], D_0072C618[2]);
    }
}
