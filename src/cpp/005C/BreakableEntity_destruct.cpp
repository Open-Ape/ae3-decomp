// BreakableEntity_destruct (D2/D1), BreakableEntity_delete (D0).
#include "common.h"

struct Name { s128 a, b; };
struct Iterator { int *cur, *first, *last, **node; };
struct Deque {
    int **map;
    unsigned int capacity;
    Iterator begin, end;
};
struct Object {
    virtual ~Object() throw();
};
struct BreakableEntity {
    virtual void key();
    virtual ~BreakableEntity() throw();
    char pad4[0x4BC];
    void *p4C0;
    char pad4C4[0x7C];
    s32 id;
    char pad544[0x7C];
    void *p5C0;
    char pad5C4[0xD8];
    char *begin, *finish, *end;
    char pad6A8[8];
    void *p6B0;
    char pad6B4[0x50];
    Object *p704;
    Deque items;
    char pad730[0x2B0];
    void *p9E0;
    void *p9E4;
    char pad9E8[0x48];
    void *member;
};
extern "C" {
extern Name D_00716350;
extern char boss_ColorFlashBase_vtable[], Entity_vtable[];
void TrapBlut_destruct(void *) throw();
void EntityStateMachineHandle_destruct(void *) throw();
void EntitySwitches_destruct(void *) throw();
void ***getSceneManager() throw();
s32 SceneManager_find(void ***, const Name &) throw();
void Scene_deleteModel(s32, s32) throw();
void deque_copyIterator_DamageRecord(Iterator *, const Iterator *) throw();
s32 deque_deleteEach_DamageRecord(Iterator *, Iterator *, int) throw();
void deque_destruct_base_DamageRecord(Deque *) throw();
void std_destroyPointers_Octaword(void *, void *, int) throw();
void std_deallocate_Octaword(void *, int) throw();
void MessagePipe_destruct(void *) throw();
void BreakableTrigger_destruct(void *) throw();
}

BreakableEntity::~BreakableEntity() throw()
{
    if (p9E4)
        ::operator delete(p9E4);
    if (p9E0) {
        void *p = p9E0;
        TrapBlut_destruct(p);
        ::operator delete(p);
    }
    Iterator a = items.begin, b = items.end;
    deque_deleteEach_DamageRecord(&a, &b, 0);
    delete p704;
    if (p6B0)
        ::operator delete(p6B0);
    if (p5C0) {
        void *p = p5C0;
        EntityStateMachineHandle_destruct(p);
        ::operator delete(p);
    }
    Scene_deleteModel(SceneManager_find(getSceneManager(), Name(D_00716350)), id);
    if (p4C0) {
        void *p = p4C0;
        EntityStateMachineHandle_destruct(p);
        ::operator delete(p);
    }
    member = boss_ColorFlashBase_vtable;
    EntitySwitches_destruct((char *)this + 0x9EC);
    Deque *q = &items;
    b = items.begin;
    deque_copyIterator_DamageRecord(&a, &items.end);
    Iterator c, d;
    deque_copyIterator_DamageRecord(&c, &b);
    deque_copyIterator_DamageRecord(&d, &a);
    deque_destruct_base_DamageRecord(q);
    std_destroyPointers_Octaword(begin, finish, 0);
    std_deallocate_Octaword(begin, (end - begin) >> 5);
    MessagePipe_destruct((char *)this + 0x684);
    BreakableTrigger_destruct((char *)this + 0x84);
    *(void **)this = Entity_vtable;
}
