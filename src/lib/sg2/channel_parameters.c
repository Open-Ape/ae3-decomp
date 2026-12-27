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

void Sg2Midi_ControlChange_volume(void)
{
    int ch = D_0072C618[0];
    ch &= 15;
    Player *p = sh_getPointer(D_0072C61C);
    p->channels[ch].word[2] = D_0072C618[2];
    Sg2Midi_updateChannelMix(ch);
}

void Sg2Midi_ControlChange_pan(void)
{
    int ch = D_0072C618[0];
    ch &= 15;
    Player *p = sh_getPointer(D_0072C61C);
    p->channels[ch].word[0] = D_0072C618[2];
    Sg2Midi_updateChannelMix(ch);
}

void Sg2Midi_ControlChange_expression(void)
{
    int ch = D_0072C618[0];
    ch &= 15;
    Player *p = sh_getPointer(D_0072C61C);
    p->channels[ch].word[5] = D_0072C618[2];
    Sg2Midi_updateChannelMix(ch);
}

void Sg2Midi_ControlChange_portamentoSwitch(void)
{
    sh_assertValid(D_0072C61C);
    Player *p = sh_getPointer(D_0072C61C);
    int ch = D_0072C618[0];
    ch &= 15;
    p->channels[ch].word[11] = D_0072C618[2];
}

void Sg2Midi_ControlChange_reverbDepth(void)
{
    sh_assertValid(D_0072C61C);
    Player *p = sh_getPointer(D_0072C61C);
    int ch = D_0072C618[0];
    ch &= 15;
    p->channels[ch].word[6] = D_0072C618[2];
}

void Sg2Midi_ControlChange_parameterLow(void)
{
    sh_assertValid(D_0072C61C);
    Player *p = sh_getPointer(D_0072C61C);
    int ch = D_0072C618[0];
    ch &= 15;
    p->channels[ch].byte[89] = D_0072C618[2];
}

void Sg2Midi_ControlChange_parameterHigh(void)
{
    sh_assertValid(D_0072C61C);
    Player *p = sh_getPointer(D_0072C61C);
    int ch = D_0072C618[0];
    ch &= 15;
    p->channels[ch].byte[88] = D_0072C618[2];
}

void Sg2Midi_ControlChange_portamentoTime(void)
{
    sh_assertValid(D_0072C61C);
    Player *p = sh_getPointer(D_0072C61C);
    int ch = D_0072C618[0];
    ch &= 15;
    p->channels[ch].scalar[12] = D_0072C618[2] * 0.08333333f;
}

void Sg2Midi_ControlChange_decayRate(void)
{
    sh_assertValid(D_0072C61C);
    Player *p = sh_getPointer(D_0072C61C);
    int ch = D_0072C618[0];
    ch &= 15;
    if (D_0072C618[2] > 15)
        D_0072C618[2] = 15;
    p->channels[ch].half[41] = (D_0072C618[2] << 1) & 0xF0;
}

void Sg2Midi_ControlChange_releaseRate(void)
{
    sh_assertValid(D_0072C61C);
    Player *p = sh_getPointer(D_0072C61C);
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

void Sg2Midi_ControlChange_attackRate(void)
{
    sh_assertValid(D_0072C61C);
    Player *p = sh_getPointer(D_0072C61C);
    int ch = D_0072C618[0];
    ch &= 15;
    if (D_0072C618[2] > 127)
        D_0072C618[2] = 127;
    p->channels[ch].half[40] = (D_0072C618[2] << 8) & 0x7F00;
}

void Sg2Midi_ControlChange_sustainPedal(void)
{
    int ch = D_0072C618[0];
    ch &= 15;
    sh_assertValid(D_0072C61C);
    Player *p = sh_getPointer(D_0072C61C);
    if (D_0072C618[2] < 126) {
        p->channels[ch].word[9] = 0;
        Sg2Slot_releaseHeld(p->owner, ch);
    } else {
        p->channels[ch].word[9] = 1;
    }
}

void Sg2Midi_ControlChange_sustainRate(void)
{
    sh_assertValid(D_0072C61C);
    Player *p = sh_getPointer(D_0072C61C);
    int ch = D_0072C618[0] & 15;
    int value = D_0072C618[2] * 2 - 128;
    if (value < 0)
        value |= 0x100;
    p->channels[ch].half[42] = ((unsigned)value << 6) & 0x7FC0;
}

int D_0072C614;
void Sg2Mod_setParam(int, int, int, int);
void Sg2Reverb_setMode(int, int);
void Sg2Reverb_setDepth(int, int);
void Sg2Reverb_setDelay(int, int);
void Sg2Reverb_setFeedback(int, int);
void Sg2Reverb_apply(int);

void Sg2Midi_ControlChange_dataEntry(void)
{
    sh_assertValid(D_0072C61C);
    Player *p = sh_getPointer(D_0072C61C);
    int ch = D_0072C618[0] & 15;
    signed char *params = (signed char *)&p->channels[ch].byte[88];
    p->channels[ch].byte[90] = D_0072C618[2];
    switch (params[0]) {
    case 0:
        switch (params[1]) {
        case 0: Sg2Reverb_setMode(0, params[2]); break;
        case 1: Sg2Reverb_setDepth(0, params[2]); break;
        case 2: Sg2Reverb_setDelay(0, params[2]); break;
        case 3: Sg2Reverb_setFeedback(0, params[2]); break;
        case 127: Sg2Reverb_apply(0); break;
        }
        break;
    case 1:
        switch (params[1]) {
        case 0: Sg2Reverb_setMode(1, params[2]); break;
        case 1: Sg2Reverb_setDepth(1, params[2]); break;
        case 2: Sg2Reverb_setDelay(1, params[2]); break;
        case 3: Sg2Reverb_setFeedback(1, params[2]); break;
        case 127: Sg2Reverb_apply(1); break;
        }
        break;
    case 2:
        if (!params[1])
            Sg2Mod_setParam(D_0072C614, 0x800, params[2], 0);
        break;
    }
}
