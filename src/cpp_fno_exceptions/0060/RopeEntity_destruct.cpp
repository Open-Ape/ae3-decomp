// RopeEntity_destruct (D2/D1), RopeEntity_delete (D0).
/* matching device: -fno-exceptions keeps exception cleanup out of the virtual call paths. */
#include "game/entity/RopeEntity.h"
#include "game/entity/parts.h"

struct Iter { RopeEntitySegment **cur; };
struct DeleteObject {};
struct iterator { RopeEntityPoint **cur; };
struct Fn {};
struct KeyCopy { s128 a, b; };

extern "C" {
Entity *getPlayer() throw();
void Scene_deleteModel(void *, s32) throw();
void ***getSceneManager() throw();
s32 SceneManager_find(void ***, const s128 *) throw();
void EntityStateMachineHandle_destruct_base(void *) throw();
void MessagePipe_destruct(void *) throw();
void PlayerGrip_requestRelease(void *) throw();
void PlayerGrip_removeTarget(void *, s32) throw();
void BufferedPosture_destruct(void *) throw();
void RopeTrigger_destruct(void *) throw();
DeleteObject vector_deleteEach_RopeEntitySegment(Iter, Iter, DeleteObject) throw();
Fn vector_deleteEach_RopeEntityPoint(iterator, iterator, Fn) throw();
void vector_free_RopeEntitySegment(s32, s32) throw();
void vector_free_RopeEntityPoint(s32, s32) throw();
extern void *D_006999F0;
extern s128 D_0071C360; /* "iRope" */
extern const KeyCopy D_0071C420;
}

/* The part of the player that holds ropes ("iRope"), or 0. */
static inline void *playerRopes()
{
    Entity *player = getPlayer();
    RopePart *part = 0;
    if (player)
        part = (RopePart *)player->query(D_0071C360);
    return part;
}

RopeEntity::~RopeEntity() throw()
{
    KeyCopy key;

    if (playerRopes()) {
        PlayerGrip_requestRelease(playerRopes());
        PlayerGrip_removeTarget(playerRopes(), (s32)this);
    }
    if (model) {
        void ***manager = getSceneManager();
        key = D_0071C420;
        Scene_deleteModel((void *)SceneManager_find(manager, &key.a), (s32)model);
    }
    s32 different = (s32)D_006999F0 ^ (s32)this;
    /* matching device: finish the pointer comparison before selecting the global value. */
    asm("" : "+r"(different));
    D_006999F0 = different ? D_006999F0 : 0;

    Iter firstSegment = { segments.begin };
    Iter lastSegment = { segments.end };
    vector_deleteEach_RopeEntitySegment(firstSegment, lastSegment, DeleteObject());
    iterator firstPoint = { points.begin };
    iterator lastPoint = { points.end };
    vector_deleteEach_RopeEntityPoint(firstPoint, lastPoint, Fn());
    if (states) {
        void *machine = states;
        EntityStateMachineHandle_destruct_base(machine);
        operator delete(machine);
    }
    MessagePipe_destruct(messages);
    BufferedPosture_destruct(&posture);
    RopeTrigger_destruct(&trigger);
    s32 begin = (s32)points.begin;
    vector_free_RopeEntityPoint(begin, ((s32)points.limit - begin) >> 2);
    begin = (s32)segments.begin;
    vector_free_RopeEntitySegment(begin, ((s32)segments.limit - begin) >> 2);
}
