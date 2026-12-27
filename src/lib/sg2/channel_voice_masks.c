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
void sh_assertValid(int);
Player *sh_getPointer(int);
void Sg2Midi_updateChannelMix(int);
void Sg2Slot_releaseHeld(int, int);

void Sg2Midi_ControlChange_volumePhase(void)
{
    sh_assertValid(D_0072C61C);
    Player *p = sh_getPointer(D_0072C61C);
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

int Sg2Slot_listOfOwnerChannel(int *, int, int);
void Sg2Slot_setEnvelope(int, int, int);
int Sg2SlotHandle_toIndex(int);
void Sg2Slot_addKeyOff(int, unsigned);

void Sg2Midi_ControlChange_allNotesOff(void)
{
    int list[48];
    sh_assertValid(D_0072C61C);
    Player *p = sh_getPointer(D_0072C61C);
    int ch = D_0072C618[0];
    int i;
    for (i = Sg2Slot_listOfOwnerChannel(list, p->owner, ch & 15) - 1; i >= 0; i--) {
        int bank = Sg2SlotHandle_toIndex(list[i]) >= 24;
        unsigned mask = Sg2SlotHandle_toIndex(list[i]) < 24
            ? 1u << Sg2SlotHandle_toIndex(list[i])
            : 1u << (Sg2SlotHandle_toIndex(list[i]) - 24);
        Sg2Slot_addKeyOff(bank, mask);
    }
}

void Sg2Midi_ControlChange_allSoundOff(void)
{
    int list[48];
    sh_assertValid(D_0072C61C);
    Player *p = sh_getPointer(D_0072C61C);
    int ch = D_0072C618[0];
    int i;
    for (i = Sg2Slot_listOfOwnerChannel(list, p->owner, ch & 15) - 1; i >= 0; i--) {
        Sg2Slot_setEnvelope(list[i], 0, 8);
        int bank = Sg2SlotHandle_toIndex(list[i]) >= 24;
        unsigned mask = Sg2SlotHandle_toIndex(list[i]) < 24
            ? 1u << Sg2SlotHandle_toIndex(list[i])
            : 1u << (Sg2SlotHandle_toIndex(list[i]) - 24);
        Sg2Slot_addKeyOff(bank, mask);
    }
}
