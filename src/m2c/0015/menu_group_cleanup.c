typedef struct { void *group; int pad[4]; int id; int gap[2]; } Entry;
typedef struct { Entry entries[10]; char pad[0x38]; void *extra; } Menu;
typedef struct Manager Manager;
extern Manager *windowManager;
void *_Znwj(unsigned);
void _ZdlPv(void *);
void WindowManager_construct(Manager *);
void WindowManager_close(Manager *, int);
void WindowManager_closeAll(Manager *);
void Layout_clear(void *);
void spriteLayers_delete(int);
/* These helpers use global tables. The US caller still passes the menu in a0. */
void CinemaMenu_freeScreening();
void CinemaMenu_freeFile();
void CinemaMenu_freeActors();
void CinemaMenu_freeSets();
void CinemaMenu_freeCamera();
void CinemaMenu_freeRename();
void CinemaMenu_freeMusic();
void CinemaMenu_freeSounds();
void CinemaMenu_freeSubtitles();
void CinemaMenu_freeReturn();

static inline Manager *manager(void)
{
    if (!windowManager) {
        Manager *m = _Znwj(0x1000);
        WindowManager_construct(m);
        windowManager = m;
    }
    return windowManager;
}

/* The first cleanup can replace the group. Reload its pointer before deletion. */
static inline void release(void **slot)
{
    Layout_clear(*slot);
    void *group = *slot;
    if (group) {
        Layout_clear(group);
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
        WindowManager_close(m, ((Entry *)((char *)self + offset))->id); \
    } \
    CinemaMenu_freeScreening(self); \
    CinemaMenu_freeFile(self); \
    CinemaMenu_freeActors(self); \
    CinemaMenu_freeSets(self); \
    CinemaMenu_freeCamera(self); \
    CinemaMenu_freeRename(self); \
    CinemaMenu_freeMusic(self); \
    CinemaMenu_freeSounds(self); \
    CinemaMenu_freeSubtitles(self); \
    CinemaMenu_freeReturn(self); \
    release(&self->extra); \
    WindowManager_closeAll(manager()); \
    spriteLayers_delete(6); \
    spriteLayers_delete(31); \
}

DEFINE_MENU_CLEANUP(CinemaMenu_destruct_base)
DEFINE_MENU_CLEANUP(CinemaMenu_destruct)
