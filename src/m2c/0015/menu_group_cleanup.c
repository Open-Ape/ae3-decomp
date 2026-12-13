typedef struct { void *group; int pad[4]; int id; int gap[2]; } Entry;
typedef struct { Entry entries[10]; char pad[0x38]; void *extra; } Menu;
typedef struct Manager Manager;
extern Manager *D_006A5B08;
void *_Znwj(unsigned);
void _ZdlPv(void *);
void func_0038ADB4(Manager *);
void func_0038B048(Manager *, int);
void func_0038B104(Manager *);
void func_0038D4FC(void *);
void func_00288530(int);
/* These helpers use global tables. The US caller still passes the menu in a0. */
void func_00153918();
void func_001540D0();
void func_001552AC();
void func_00155B1C();
void func_001569E8();
void func_0015718C();
void func_00157A24();
void func_001581E4();
void func_00158978();
void func_001594AC();

static inline Manager *manager(void)
{
    if (!D_006A5B08) {
        Manager *m = _Znwj(0x1000);
        func_0038ADB4(m);
        D_006A5B08 = m;
    }
    return D_006A5B08;
}

/* The first cleanup can replace the group. Reload its pointer before deletion. */
static inline void release(void **slot)
{
    func_0038D4FC(*slot);
    void *group = *slot;
    if (group) {
        func_0038D4FC(group);
        _ZdlPv(group);
    }
}

/* The two retail cleanup callbacks have identical bodies. */
#define DEFINE_MENU_CLEANUP(name) \
void name(Menu *self) \
{ \
    Manager *m = manager(); \
    register int i asm("s1"); \
    for (i = 0; i < 10; ++i) { \
        int offset = i * sizeof(Entry); \
        Entry *entry = (Entry *)(offset + (unsigned)self); \
        release(&entry->group); \
        __asm__("" : "+r"(offset)); \
        func_0038B048(m, ((Entry *)((char *)self + offset))->id); \
    } \
    func_00153918(self); \
    func_001540D0(self); \
    func_001552AC(self); \
    func_00155B1C(self); \
    func_001569E8(self); \
    func_0015718C(self); \
    func_00157A24(self); \
    func_001581E4(self); \
    func_00158978(self); \
    func_001594AC(self); \
    release(&self->extra); \
    func_0038B104(manager()); \
    func_00288530(6); \
    func_00288530(31); \
}

DEFINE_MENU_CLEANUP(func_00151F70)
DEFINE_MENU_CLEANUP(func_001520E0)
