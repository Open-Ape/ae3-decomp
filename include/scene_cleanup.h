#ifndef AE3_SCENE_CLEANUP_H
#define AE3_SCENE_CLEANUP_H

/* Both destructor entry points and the deleting entry share this code.
 * Only the deleting entry tail-calls operator delete. */
#include "common.h"

extern void *D_006B0AA0;
extern void func_0025D738(void *, void *);
extern int func_0037052C(void *);
extern void *func_003704E8(void *);
extern void func_001F0268(void *);
extern void func_0028EA44(void *);
extern void func_00288530(int);
extern void func_002578F0(void *);
extern void _ZdlPv(void *);
extern void func_0025744C(void *);
extern void func_0028E700(void *);
extern void func_0025B5F0(void *);

#define PTR(base, offset) (*(void **)((base)+(offset)))

extern void func_00275C90(void *);
extern void func_003647B8(void);
extern void func_00283D30(int,int,int,int);
extern void func_0025D618(void *);

extern void *D_006B0AB0, *D_006B0AF0, *D_006B0B00;

#define INLINE static __inline__ __attribute__((always_inline))
INLINE void releaseHandle(void **slot) {
    if ((u8)func_0037052C(*slot))
        func_001F0268(func_003704E8(*slot));
}

INLINE void detachGrid(u8 *obj, int grid, int handles, int owner) {
    int row, column;
    for (row=0; row<2; ++row) {
        for (column=0; column<2; ++column) {
            u8 *p = (u8 *)(4*(row*2+column)+(u32)obj);
            if (PTR(p,grid))
                func_0025D738(PTR(obj,owner),PTR(p,handles));
        }
    }
}

INLINE void finish(u8 *obj) {
    func_0028EA44(obj+0x238);
    func_00288530(3);
    func_0028E700(obj+0x238);
    func_0025B5F0(obj);
}

INLINE void destroy_3057F4(u8 *obj) {
    register int i asm("s0");
    register u8 *p asm("s2");
    PTR(obj,0) = &D_006B0AB0;
    for (i=4,p=obj; i>=0; --i,p+=8) {
        releaseHandle(&PTR(p,0x760));
        releaseHandle(&PTR(p,0x764));
    }
    finish(obj);
}

INLINE void destroy_30A820(u8 *obj) {
    int i;
    u8 *p;
    PTR(obj,0) = &D_006B0AF0;
    detachGrid(obj,0x740,0x750,0x79C);
    for (p=obj,i=1; i>=0; --i,p+=4)
        releaseHandle(&PTR(p,0x794));
    func_0025D618(PTR(obj,0x79C));
    finish(obj);
}

INLINE void destroy_309964(u8 *obj) {
    int row;
    register int column asm("s3");
    u8 *p, *q;
    PTR(obj,0) = &D_006B0B00;
    detachGrid(obj,0x740,0x750,0x7B4);
    for (row=0,p=obj; row<2; ++row,p+=8)
        for (column=0,q=p; column<2; ++column,q+=4)
            releaseHandle(&PTR(q,0x7A4));
    func_0025D618(PTR(obj,0x7B4));
    finish(obj);
}

INLINE void destroy_2FBE74(u8 *obj) {
    register int i asm("s3");
    register void **items asm("s2");
    void *item;
    u8 *extra, *left, *right, *array;
    register u8 *end asm("s0");
    PTR(obj,0) = &D_006B0AA0;
    detachGrid(obj,0x16B0,0x16C0,0x1664);
    items = (void **)(obj+0x16E0);
    for (i=1; i>=0; --i) {
        item = *items++;
        if (item) {
            func_00275C90(item);
            _ZdlPv(item);
        }
    }
    item = PTR(obj,0x16F0);
    if (item) {
        func_00275C90(item);
        _ZdlPv(item);
    }
    releaseHandle(&PTR(obj,0x18C4));
    extra = obj+0x1800;
    left = obj+0x23C;
    right = obj+0x744;
    array = obj+0xC4C;
    func_002578F0(extra);
    func_0028EA44(left);
    func_0028EA44(right);
    func_0028EA44(array);
    func_0028EA44(obj+0x1154);
    func_00288530(2);
    func_00288530(3);
    func_00288530(4);
    func_00288530(1);
    func_003647B8();
    func_00283D30(0,0,0,128);
    func_0025D618(PTR(obj,0x1664));
    func_0025744C(extra);
    /* Preserve the EE array destructor's null check before walking backwards. */
    if ((u32)obj + 0xC4C != 0) {
        end = obj+0x165C;
        while (array != end) {
            end -= 0x508;
            (**(void (***)(void *))end)(end);
        }
    }
    func_0028E700(right);
    func_0028E700(left);
    func_0025B5F0(obj);
}

