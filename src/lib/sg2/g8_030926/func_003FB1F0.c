#include "common.h"

/* One of the 16 channels of a player. */
typedef struct {
    s32 bank;
    u8 pad04[8];
    s32 volume;
    s32 muted;
    s32 factor14;
    s32 program;
    s32 note;
    s32 factor20;
    s32 allocation;
    u8 pad28[4];
    s32 transposed;
    s32 noise;
    s32 value34;
    u8 pad38[4];
    f32 glide;
    u8 pad40[4];
    s16 bend_down;
    s16 bend_up;
    s32 value48;
    s32 value4C;
    s32 value50;
    s32 value54;
    s32 value58;
    u16 attack;
    u16 decay;
    u16 sustain;
    u16 release;
    u8 pad64[4];
    u8 *header;
    struct Tone *tones;
} Channel;

typedef struct Tone {
    u8 low;
    u8 high;
    u8 center;
    s8 fine;
    u16 address;
    u16 adsr1;
    u16 adsr2;
    u8 padA;
    u8 volume;
    u8 pan;
    u8 priority;
    u8 curve;
    u8 flags;
} Tone;

typedef struct {
    s32 bank;
    s32 owner;
    s32 shift;
    s32 base;
    u8 pad10[8];
    s32 type;
    u8 pad1C[0x10];
    s32 volume_left;
    s32 volume_right;
    u8 pad34[4];
    s32 paused;
    s32 polyphonic;
    s32 value40;
    s32 transpose;
    s32 value48;
    u8 pad4C[0xC];
    s32 curve_count;
    s32 curve_base;
    u16 *curves;
    u8 pad64[0x250];
    Channel channels[16];
} Player;

Player *func_00403410(s32);
void func_004037C0(s32);
s32 func_00400B58(s32);
s32 func_00400890(s32);
s32 func_00400900(s32);
void func_003FE360(s32, s32, s32, s32, s32, s32);
void func_003FEDA0(s32, s32);
void func_003FE998(s32, s32);
void func_003FE9E8(s32, s32);
void func_003FEDF8(s32, s32);
void func_003FEEA8(s32, s32);
void func_003FEFA0(s32, s32);
void func_003FF088(s32, s32);
void func_003FED58(s32);
void func_003FFA78(s32, s32);
void func_003FFAE8(s32, s32);
void func_003FF948(s32, s32);
void func_003FEBC0(s32, s32);
void func_003FEA40(s32, s32, s32, s32, s32, s32);
void func_003FE850(s32, s32);
void func_003FE8C8(s32, s32);
void func_003FE940(s32, s32);
void func_003FECA8(s32, s32, s32);
void func_003FE5D0(s32, s32, s32);
void func_003FE6D0(s32, s32);
void func_003FE7F8(s32, s32);
void func_003FE480(s32, s32);
void func_003FEC18(s32, s32, s32);
s32 func_003F9BF0(Channel *);
s32 func_003FE280(s32 *, s32, s32, s32, s32);
void func_003FF2A8(s32, s32, f32);
s32 Sg2SlotSearchParamOlder1(s32, s32, s32, s32);
s32 Sg2SlotSearchTypeOlder(s32, s32);
s32 func_003F9158(s32, s32, s32, s32);
void func_003F81C8(s32);
void func_003F82A0(s32);
u32 func_003F63C0(void);
s32 func_003FDEC8(s32 *, s32, s32, s32);
s32 func_003FE1B8(s32 *, s32, s32, s32);
s32 func_003FF340(s32);
s32 func_003FF388(s32);
void func_003FF170(s32, f32, f32);
void func_003FF1D8(s32, f32, f32);
void func_003FF240(s32, f32, f32);
extern Tone *D_00746FB0[48];
s32 D_0072C614;
u8 *D_0072C618;
s32 D_0072C61C;

#define CORE(v) ((v) >= 24)
#define VOICE_BIT(v) ((v) < 24 ? 1 << (v) : 1 << ((v) - 24))

