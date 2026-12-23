#include "common.h"

typedef struct {
    s32 unk0;
    u8 init;
} S_002B88DC;

extern S_002B88DC D_006926F0;

void func_002B83B0(void);
void func_0038BE60(S_002B88DC *, void (*)(void));

typedef struct { s128 a, b; } Name;
typedef struct { s32 mode, id; Name key; } Request;
typedef struct Object Object;
typedef struct {
    int (*ready)(Object *);
    int (*check)(Object *);
    Object *(*get)(Object *, s128);
    void (*start)(Object *);
} Methods;
struct Object { Methods *vt; };

extern s128 D_006F78D0;
extern char D_006F78E0[];
extern s32 D_0073FF34;
extern Name D_00740650;
Object *entities_find_0020B130(const Name *);
Object *TravelDemoManagerEntity_006B7120_create(Name *, Request *);
void Octaword_fromText(Name *, const char *);

void func_002B8778(void)
{
    Name name;
    Request request;
    S_002B88DC *s = &D_006926F0;
    Object *obj, *child;

    if (!s->init)
        s->init = 1;
    Octaword_fromText(&name, D_006F78E0);
    obj = entities_find_0020B130(&name);
    if (obj) {
        child = obj->vt->get(obj, D_006F78D0);
        if (child->vt->ready(child)) {
            if (child->vt->check(child)) {
                func_0038BE60(s, func_002B83B0);
                name.a = 0;
                name.b = 0;
                /* matching device: clear the local name before the shared copy. */
                *(volatile s128 *)&D_00740650.a = 0;
                D_00740650.b = 0;
            } else {
                func_0038BE60(s, func_002B83B0);
            }
        }
    } else {
        request.mode = 1;
        /* matching device: keep the request ID in t6 while setting the mode. */
        register s32 id asm("t6") = D_0073FF34;
        asm("" : "+r"(id));
        request.id = id;
        request.key.a = 0;
        request.key.b = 0;
        Octaword_fromText(&name, D_006F78E0);
        obj = TravelDemoManagerEntity_006B7120_create(&name, &request);
        child = obj->vt->get(obj, D_006F78D0);
        if (child)
            child->vt->start(child);
    }
}
