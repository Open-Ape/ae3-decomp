#ifndef GAME_GAME_DAMAGE_CONFIG_H
#define GAME_GAME_DAMAGE_CONFIG_H

/*
 * What happens when somebody is hit: the file "damageconfig" (folder "/startup", XML), read once at the start of the program.
 *
 *     <attr_list> <attr name="..." guard="" drop="..." down="..."/> ... </attr_list>       the kinds of hits
 *     <recv_list num="...">
 *         <recv name="..."> <res attr="..." react="..."/> ... </recv> ...                  who can be hit, and how he reacts
 *     </recv_list>
 *
 * Every hit carries the name of its kind. An object that can be hit looks up its receiver when it is made and asks it with each
 * hit for the name of the reaction. An empty name: nothing was written for this pair.
 */

#include "game/types.h"

#ifdef __cplusplus
#include "game/xml_reader.h"

struct HitKind {
    s128 name;
    s8 guard;                       /* 0x10: 1 if the attribute is there: the hit can be parried */
    f32 drop;                       /* 0x14: chance in percent that the player loses the gadget in his hand */
    f32 down;                       /* 0x18: seconds that a monkey lies on the ground for a power of 10 (monkey_StunProcess_update) */

    HitKind() : name(0), guard(0), drop(0), down(0) {}
};                                  /* 0x20 */

struct Reaction {
    s128 name;

    Reaction() : name(0) {}
};

struct DamageReceiver {
    s128 name;
    Reaction *reactions;            /* 0x10: one for each HitKind, in the same order */

    DamageReceiver() : reactions(0) {}
    ~DamageReceiver();
};                                  /* 0x20 */

struct DamageConfig {
    HitKind *hitKinds;
    s32 hitKindCount;
    DamageReceiver *receivers;
    s32 receiverCount;

    DamageConfig() : hitKinds(0), receivers(0) {}
    static DamageConfig &instance() { static DamageConfig config; return config; } /* the only one, at 0x00772110 */
};

struct DamageConfigReader : XmlReader {
    HitKind hitKinds[32];           /* 0x010: those of the file, until all are read */
    s32 hitKindCount;               /* 0x410 */
    s32 receiver;                   /* 0x414: number of the receiver that is read */

    DamageConfigReader();
    virtual ~DamageConfigReader() {}
    virtual void startElement(const char *element, const char **attributes);
    virtual void endElement(const char *element);
};                                  /* 0x420 */

/* The part of a hit that this file needs; the whole class is Hit in game/entity.h. */
struct HitWithKind {
    u8 unknown_00[0x30];
    s128 kind;                      /* 0x30 */
};

extern "C" {
void damageConfig_load();
void damageConfig_unload();

/* Both give the first entry if there is none with this name. */
HitKind *findHitKind(s128 name);
DamageReceiver *findDamageReceiver(const s128 *name);

const Reaction *DamageReceiver_getReaction(const DamageReceiver *self, const HitWithKind *hit);
}

#endif

#endif
