#include "common.h"

struct Name {
    s128 q[2];
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};
struct Backup { s32 fields[2]; };
struct Scene {
    s32 fields[2];
    s32 flags;
    void *object;
};

extern "C" {
extern const Name D_00701330, D_00701350, D_00701370, D_00701390;
extern s8 D_0072D4D8;
extern Backup *D_0072D4D0;
s32 func_002707C8();
s32 func_002C3F18();
s32 func_002BD9EC();
void *func_002716BC();
Name func_003714A0(void *, const Name &);
s32 func_0020C378(Name, Name);
void func_00203660();
void _ZN16PlayStatusBackup8_restoreEb(Backup *, bool);
void func_00271964(Backup *);
void _ZdlPv(void *);
#ifdef VERSION_SCPS_15096
void func_003658C8();
#else
void func_0036352C();
#endif
void func_001EAB00(s32);
void func_0026F184();
void func_002C5D6C(void *);
void *func_00281870();
void func_002819FC(void *);
void func_00288798();
}

struct BackupPtr {
    Backup *p;
    void reset()
    {
        Backup *old = p;
        if (old) {
            func_00271964(old);
            _ZdlPv(old);
        }
        p = 0;
    }
};

static inline BackupPtr &backup()
{
    if (!D_0072D4D8) {
        D_0072D4D8 = 1;
        D_0072D4D0 = 0;
    }
    return *(BackupPtr *)&D_0072D4D0;
}

static inline Name lookup(void *table, const Name &text)
{
    Name key(text);
    return func_003714A0(table, key);
}

extern "C" s32 func_00553A3C(Scene *self)
{
    if ((bool)(self->flags & 1)) {
        self->flags &= ~1;
        func_002707C8();
        func_002C3F18();
        return func_002BD9EC();
    }
    if (self->flags & 2) {
        self->flags &= ~2;
        void *table = func_002716BC();
        return func_0020C378(lookup(table, D_00701350), lookup(table, D_00701330));
    }
    if (self->flags & 4) {
        self->flags &= ~4;
        func_00203660();
        BackupPtr &b = backup();
        if (b.p) {
            _ZN16PlayStatusBackup8_restoreEb(b.p, false);
            b.reset();
        }
#ifdef VERSION_SCPS_15096
        func_003658C8();
#else
        func_0036352C();
#endif
        func_001EAB00(3);
        return func_0020C378(D_00701390, D_00701370);
    }
    func_0026F184();
    func_002C5D6C(self->object);
    func_002819FC(func_00281870());
    func_00288798();
    return 0;
}
