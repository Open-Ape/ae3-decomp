#include "common.h"
#include "quadword_pair.h"

/* Shared field layout. Volatile preserves the vtable store before the pair loads. */
typedef struct {
    void *volatile vtable;
    u8 pad[0x54];
    void *state, *asset, *instance;
} BossManager;

extern char D_006BCBC0[], D_006A43F0[];
extern void func_0020AE70(void *, char *, int, void *, int);
extern void func_0010565C(void);
extern void func_0010B1F0(int);
extern void func_0010D9E8(void);
extern void *func_0041B800(int);
extern void func_0010C538(void *);

static inline void init_manager(BossManager *self, void *parent) {
    void *state;
    func_0020AE70(self, D_006BCBC0, 96, parent, 1);
    self->vtable = D_006A43F0;
    func_0010565C();
    func_0010B1F0(1);
    func_0010D9E8();
    state = func_0041B800(1);
    func_0010C538(state);
    self->state = state;
}

void func_00111B14(BossManager *self, void *parent) {
    init_manager(self, parent);
}

void func_00111B8C(BossManager *self, void *parent) {
    init_manager(self, parent);
}

extern char D_006A56A8[], D_006C2F50[], D_00631868[], D_006C2F60[];
extern char D_006A5378[], D_006C1CC0[], D_006C1CD0[], D_00631640[];
extern volatile QuadwordPair D_006C2F30, D_006C1C80;
extern QuadwordPair D_006C1CA0;
extern void *D_00631638;
extern void func_00364890(QuadwordPair);
extern void func_0010DB50(char *);
extern void func_0048EBD0(void *);
extern void func_0048F4F8(void *, void *);
extern void func_0010DB3C(char *, int);
extern void func_00110018(void);
extern void func_00108990(char *, float);
extern void *func_001C44C0(void);
extern void *func_00246F88(char *, void *);
extern void *func_0010B1AC(void);
extern void *func_001C4458(void *, void *);
extern void func_00487384(void *, QuadwordPair);
extern void func_0010FE9C(void);
extern void func_004879D8(void *);

BossManager *func_00114994(void *parent) {
    BossManager *self = func_0041B800(112);
    void *obj;
    func_00111B14(self, parent);
    self->vtable = D_006A56A8;
    func_00364890(COPY_QUADWORD_PAIR(D_006C2F30));
    func_0010DB50(D_006C2F50);
    obj = func_0041B800(0x33A0);
    func_0048EBD0(obj);
    self->instance = obj;
#ifdef VERSION_SCPS_15096
    obj = func_0041B800(0x140);
#else
    obj = func_0041B800(0x150);
#endif
    func_0048F4F8(obj, self->instance);
    func_0010DB3C(D_00631868, 13);
    func_00110018();
    func_00108990(D_006C2F60, 0.0f);
    return self;
}

BossManager *func_00114000(void *parent) {
    BossManager *self = func_0041B800(112);
    void *obj, *context;
    func_00111B14(self, parent);
    self->vtable = D_006A5378;
    func_00364890(COPY_QUADWORD_PAIR(D_006C1C80));
    func_0010DB50(D_006C1CC0);
    self->asset = func_00246F88(D_006C1CD0, func_001C44C0());
    context = func_0010B1AC();
    D_00631638 = func_001C4458(self->asset, context);
    obj = func_0041B800(0x26D0);
    func_00487384(obj, COPY_QUADWORD_PAIR(D_006C1CA0));
    self->instance = obj;
    func_0010FE9C();
    func_0010DB3C(D_00631640, 20);
    func_004879D8(self->instance);
    return self;
}