extern void *D_006B0AD0;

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
    PTR(obj,0) = &D_006B0AD0;
    for (row=0; row<2; ++row) {
        for (p=obj,column=1; column>=0; --column,p+=8) {
            u8 *slot = p+row*4;
            releaseHandle(&PTR(slot,0x1C08));
        }
    }
    func_0028EA44(obj+0x23C);
    for (i=0; i<2; ++i) {
        register int stride asm("s0") = 0x508;
        u8 *entry = obj + i*stride;
        func_0028EA44(entry+0x744);
        func_0028EA44(entry+0x1154);
    }
    func_00288530(3);
    func_00288530(5);
    func_00288530(4);
    destroyArray(obj,0x1B90,0x1BC8,0x1C);
    destroyArray(obj,0x1154,0x1B64,0x508);
    destroyArray(obj,0x744,0x1154,0x508);
    func_0028E700(obj+0x23C);
    func_0025B5F0(obj);
}

extern void *D_006AD8B8, *D_006B09C8;
extern void func_00362D14(void *, int);
extern void func_00362C1C(void *);
extern void func_002580AC(void *);
extern void func_00257D1C(void *);
extern void func_001F7964(void *);

INLINE void resetSceneHandle(u8 *obj) {
    if ((u8)func_0037052C(PTR(obj,0x238)))
        func_00362D14(PTR(obj,0x238),0);
    if ((u8)func_0037052C(PTR(obj,0x238)))
        func_00362C1C(PTR(obj,0x238));
}

INLINE void destroy_1F7F4C(u8 *obj) {
    *(u32 *)obj = (u32)&D_006AD8B8;
    resetSceneHandle(obj);
    releaseHandle(&PTR(obj,0x750));
    func_0028EA44(obj+0x23C);
    func_002580AC(obj+0x990);
    func_00288530(3);
    func_00288530(4);
    func_00288530(0x21);
    func_00257D1C(obj+0x990);
    destroyArray(obj,0x7B4,0x8CC,0x1C);
    destroyArray(obj,0x77C,0x7B4,0x1C);
    func_001F7964(obj+0x75C);
    func_0028E700(obj+0x23C);
    func_0025B5F0(obj);
}

extern void *D_006AD8D8;
extern void func_00256D2C(void *);
INLINE void destroy_1FE63C(u8 *obj) {
    int i;
    u8 *p;
    *(u32 *)obj = (u32)&D_006AD8D8;
    releaseHandle(&PTR(obj,0x12DC));
    for (p=obj,i=30; i>=0; --i,p+=4) {
        releaseHandle(&PTR(p,0x131C));
        releaseHandle(&PTR(p,0x1398));
    }
    func_0028EA44(obj+0xDA8);
    func_00288530(3);
    func_00288530(4);
    func_00288530(0x21);
    func_001F7964(obj+0x1530);
    func_00256D2C(obj+0x1300);
    func_00256D2C(obj+0x12E4);
    func_001F7964(obj+0x12C0);
    func_0028E700(obj+0xDA8);
    func_0025B5F0(obj);
}

extern void *D_006ADEC8;
extern void func_003622A8(void *, int);

INLINE void destroy_4DFCA0(u8 *obj) {
    void ***child;
    register void **items asm("s1");
    register int i asm("s3");
    *(u32 *)obj = (u32)&D_006ADEC8;
    child = PTR(obj,0x830);
    if (child) ((void (*)())(*child)[1])(child);
    items = (void **)(obj+0x7B0);
    for (i=3; i>=0; --i) {
        void *item = *items++;
        if (item) {
            func_00275C90(item);
            _ZdlPv(item);
        }
    }
    if ((u8)func_0037052C(PTR(obj,0x84C)))
        func_003622A8(PTR(obj,0x84C),1);
    func_0028EA44(obj+0x238);
    func_00288530(0x20);
    func_00288530(3);
    func_0028E700(obj+0x238);
    func_0025B5F0(obj);
}

INLINE void destroy_2FA21C(u8 *obj) {
    int row;
    register int col asm("s1");
    *(u32 *)obj = (u32)&D_006B09C8;
    releaseHandle(&PTR(obj,0x760));
    for (row=0; row<3; ++row)
        for (col=0; col<3; ++col) {
            register int stride asm("t7") = 12;
            register u8 *base asm("t7") = obj+row*stride;
            u8 *slot = base+col*4;
            releaseHandle(&PTR(slot,0x884));
        }
    func_002578F0(obj+0x770);
    func_0028EA44(obj+0x238);
    func_00288530(3);
    func_00288530(4);
    destroyArray(obj,0x830,0x884,0x1C);
    func_0025744C(obj+0x770);
    func_0028E700(obj+0x238);
    func_0025B5F0(obj);
}

extern void *D_006AD8A8;

INLINE void destroy_1F32D0(u8 *obj) {
    *(u32 *)obj = (u32)&D_006AD8A8;
    resetSceneHandle(obj);
    releaseHandle(&PTR(obj,0x8A0));
    releaseHandle(&PTR(obj,0x8A4));
    releaseHandle(&PTR(obj,0x8A8));
    func_0028EA44(obj+0x23C);
    func_00288530(3);
    func_00288530(4);
    func_00288530(0x21);
    destroyArray(obj,0x810,0x848,0x1C);
    func_00256D2C(obj+0x7F4);
    func_001F7964(obj+0x7D8);
    func_00256D2C(obj+0x758);
    func_0028E700(obj+0x23C);
    func_0025B5F0(obj);
}

#undef INLINE
#undef PTR
#endif
