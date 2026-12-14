/* matching device: -fno-optimize-sibling-calls; always_inline, register pins s0/s2 */
#include "common.h"

typedef struct { s128 data[2]; } Pair;
extern Pair D_00701FF0, D_00702010;
extern void *D_006B09A0;
extern void func_0025D738(void *, void *);
extern int func_0037052C(void *);
extern void *func_003704E8(void *);
extern void func_001F0268(void *);
extern void func_0028EA44(void *);
extern void func_00288530(int);
extern void func_002578F0(void *);
extern void func_00267658(void);
extern void func_00254FF0(void *);
extern void _ZdlPv(void *);
extern void *func_00281870(void);
extern void func_002819B0(void *, Pair *);
extern void func_002818B8(void *, Pair *);
extern void func_0025744C(void *);
extern void func_0028E700(void *);
extern void func_0025B5F0(void *);

#define PTR(base, offset) (*(void **)((base)+(offset)))

static __inline__ __attribute__((always_inline)) void destroy(u8 *obj) {
    Pair copy;
    register u8 *cursor asm("s0");
    register int i asm("s2");
    register int remaining asm("s0");
    u8 *p;
    void *left, *right, *extra;
    PTR(obj,0) = &D_006B09A0;
    for (remaining=1, p=obj; remaining>=0; --remaining, p+=4) {
        void ***item;
        if (PTR(p,0xCA8))
            func_0025D738(PTR(obj,0xCC0), PTR(p,0xCA0));
        item = PTR(p,0xCB0);
        if (item) ((void (*)())(*item)[1])(item);
    }
    for (cursor=obj, i=1; i>=0; --i, cursor+=4) {
        if ((u8)func_0037052C(PTR(cursor,0xCB8)))
            func_001F0268(func_003704E8(PTR(cursor,0xCB8)));
    }
    if ((u8)func_0037052C(PTR(obj,0xE34)))
        func_001F0268(func_003704E8(PTR(obj,0xE34)));
    left = obj+0x23C;
    right = obj+0x744;
    extra = obj+0xD70;
    func_0028EA44(left);
    func_0028EA44(right);
    func_00288530(2);
    func_00288530(3);
    func_00288530(4);
    func_002578F0(extra);
    func_00288530(1);
    if (PTR(obj,0xD44)) {
        void *child;
        func_00267658();
        child = PTR(obj,0xD44);
        if (child) {
            func_00254FF0(child);
            _ZdlPv(child);
        }
        PTR(obj,0xD44) = NULL;
        *(int *)(obj+0xD40) = -1;
        child = func_00281870();
        copy = D_00701FF0;
        func_002819B0(child,&copy);
        child = func_00281870();
        copy = D_00702010;
        func_002818B8(child,&copy);
    }
    func_0025744C(extra);
    func_0028E700(right);
    func_0028E700(left);
    func_0025B5F0(obj);
}

void func_002F2AF8(u8 *obj) {
    destroy(obj);
    _ZdlPv(obj);
}
