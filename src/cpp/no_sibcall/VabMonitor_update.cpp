// VabMonitor_update: update of a debug page that edits two numbers (0..999) with the pad. One pair of buttons picks the
// number, the others step it by 1 (or the first one by 20), and the action button looks up the current bank's handle
// ("CSoundTask", "VabDesc.", bank name) and plays it with the two numbers.
/* matching device: this folder's -fno-optimize-sibling-calls keeps the last call as a jal. */
#include "common.h"

struct Pad { u32 held, pressed; };
struct Handle;

struct Page {
    u8 pad00[0x14];
    s32 frame;
    s32 first, second;
    s32 pad20;
    s32 row;
};

extern "C" {
Handle *tasks_getRoot(void) throw();
Handle *CTask_findChild(void *, const char *) throw();
void CVabdescTask_playEffect(void *, s32, s32, s32) throw();
void *SHandle_h2p(void *) throw();
s32 SHandle_isAlive(void *) throw();
s32 SHandle_trace(void *, const char *) throw();
}
extern Pad pads_states;
extern const char *D_006981E0;     // current bank name
extern const char D_00715248[];    // "CSoundTask"
extern const char D_00715258[];    // "VabDesc."
extern const char D_00715260[];

/* pmaxw / pminw on two ints and the low word of the result (sll x,x,0), as in src/cpp/0036/sound_getVolumeAt.cpp:
   no C form gives these instructions */
static inline s128 PMaxW(s32 a, s32 b) { s128 r; __asm__("pmaxw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); return r; }
static inline s128 PMinW(s32 a, s32 b) { s128 r; __asm__("pminw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); return r; }
static inline s32 GetXi(s128 v) { s32 i; __asm__("sll %0,%1,0" : "=r"(i) : "r"(v)); return i; }
static inline s32 Clamp(s32 v, s32 lo, s32 hi) { return GetXi(PMinW(GetXi(PMaxW(v, lo)), hi)); }

extern "C" void VabMonitor_update(Page *page)
{
    Pad *pad = &pads_states;

    page->frame++;
    if (pad->pressed & 4) page->row -= page->row > 0;
    if (pad->pressed & 8) page->row += page->row < 1;
    switch (page->row) {
    case 0:
        if (pad->pressed & 0x10) page->first -= page->first > 0;
        else if (pad->pressed & 0x20) page->first++;
        if (pad->pressed & 0x2000) page->first += 20;
        else if (pad->pressed & 0x400) page->first -= 20;
        break;
    case 1:
        if (pad->pressed & 0x10) page->second -= page->second > 0;
        else if (pad->pressed & 0x20) page->second++;
        break;
    }
    page->first = Clamp(page->first, 0, 999);
    page->second = Clamp(page->second, 0, 999);
    if (pad->pressed & 0x200) {
        Handle *sounds = CTask_findChild(SHandle_h2p(tasks_getRoot()), D_00715248);
        Handle *h = CTask_findChild(SHandle_h2p(CTask_findChild(SHandle_h2p(sounds), D_00715258)), D_006981E0);
        SHandle_trace(h, D_00715260);
        if ((u8)SHandle_isAlive(h)) {
            CVabdescTask_playEffect(SHandle_h2p(h), page->first, page->second, 0);
        }
    }
}