void func_003FB1F0(s32 channel)
{
    s32 list[48];
    Player *player;
    Channel *ch;
    u8 *header;
    Tone *tone;
    s32 last, multi, transpose, address, note, start, i, voice, volume, a1, a2;

    func_004037C0(D_0072C61C);
    player = func_00403410(D_0072C61C);
    ch = &player->channels[channel];

    if (player->paused)
        return;
    if (player->volume_left == 0 && player->volume_right == 0)
        return;
    if (player->polyphonic == 0)
        return;
    if (ch->muted || ch->factor14 == 0 || ch->program == 0 || ch->factor20 == 0)
        return;
    header = ch->header;
    if (header == 0)
        return;
    tone = ch->tones;
    if (tone == 0)
        return;
    if (ch->transposed) {
        note = ch->note + player->transpose;
        transpose = player->transpose;
    } else {
        note = ch->note;
        transpose = 0;
    }
    if (header[6] - note > 0)
        return;
    multi = 0;
    if (header[0] == 0xFF) {
        last = note - header[6];
        start = last;
    } else {
        if (header[0] & 0x80) {
            last = header[0] - 0x80;
            multi = 1;
        } else {
            last = header[0];
        }
        start = 0;
    }
    tone += start;
    for (i = start; i <= last; i++, tone++) {
        if ((note >= tone->low && note <= tone->high) || header[0] == 0xFF) {
            s32 curve, type;
            s64 value;
            if (tone->priority == 0xFF)
                return;
            address = (tone->address << player->shift) + player->base;
            if (func_003FE280(list, player->owner, channel, address, tone->center) > 0) {
                func_003FF2A8(list[0], ch->note, ch->glide);
                continue;
            }
            type = player->type;
            voice = func_00400B58(type);
            if (voice == -1) {
                voice = Sg2SlotSearchParamOlder1(type, 1, player->owner, channel);
                if (voice == -1)
                    voice = Sg2SlotSearchTypeOlder(type, 1);
            }
            func_003FE360(1, voice, player->owner, player->bank, channel, 0);
            curve = !(tone->flags & 0x40) ? tone->curve : header[5];
            if (player->curve_count > 0)
                func_003FEDA0(voice, player->curve_base + player->curves[curve]);
            func_003FE998(voice, (tone->flags & 0x10) ? header[4] : tone->priority);
            func_003FE9E8(voice, ch->value34);
            if ((tone->flags & 0x20) || ch->value4C + ch->value50) {
                func_003FEDF8(voice, ch->value4C);
                func_003FEEA8(voice, ch->value50);
            }
            if (ch->value54 + ch->value58) {
                func_003FEFA0(voice, ch->value54);
                func_003FF088(voice, ch->value58);
            }
            if (ch->noise)
                func_003FED58(voice);
            if (func_00400900(voice)) {
                if (ch->allocation == 0x7F || (tone->flags & 0x80)) {
                    s32 core = func_00400890(voice) >= 24;
                    func_003FFA78(core, func_00400890(voice) < 24 ? 1 << func_00400890(voice)
                                                                  : 1 << (func_00400890(voice) - 24));
                } else {
                    s32 core = func_00400890(voice) >= 24;
                    func_003FFAE8(core, func_00400890(voice) < 24 ? 1 << func_00400890(voice)
                                                                  : 1 << (func_00400890(voice) - 24));
                }
            }
            func_003FEBC0(voice, player->value48);
            func_003FEA40(voice, ch->note, transpose, tone->center, tone->fine, ch->value48);
            func_003FE850(voice, player->value40);
            volume = ch->volume;
            if (volume >= 128)
                volume = 127;
            if (volume <= 0)
                volume = 1;
            func_003FE8C8(voice, volume);
            volume = tone->pan;
            if (volume >= 128)
                volume = 127;
            if (volume <= 0)
                volume = 1;
            func_003FE940(voice, volume);
            func_003FECA8(voice, ch->bend_down, ch->bend_up);
            func_003FE5D0(voice, player->volume_left, player->volume_right);
            value = ch->factor14;
            value *= ch->factor20;
            value *= ch->header[1];
            value *= tone->volume;
            func_003FE6D0(voice, value / 0x1F417FUL);
            func_003FE7F8(voice, func_003F9BF0(ch));
            func_003FE480(voice, address);
            a1 = tone->adsr1;
            if (ch->attack)
                a1 = (a1 & 0x80FF) | ch->attack;
            if (ch->decay)
                a1 = (a1 & 0xFF0F) | ch->decay;
            a2 = tone->adsr2;
            if (ch->sustain)
                a2 = (a2 & 0x803F) | ch->sustain;
            if (ch->release)
                a2 = (a2 & 0xFFE0) | ch->release;
            func_003FEC18(voice, a1, a2);
            if (func_00400900(voice)) {
                s32 core = func_00400890(voice) >= 24;
                func_003FF948(core, func_00400890(voice) < 24 ? 1 << func_00400890(voice)
                                                              : 1 << (func_00400890(voice) - 24));
                D_00746FB0[func_00400890(voice)] = tone;
            }
            if (!multi)
                return;
        }
    }
}

