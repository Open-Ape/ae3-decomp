#include "common.h"

typedef struct EhContext {
    void *handler_chain;
    void *info;
} EhContext;

extern s32 D_0069E688;
extern EhContext D_007696B8;
extern s32 D_007696C0;

void func_0041A868(void);
void **func_004244F0(void);
s32 *func_00424500(void);
s32 QueryIntrContext(void);
s32 GetThreadId(void);
void *malloc(u32);
void func_0041B5E8(void) __attribute__((noreturn));

static inline void *gthread_getspecific(s32 key) {
    void **values = func_004244F0();
    s32 *used = func_00424500();
    s32 tid;

    if (key >= 9 || used[key] == 0) {
        return 0;
    }
    tid = 0;
    if (QueryIntrContext() != 1) {
        tid = GetThreadId();
    }
    return values[tid * 8 + key];
}

static inline s32 gthread_setspecific(s32 key, void *value) {
    void **values = func_004244F0();
    s32 *used = func_00424500();
    s32 tid;

    if (key >= 9 || used[key] == 0) {
        return -1;
    }
    tid = 0;
    if (QueryIntrContext() != 1) {
        tid = GetThreadId();
    }
    values[tid * 8 + key] = value;
    return 0;
}

EhContext *__cxa_get_globals(void) {
    EhContext *eh;

    if (D_0069E688 == 0) {
        return &D_007696B8;
    }
    if (D_0069E688 < 0) {
        func_0041A868();
        if (D_0069E688 == 0) {
            return &D_007696B8;
        }
    }
    eh = gthread_getspecific(D_007696C0);
    if (eh == 0) {
        eh = malloc(sizeof(EhContext));
        if (eh == 0 || gthread_setspecific(D_007696C0, eh) != 0) {
            func_0041B5E8();
        }
        eh->handler_chain = 0;
        eh->info = 0;
    }
    return eh;
}
