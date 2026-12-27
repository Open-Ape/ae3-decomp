#ifndef AE3_SCENE_CLEANUP_H
#define AE3_SCENE_CLEANUP_H

/* Both destructor entry points and the deleting entry share this code.
 * Only the deleting entry tail-calls operator delete. */
#include "common.h"

extern void *ApeThrowGame_vtable;
extern void MonkeyPacks_release(void *, void *);
extern int SHandle_isAlive(void *);
extern void *SHandle_h2p(void *);
extern void CTask_kill(void *);
extern void GameLayoutSet_clear(void *);
extern void spriteLayers_delete(int);
extern void TextMenu_clear(void *);
extern void _ZdlPv(void *);
extern void TextMenu_destruct(void *);
extern void GameLayoutSet_destruct(void *);
extern void TaskList_destruct_base(void *);

#define PTR(base, offset) (*(void **)((base)+(offset)))

extern void Puppet_destruct(void *);
extern void sound_stopAll(void);
extern void screen_setClearColor(int,int,int,int);
extern void MonkeyPacks_close(void *);

extern void *ApeThrowRecord_vtable, *ApeThrowWinner_vtable, *ApeThrowVs_vtable;

#define INLINE static __inline__ __attribute__((always_inline))
INLINE void releaseHandle(void **slot) {
    if ((u8)SHandle_isAlive(*slot))
        CTask_kill(SHandle_h2p(*slot));
}

INLINE void detachGrid(u8 *obj, int grid, int handles, int owner) {
    int row, column;
    for (row=0; row<2; ++row) {
        for (column=0; column<2; ++column) {
            u8 *p = (u8 *)(4*(row*2+column)+(u32)obj);
            if (PTR(p,grid))
                MonkeyPacks_release(PTR(obj,owner),PTR(p,handles));
        }
    }
}

INLINE void finish(u8 *obj) {
    GameLayoutSet_clear(obj+0x238);
    spriteLayers_delete(3);
    GameLayoutSet_destruct(obj+0x238);
    TaskList_destruct_base(obj);
}

INLINE void destroy_3057F4(u8 *obj) {
    register int i asm("s0");
    register u8 *p asm("s2");
    PTR(obj,0) = &ApeThrowRecord_vtable;
    for (i=4,p=obj; i>=0; --i,p+=8) {
        releaseHandle(&PTR(p,0x760));
        releaseHandle(&PTR(p,0x764));
    }
    finish(obj);
}

INLINE void destroy_30A820(u8 *obj) {
    int i;
    u8 *p;
    PTR(obj,0) = &ApeThrowWinner_vtable;
    detachGrid(obj,0x740,0x750,0x79C);
    for (p=obj,i=1; i>=0; --i,p+=4)
        releaseHandle(&PTR(p,0x794));
    MonkeyPacks_close(PTR(obj,0x79C));
    finish(obj);
}

INLINE void destroy_309964(u8 *obj) {
    int row;
    register int column asm("s3");
    u8 *p, *q;
    PTR(obj,0) = &ApeThrowVs_vtable;
    detachGrid(obj,0x740,0x750,0x7B4);
    for (row=0,p=obj; row<2; ++row,p+=8)
        for (column=0,q=p; column<2; ++column,q+=4)
            releaseHandle(&PTR(q,0x7A4));
    MonkeyPacks_close(PTR(obj,0x7B4));
    finish(obj);
}

INLINE void destroy_2FBE74(u8 *obj) {
    register int i asm("s3");
    register void **items asm("s2");
    void *item;
    u8 *extra, *left, *right, *array;
    register u8 *end asm("s0");
    PTR(obj,0) = &ApeThrowGame_vtable;
    detachGrid(obj,0x16B0,0x16C0,0x1664);
    items = (void **)(obj+0x16E0);
    for (i=1; i>=0; --i) {
        item = *items++;
        if (item) {
            Puppet_destruct(item);
            _ZdlPv(item);
        }
    }
    item = PTR(obj,0x16F0);
    if (item) {
        Puppet_destruct(item);
        _ZdlPv(item);
    }
    releaseHandle(&PTR(obj,0x18C4));
    extra = obj+0x1800;
    left = obj+0x23C;
    right = obj+0x744;
    array = obj+0xC4C;
    TextMenu_clear(extra);
    GameLayoutSet_clear(left);
    GameLayoutSet_clear(right);
    GameLayoutSet_clear(array);
    GameLayoutSet_clear(obj+0x1154);
    spriteLayers_delete(2);
    spriteLayers_delete(3);
    spriteLayers_delete(4);
    spriteLayers_delete(1);
    sound_stopAll();
    screen_setClearColor(0,0,0,128);
    MonkeyPacks_close(PTR(obj,0x1664));
    TextMenu_destruct(extra);
    /* Preserve the EE array destructor's null check before walking backwards. */
    if ((u32)obj + 0xC4C != 0) {
        end = obj+0x165C;
        while (array != end) {
            end -= 0x508;
            (**(void (***)(void *))end)(end);
        }
    }
    GameLayoutSet_destruct(right);
    GameLayoutSet_destruct(left);
    TaskList_destruct_base(obj);
}

extern void *ApeThrowSelect_vtable;

INLINE void destroyArray(u8 *obj, int start, int limit, int stride) {
    register u8 *end asm("s0");
    if ((u32)obj != (u32)-start) {
        end = obj+limit;
        for (;;) {
            register u8 *first asm("t7") = obj+start;
            if (first == end) break;
            end -= stride;
            (**(void (***)(void *))end)(end);
        }
    }
}

