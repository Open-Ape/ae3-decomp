typedef struct MenuManager MenuManager;
typedef struct {
    char pad[0x40];
    void *object;
    int unknown[2];
    int handle;
    int tail;
} MenuEntry;

extern MenuManager *D_006A5B08;
extern void *_Znwj(unsigned int);
extern void _ZdlPv(void *);
extern void func_0038ADB4(MenuManager *);
extern void func_0038D4FC(void *);
extern void func_0038B048(MenuManager *, int);

static inline MenuManager *manager(void) {
    if (!D_006A5B08) {
        MenuManager *m = _Znwj(0x1000);
        func_0038ADB4(m);
        D_006A5B08 = m;
    }
    return D_006A5B08;
}

/* The first cleanup may change the stored pointer. Reload before deletion.
 * Keep direct table indexing so EE GCC reuses the table base. */
#define RELEASE_MENU_ENTRY(m, entry) do { \
    void *object; \
    func_0038D4FC((entry).object); \
    object = (entry).object; \
    if (object) { \
        func_0038D4FC(object); \
        _ZdlPv(object); \
    } \
    func_0038B048(m, (entry).handle); \
} while (0)

extern MenuEntry D_00633EE0[1];

void func_00153918(void) {
    MenuManager *m = manager();
    int i;
    for (i = 0; i < 1; i++)
        RELEASE_MENU_ENTRY(m, D_00633EE0[i]);
}

extern MenuEntry D_00633F38[2];

void func_001540D0(void) {
    MenuManager *m = manager();
    int i;
    for (i = 0; i < 2; i++)
        RELEASE_MENU_ENTRY(m, D_00633F38[i]);
}

extern MenuEntry D_00633FE0[4];
extern MenuEntry D_00634130[3];

void func_001552AC(void) {
    MenuManager *m = manager();
    int i;
    for (i = 0; i < 4; i++)
        RELEASE_MENU_ENTRY(m, D_00633FE0[i]);
    for (i = 0; i < 3; i++)
        func_0038B048(m, D_00634130[i].handle);
}

extern MenuEntry D_00634230[21];

void func_00155B1C(void) {
    MenuManager *m = manager();
    int i;
    for (i = 0; i < 21; i++)
        RELEASE_MENU_ENTRY(m, D_00634230[i]);
}

extern MenuEntry D_00634918[1];
extern int D_006349BC[1];

void func_001569E8(void) {
    MenuManager *m = manager();
    int i;
    for (i = 0; i < 1; i++)
        RELEASE_MENU_ENTRY(m, D_00634918[i]);
    for (i = 0; i < 1; i++)
        func_0038B048(m, D_006349BC[i]);
}

extern MenuEntry D_006349C8[1];

void func_0015718C(void) {
    MenuManager *m = manager();
    int i;
    for (i = 0; i < 1; i++)
        RELEASE_MENU_ENTRY(m, D_006349C8[i]);
}

extern MenuEntry D_00634A20[21];

void func_00157A24(void) {
    MenuManager *m = manager();
    int i;
    for (i = 0; i < 21; i++)
        RELEASE_MENU_ENTRY(m, D_00634A20[i]);
}

extern MenuEntry D_00635108[1];

void func_001581E4(void) {
    MenuManager *m = manager();
    int i;
    for (i = 0; i < 1; i++)
        RELEASE_MENU_ENTRY(m, D_00635108[i]);
}

extern MenuEntry D_00635160[1];

void func_00158978(void) {
    MenuManager *m = manager();
    int i;
    for (i = 0; i < 1; i++)
        RELEASE_MENU_ENTRY(m, D_00635160[i]);
}

extern MenuEntry D_006351B8[2];

void func_001594AC(void) {
    MenuManager *m = manager();
    int i;
    for (i = 0; i < 2; i++)
        RELEASE_MENU_ENTRY(m, D_006351B8[i]);
}