void func_003FB818(void)
{
    s32 list[48];
    Player *player;
    s32 i;

    func_004037C0(D_0072C61C);
    player = func_00403410(D_0072C61C);
    switch (D_0072C618[2]) {
    case 0x71:
        func_003F9158(D_0072C614, 1, D_0072C618[3], 0);
        break;
    case 0x72:
        func_003F9158(D_0072C614, 0x100, D_0072C618[3], D_0072C618[4]);
        break;
    case 0x73:
        func_003F9158(D_0072C614, 4, D_0072C618[3], 0);
        break;
    case 0x74:
        func_003F9158(D_0072C614, 8, D_0072C618[3], 0);
        break;
    case 0x76:
        func_003F9158(D_0072C614, 0x200,
                      ((D_0072C618[3] << 12) & 0xF000) | ((D_0072C618[4] << 8) & 0xF00) |
                          (D_0072C618[6] & 0xF) | ((D_0072C618[5] << 4) & 0xF0), 0);
        break;
    case 0x78:
        func_003F9158(D_0072C614, 0x800, D_0072C618[3], 0);
        break;
    case 0x7C:
        func_003F82A0(D_0072C614);
        break;
    case 0x7D:
        func_003F81C8(D_0072C614);
        break;
    case 0x7E: {
        s32 mode = D_0072C618[3];
        u8 time = D_0072C618[4];
        u8 time_low = D_0072C618[5];
        u8 value = D_0072C618[6];
        u8 value_low = D_0072C618[7];
        s32 low = D_0072C618[8];
        s32 high = D_0072C618[9];
        f32 tick = 60.0f / func_003F63C0();
        f32 step, target, delta;

        time <<= 4;
        time |= time_low;
        value <<= 4;
        value |= value_low;
        switch (mode) {
        case 0:
            for (i = func_003FDEC8(list, player->bank, low, high) - 1; i >= 0; i--) {
                delta = value - func_003FF388(list[i]);
                step = delta * tick * (1.0f / (time * 4));
                func_003FF240(list[i], step, value);
            }
            break;
        case 1:
            for (i = func_003FDEC8(list, player->bank, low, high) - 1; i >= 0; i--) {
                delta = value - func_003FF340(list[i]);
                step = delta * tick * (1.0f / (time * 4));
                func_003FF170(list[i], step, value);
            }
            break;
        case 2:
            for (i = func_003FDEC8(list, player->bank, low, high) - 1; i >= 0; i--) {
                target = (s8)value;
                target *= 1.2f;
                step = target / (time * 4);
                func_003FF1D8(list[i], step, target);
            }
            break;
        }
        break;
    }
    case 0x7F: {
        s32 mode = D_0072C618[3];
        s32 value = D_0072C618[4];
        s32 low = D_0072C618[5];
        s32 high = D_0072C618[6];
        switch (mode) {
        case 1:
            for (i = func_003FE1B8(list, player->owner, low, high) - 1; i >= 0; i--)
                func_003FEEA8(list[i], value);
            break;
        case 2:
            for (i = func_003FE1B8(list, player->owner, low, high) - 1; i >= 0; i--)
                func_003FEDF8(list[i], value);
            break;
        }
        break;
    }
    }
}

void func_003FBC70(void)
{
    if (D_0072C618[2] == 0x7D && D_0072C618[3] == 4) {
        switch (D_0072C618[4]) {
        case 1:
            func_003F9158(D_0072C614, 1, D_0072C618[6], 0);
            break;
        case 2:
            func_003F9158(D_0072C614, 4, D_0072C618[6], 0);
            break;
        }
    }
}
