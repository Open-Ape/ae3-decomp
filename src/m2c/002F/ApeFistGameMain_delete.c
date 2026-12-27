/* matching device: always_inline, register pins s0/s2 */
#include "common.h"

typedef struct { s128 data[2]; } Pair;
extern Pair D_00701FF0, D_00702010;
extern void *ApeFistGameMain_vtable;
extern void MonkeyPacks_release(void *, void *);
extern int SHandle_isAlive(void *);
extern void *SHandle_h2p(void *);
extern void CTask_kill(void *);
extern void GameLayoutSet_clear(void *);
extern void spriteLayers_delete(int);
extern void TextMenu_clear(void *);
extern void sceneCollision_deleteAll(void);
extern void PackDirectory_destruct(void *);
extern void _ZdlPv(void *);
extern void *getSceneManager(void);
extern void SceneManager_remove(void *, Pair *);
extern void SceneManager_create(void *, Pair *);
extern void TextMenu_destruct(void *);
extern void GameLayoutSet_destruct(void *);
extern void TaskList_destruct_base(void *);

#define PTR(base, offset) (*(void **)((base)+(offset)))

static __inline__ __attribute__((always_inline)) void destroy(u8 *obj) {
    Pair copy;
    register u8 *cursor asm("s0");
    register int i asm("s2");
    register int remaining asm("s0");
    u8 *p;
    void *left, *right, *extra;
    PTR(obj,0) = &ApeFistGameMain_vtable;
    for (remaining=1, p=obj; remaining>=0; --remaining, p+=4) {
        void ***item;
        if (PTR(p,0xCA8))
            MonkeyPacks_release(PTR(obj,0xCC0), PTR(p,0xCA0));
        item = PTR(p,0xCB0);
        if (item) ((void (*)())(*item)[1])(item);
    }
    for (cursor=obj, i=1; i>=0; --i, cursor+=4) {
        if ((u8)SHandle_isAlive(PTR(cursor,0xCB8)))
            CTask_kill(SHandle_h2p(PTR(cursor,0xCB8)));
    }
    if ((u8)SHandle_isAlive(PTR(obj,0xE34)))
        CTask_kill(SHandle_h2p(PTR(obj,0xE34)));
    left = obj+0x23C;
    right = obj+0x744;
    extra = obj+0xD70;
    GameLayoutSet_clear(left);
    GameLayoutSet_clear(right);
    spriteLayers_delete(2);
    spriteLayers_delete(3);
    spriteLayers_delete(4);
    TextMenu_clear(extra);
    spriteLayers_delete(1);
    if (PTR(obj,0xD44)) {
        void *child;
        sceneCollision_deleteAll();
        child = PTR(obj,0xD44);
        if (child) {
            PackDirectory_destruct(child);
            _ZdlPv(child);
        }
        PTR(obj,0xD44) = NULL;
        *(int *)(obj+0xD40) = -1;
        child = getSceneManager();
        copy = D_00701FF0;
        SceneManager_remove(child,&copy);
        child = getSceneManager();
        copy = D_00702010;
        SceneManager_create(child,&copy);
    }
    TextMenu_destruct(extra);
    GameLayoutSet_destruct(right);
    GameLayoutSet_destruct(left);
    TaskList_destruct_base(obj);
}

/* Ends an Ape Fist match like the destructor and frees its memory. */
void ApeFistGameMain_delete(u8 *obj) {
    destroy(obj);
    _ZdlPv(obj);
}