INLINE void destroy_3065CC(u8 *obj) {
    int row, column;
    register int i asm("s2");
    u8 *p;
    PTR(obj,0) = &ApeThrowSelect_vtable;
    for (row=0; row<2; ++row) {
        for (p=obj,column=1; column>=0; --column,p+=8) {
            u8 *slot = p+row*4;
            releaseHandle(&PTR(slot,0x1C08));
        }
    }
    GameLayoutSet_clear(obj+0x23C);
    for (i=0; i<2; ++i) {
        register int stride asm("s0") = 0x508;
        u8 *entry = obj + i*stride;
        GameLayoutSet_clear(entry+0x744);
        GameLayoutSet_clear(entry+0x1154);
    }
    spriteLayers_delete(3);
    spriteLayers_delete(5);
    spriteLayers_delete(4);
    destroyArray(obj,0x1B90,0x1BC8,0x1C);
    destroyArray(obj,0x1154,0x1B64,0x508);
    destroyArray(obj,0x744,0x1154,0x508);
    GameLayoutSet_destruct(obj+0x23C);
    TaskList_destruct_base(obj);
}

extern void *FortuneSynastry_vtable, *ApeFistOption_vtable;
extern void bgm_stop(void *, int);
extern void bgm_unload(void *);
extern void YesNoMenu_close(void *);
extern void YesNoMenu_destruct(void *);
extern void FortuneDate_destruct(void *);

INLINE void resetSceneHandle(u8 *obj) {
    if ((u8)SHandle_isAlive(PTR(obj,0x238)))
        bgm_stop(PTR(obj,0x238),0);
    if ((u8)SHandle_isAlive(PTR(obj,0x238)))
        bgm_unload(PTR(obj,0x238));
}

INLINE void destroy_1F7F4C(u8 *obj) {
    *(u32 *)obj = (u32)&FortuneSynastry_vtable;
    resetSceneHandle(obj);
    releaseHandle(&PTR(obj,0x750));
    GameLayoutSet_clear(obj+0x23C);
    YesNoMenu_close(obj+0x990);
    spriteLayers_delete(3);
    spriteLayers_delete(4);
    spriteLayers_delete(0x21);
    YesNoMenu_destruct(obj+0x990);
    destroyArray(obj,0x7B4,0x8CC,0x1C);
    destroyArray(obj,0x77C,0x7B4,0x1C);
    FortuneDate_destruct(obj+0x75C);
    GameLayoutSet_destruct(obj+0x23C);
    TaskList_destruct_base(obj);
}

extern void *FortuneToday_vtable;
extern void CursorGrid_destruct(void *);
INLINE void destroy_1FE63C(u8 *obj) {
    int i;
    u8 *p;
    *(u32 *)obj = (u32)&FortuneToday_vtable;
    releaseHandle(&PTR(obj,0x12DC));
    for (p=obj,i=30; i>=0; --i,p+=4) {
        releaseHandle(&PTR(p,0x131C));
        releaseHandle(&PTR(p,0x1398));
    }
    GameLayoutSet_clear(obj+0xDA8);
    spriteLayers_delete(3);
    spriteLayers_delete(4);
    spriteLayers_delete(0x21);
    FortuneDate_destruct(obj+0x1530);
    CursorGrid_destruct(obj+0x1300);
    CursorGrid_destruct(obj+0x12E4);
    FortuneDate_destruct(obj+0x12C0);
    GameLayoutSet_destruct(obj+0xDA8);
    TaskList_destruct_base(obj);
}

extern void sound_stop(void *, int);

INLINE void destroy_2FA21C(u8 *obj) {
    int row;
    register int col asm("s1");
    *(u32 *)obj = (u32)&ApeFistOption_vtable;
    releaseHandle(&PTR(obj,0x760));
    for (row=0; row<3; ++row)
        for (col=0; col<3; ++col) {
            register int stride asm("t7") = 12;
            register u8 *base asm("t7") = obj+row*stride;
            u8 *slot = base+col*4;
            releaseHandle(&PTR(slot,0x884));
        }
    TextMenu_clear(obj+0x770);
    GameLayoutSet_clear(obj+0x238);
    spriteLayers_delete(3);
    spriteLayers_delete(4);
    destroyArray(obj,0x830,0x884,0x1C);
    TextMenu_destruct(obj+0x770);
    GameLayoutSet_destruct(obj+0x238);
    TaskList_destruct_base(obj);
}

extern void *Fortune12Signs_vtable;

INLINE void destroy_1F32D0(u8 *obj) {
    *(u32 *)obj = (u32)&Fortune12Signs_vtable;
    resetSceneHandle(obj);
    releaseHandle(&PTR(obj,0x8A0));
    releaseHandle(&PTR(obj,0x8A4));
    releaseHandle(&PTR(obj,0x8A8));
    GameLayoutSet_clear(obj+0x23C);
    spriteLayers_delete(3);
    spriteLayers_delete(4);
    spriteLayers_delete(0x21);
    destroyArray(obj,0x810,0x848,0x1C);
    CursorGrid_destruct(obj+0x7F4);
    FortuneDate_destruct(obj+0x7D8);
    CursorGrid_destruct(obj+0x758);
    GameLayoutSet_destruct(obj+0x23C);
    TaskList_destruct_base(obj);
}

#undef INLINE
#undef PTR
#endif
