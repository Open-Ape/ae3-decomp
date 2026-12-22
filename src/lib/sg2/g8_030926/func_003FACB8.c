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
s32 func_00400B58(s32);
s32 func_00400890(s32);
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
void func_003FE748(s32, s32);
void func_003FE7A0(s32, s32);
void func_003FE480(s32, s32);
void func_003FEC18(s32, s32, s32);
s32 func_003F9BF0(Channel *);
extern Tone *D_00746FB0[48];
s32 D_0072C61C;

#define CORE(v) ((v) >= 24)
#define VOICE_BIT(v) ((v) < 24 ? 1 << (v) : 1 << ((v) - 24))

/* Keys on the current note of one channel on free voices. */
void func_003FACB8(s32 channel)
{
    Player *player = func_00403410(D_0072C61C);
    Channel *ch = &player->channels[channel];
    u8 *header;
    Tone *tone;
    s32 last, multi, transpose, note, start, i, voice, volume, a1, a2;

    if (player->paused)
        return;
    if (player->volume_left == 0 && player->volume_right == 0)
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
            s32 curve;
            s64 value;
            if (tone->priority == 0xFF)
                return;
            voice = func_00400B58(player->type);
            if (voice == -1)
                return;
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
            {
                s32 v = func_00400890(voice);
                if (ch->allocation == 0x7F)
                    func_003FFA78(CORE(v), VOICE_BIT(v));
                else if (tone->flags & 0x80)
                    func_003FFA78(CORE(v), VOICE_BIT(v));
                else
                    func_003FFAE8(CORE(v), VOICE_BIT(v));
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
            func_003FE748(voice, ch->factor14);
            func_003FE7A0(voice, ch->factor20);
            func_003FE480(voice, (tone->address << player->shift) + player->base);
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
            {
                s32 v = func_00400890(voice);
                func_003FF948(CORE(v), VOICE_BIT(v));
                D_00746FB0[v] = tone;
            }
            if (!multi)
                return;
        }
    }
}
