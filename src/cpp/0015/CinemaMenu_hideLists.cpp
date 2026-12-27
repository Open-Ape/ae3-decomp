#include "common.h"

/* Ten rows of 32 bytes are followed by a count and selected row indices. */
struct Row { u8 pad[16]; int id; u8 pad14[12]; };
struct Part { Row rows[10]; int selected[10]; };
struct Self { u8 pad[0x140]; int count; int selected[10]; };

static inline Part *part(Self *self) { return (Part *)((u8 *)self + 4); }

extern "C" {
void *_Znwj(unsigned);
void WindowManager_construct(void *);
float WindowManager_setTextOpacity(void *, int, float);
extern void *windowManager;
void CinemaMenu_animateScreening(void *, f32);
void CinemaMenu_animateFile(void *, f32);
void CinemaMenu_animateActors(void *, f32);
void CinemaMenu_animateSets(void *, f32);
void CinemaMenu_animateCamera(void *, f32);
void CinemaMenu_animateRename(void *, f32);
void CinemaMenu_animateMusic(void *, f32);
void CinemaMenu_animateSounds(void *, f32);
void CinemaMenu_animateSubtitles(void *, f32);
void CinemaMenu_animateReturn(void *, f32);
}

static inline void *manager()
{
    if (!windowManager) {
        void *p = _Znwj(4096);
        WindowManager_construct(p);
        windowManager = p;
    }
    return windowManager;
}

/* Makes the captions and all lists invisible, just before another screen of the studio opens. */
extern "C" void CinemaMenu_hideLists(Self *self)
{
    void *mgr = manager();
    for (int i = 0; i < self->count; ++i) {
        int index = part(self)->selected[i];
        WindowManager_setTextOpacity(mgr, part(self)->rows[index].id, 0.0f);
    }
    CinemaMenu_animateScreening(self, 0.0f);
    CinemaMenu_animateFile(self, 0.0f);
    CinemaMenu_animateActors(self, 0.0f);
    CinemaMenu_animateSets(self, 0.0f);
    CinemaMenu_animateCamera(self, 0.0f);
    CinemaMenu_animateRename(self, 0.0f);
    CinemaMenu_animateMusic(self, 0.0f);
    CinemaMenu_animateSounds(self, 0.0f);
    CinemaMenu_animateSubtitles(self, 0.0f);
    CinemaMenu_animateReturn(self, 0.0f);
}
