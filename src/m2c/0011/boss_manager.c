#include "common.h"
#include "quadword_pair.h"

/* Shared field layout. Volatile preserves the vtable store before the pair loads. */
typedef struct {
    void *volatile vtable;
    u8 pad[0x54];
    void *state, *asset, *instance;
} boss_Manager;

extern char D_006BCBC0[], boss_Manager_vtable[];
extern void Entity_construct_base(void *, char *, int, void *, int);
extern void func_0010565C(void);
extern void func_0010B1F0(int);
extern void func_0010D9E8(void);
extern void *func_0041B800(int);
extern void func_0010C538(void *);

static inline void init_manager(boss_Manager *self, void *parent) {
    void *state;
    Entity_construct_base(self, D_006BCBC0, 96, parent, 1);
    self->vtable = boss_Manager_vtable;
    func_0010565C();
    func_0010B1F0(1);
    func_0010D9E8();
    state = func_0041B800(1);
    func_0010C538(state);
    self->state = state;
}

void boss_Manager_construct_base(boss_Manager *self, void *parent) {
    init_manager(self, parent);
}

void boss_Manager_construct(boss_Manager *self, void *parent) {
    init_manager(self, parent);
}

extern char boss_Manager_006A56A8_vtable[], D_006C2F50[], D_00631868[], D_006C2F60[];
extern char boss_Manager_006A5378_vtable[], D_006C1CC0[], D_006C1CD0[], D_00631640[];
extern volatile QuadwordPair D_006C2F30, D_006C1C80;
extern QuadwordPair D_006C1CA0;
extern void *D_00631638;
extern void func_00364890(QuadwordPair);
extern void func_0010DB50(char *);
extern void boss_Yellow_construct(void *);
extern void boss_Gimmic_construct(void *, void *);
extern void func_0010DB3C(char *, int);
extern void func_00110018(void);
extern void func_00108990(char *, float);
extern void *func_001C44C0(void);
extern void *func_00246F88(char *, void *);
extern void *func_0010B1AC(void);
extern void *func_001C4458(void *, void *);
extern void boss_Dragon_construct(void *, QuadwordPair);
extern void func_0010FE9C(void);
extern void func_004879D8(void *);

boss_Manager *boss_Manager_006A56A8_create(void *parent) {
    boss_Manager *self = func_0041B800(112);
    void *obj;
    boss_Manager_construct_base(self, parent);
    self->vtable = boss_Manager_006A56A8_vtable;
    func_00364890(COPY_QUADWORD_PAIR(D_006C2F30));
    func_0010DB50(D_006C2F50);
    obj = func_0041B800(0x33A0);
    boss_Yellow_construct(obj);
    self->instance = obj;
#ifdef VERSION_SCPS_15096
    obj = func_0041B800(0x140);
#else
    obj = func_0041B800(0x150);
#endif
    boss_Gimmic_construct(obj, self->instance);
    func_0010DB3C(D_00631868, 13);
    func_00110018();
    func_00108990(D_006C2F60, 0.0f);
    return self;
}

boss_Manager *boss_Manager_006A5378_create(void *parent) {
    boss_Manager *self = func_0041B800(112);
    void *obj, *context;
    boss_Manager_construct_base(self, parent);
    self->vtable = boss_Manager_006A5378_vtable;
    func_00364890(COPY_QUADWORD_PAIR(D_006C1C80));
    func_0010DB50(D_006C1CC0);
    self->asset = func_00246F88(D_006C1CD0, func_001C44C0());
    context = func_0010B1AC();
    D_00631638 = func_001C4458(self->asset, context);
    obj = func_0041B800(0x26D0);
    boss_Dragon_construct(obj, COPY_QUADWORD_PAIR(D_006C1CA0));
    self->instance = obj;
    func_0010FE9C();
    func_0010DB3C(D_00631640, 20);
    func_004879D8(self->instance);
    return self;
}
