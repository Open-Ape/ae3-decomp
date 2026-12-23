// RopeEntity_destruct (D2/D1), RopeEntity_delete (D0).
/* matching device: -fno-exceptions keeps exception cleanup out of the virtual call paths. */
#include "game/entity/RopeEntity.h"

struct Iter { RopeEntitySegment **cur; };
struct DeleteObject {};
struct iterator { RopeEntityPoint **cur; };
struct Fn {};
struct KeyCopy { s128 a, b; };

extern "C" {
Entity *getPlayer() throw();
void func_002801EC(void *, s32) throw();
void ***func_00281870() throw();
s32 func_0028197C(void ***, const s128 *) throw();
void func_00378B3C(void *) throw();
void func_0037D6B8(void *) throw();
void func_003818F0(void *) throw();
void func_003819A4(void *, s32) throw();
void func_00603860(void *) throw();
void func_0060A184(void *) throw();
DeleteObject func_0060CF08(Iter, Iter, DeleteObject) throw();
Fn func_0060CF68(iterator, iterator, Fn) throw();
void func_0060CFBC(s32, s32) throw();
void func_0060CFDC(s32, s32) throw();
extern void *D_006999F0;
extern s128 D_0071C360;
extern const KeyCopy D_0071C420;
}

/* The part of the player that holds ropes ("iRope"), or 0. */
static inline void *playerRopes()
{
    Entity *player = getPlayer();
    void *part = 0;
    if (player)
        part = player->query(D_0071C360);
    return part;
}

RopeEntity::~RopeEntity() throw()
{
    KeyCopy key;

    if (playerRopes()) {
        func_003818F0(playerRopes());
        func_003819A4(playerRopes(), (s32)this);
    }
    if (model) {
        void ***manager = func_00281870();
        key = D_0071C420;
        func_002801EC((void *)func_0028197C(manager, &key.a), (s32)model);
    }
    s32 different = (s32)D_006999F0 ^ (s32)this;
    /* matching device: finish the pointer comparison before selecting the global value. */
    asm("" : "+r"(different));
    D_006999F0 = different ? D_006999F0 : 0;

    Iter firstSegment = { segments.begin };
    Iter lastSegment = { segments.end };
    func_0060CF08(firstSegment, lastSegment, DeleteObject());
    iterator firstPoint = { points.begin };
    iterator lastPoint = { points.end };
    func_0060CF68(firstPoint, lastPoint, Fn());
    if (states) {
        void *machine = states;
        func_00378B3C(machine);
        operator delete(machine);
    }
    func_0037D6B8(messages);
    func_00603860(&posture);
    func_0060A184(&trigger);
    s32 begin = (s32)points.begin;
    func_0060CFDC(begin, ((s32)points.limit - begin) >> 2);
    begin = (s32)segments.begin;
    func_0060CFBC(begin, ((s32)segments.limit - begin) >> 2);
}
