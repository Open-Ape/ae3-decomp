#include "common.h"

typedef struct { void (*step)(void); u8 initialized; } Task;
extern Task D_006925C8;
extern s32 D_006925C0;
extern void *D_0069260C, *D_006A3318, *D_006A331C;

void func_002A36F0(void *);
void func_0028419C(void);
void func_002A5CD0(void *);
void func_002A73B4(void *);
s32 func_002A3AF4(void *);
void func_0038BE60(Task *, void (*)(void));
void func_002A0F80(void);
void func_002ABCA0(void *, f32, f32);
void func_002B8354(void *, f32, f32);
void ***func_00281870(void);
s32 func_00281994(void ****);
void func_0027F7FC(char *, int);

void func_0029E6D4(void)
{
    Task *task = &D_006925C8;
    if (!task->initialized) {
        func_002A36F0(D_0069260C);
        task->initialized = 1;
    }
    func_0028419C();
    func_002A5CD0(D_0069260C);
    func_002A73B4(D_0069260C);
    if (func_002A3AF4(D_0069260C)) {
        func_0038BE60(task, func_002A0F80);
        void *first = D_006A3318;

        D_006925C0 = 0;
        func_002ABCA0(first, 1.0f, 0.08f);
        func_002B8354(D_006A331C, 1.0f, 0.08f);
        func_0027F7FC((char *)func_00281994((void ****)func_00281870()), 0);
    }
}
