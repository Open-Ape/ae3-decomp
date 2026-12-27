typedef struct MenuManager MenuManager;
typedef struct {
    char pad[0x40];
    void *object;
    int unknown[2];
    int handle;
    int tail;
} MenuEntry;

extern MenuManager *windowManager;
extern void *_Znwj(unsigned int);
extern void _ZdlPv(void *);
extern void WindowManager_construct(MenuManager *);
extern void Layout_clear(void *);
extern void WindowManager_close(MenuManager *, int);

static inline MenuManager *manager(void) {
    if (!windowManager) {
        MenuManager *m = _Znwj(0x1000);
        WindowManager_construct(m);
        windowManager = m;
    }
    return windowManager;
}

/* The first cleanup may change the stored pointer. Reload before deletion.
 * Keep direct table indexing so EE GCC reuses the table base. */
#define RELEASE_MENU_ENTRY(m, entry) do { \
    void *object; \
    Layout_clear((entry).object); \
    object = (entry).object; \
    if (object) { \
        Layout_clear(object); \
        _ZdlPv(object); \
    } \
    WindowManager_close(m, (entry).handle); \
} while (0)

extern MenuEntry D_00633EE0[1];

/* Frees the pictures and text windows of the entry Play below the item Screening. */
void CinemaMenu_freeScreening(void) {
    MenuManager *m = manager();
    int i;
    for (i = 0; i < 1; i++)
        RELEASE_MENU_ENTRY(m, D_00633EE0[i]);
}

extern MenuEntry D_00633F38[2];

/* Frees the pictures and text windows of the entries Rename and Save below the item File. */
void CinemaMenu_freeFile(void) {
    MenuManager *m = manager();
    int i;
    for (i = 0; i < 2; i++)
        RELEASE_MENU_ENTRY(m, D_00633F38[i]);
}

extern MenuEntry D_00633FE0[4];
extern MenuEntry D_00634130[3];

/* Frees the pictures and text windows of the four actors and their commands. */
void CinemaMenu_freeActors(void) {
    MenuManager *m = manager();
    int i;
    for (i = 0; i < 4; i++)
        RELEASE_MENU_ENTRY(m, D_00633FE0[i]);
    for (i = 0; i < 3; i++)
        WindowManager_close(m, D_00634130[i].handle);
}

extern MenuEntry D_00634230[21];

/* Frees the pictures and text windows of the list of the 21 stages below the item Movie Set. */
void CinemaMenu_freeSets(void) {
    MenuManager *m = manager();
    int i;
    for (i = 0; i < 21; i++)
        RELEASE_MENU_ENTRY(m, D_00634230[i]);
}

extern MenuEntry D_00634918[1];
extern int D_006349BC[1];

/* Frees the picture and the text windows of the entry below the item Camera. */
void CinemaMenu_freeCamera(void) {
    MenuManager *m = manager();
    int i;
    for (i = 0; i < 1; i++)
        RELEASE_MENU_ENTRY(m, D_00634918[i]);
    for (i = 0; i < 1; i++)
        WindowManager_close(m, D_006349BC[i]);
}

extern MenuEntry D_006349C8[1];

/* Frees the picture and text window of the entry Edit below the unused item Rename. */
void CinemaMenu_freeRename(void) {
    MenuManager *m = manager();
    int i;
    for (i = 0; i < 1; i++)
        RELEASE_MENU_ENTRY(m, D_006349C8[i]);
}

extern MenuEntry D_00634A20[21];

/* Frees the pictures and text windows of the list of music below the item Music. */
void CinemaMenu_freeMusic(void) {
    MenuManager *m = manager();
    int i;
    for (i = 0; i < 21; i++)
        RELEASE_MENU_ENTRY(m, D_00634A20[i]);
}

extern MenuEntry D_00635108[1];

/* Frees the pictures and text windows of the entry Add Sound Effect below the item Sound effects. */
void CinemaMenu_freeSounds(void) {
    MenuManager *m = manager();
    int i;
    for (i = 0; i < 1; i++)
        RELEASE_MENU_ENTRY(m, D_00635108[i]);
}

extern MenuEntry D_00635160[1];

/* Frees the pictures and text windows of the entry Add subtitles below the item Subtitles. */
void CinemaMenu_freeSubtitles(void) {
    MenuManager *m = manager();
    int i;
    for (i = 0; i < 1; i++)
        RELEASE_MENU_ENTRY(m, D_00635160[i]);
}

extern MenuEntry D_006351B8[2];

/* Frees the pictures and text windows of the two entries below the item Return, title screen and Theater. */
void CinemaMenu_freeReturn(void) {
    MenuManager *m = manager();
    int i;
    for (i = 0; i < 2; i++)
        RELEASE_MENU_ENTRY(m, D_006351B8[i]);
}
