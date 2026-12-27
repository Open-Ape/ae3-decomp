/* BgmTask_load: sets up a BGM track object: stores its name, then asks the sound manager singleton
 * (D_006B3EB0, created on demand) to open the stream in one of three modes. Each branch keeps its own local
 * track pointer (one shared local merges the registers differently from retail). */
#include "common.h"

struct Name { u128 a, b; };

struct Track {
    void *h;      /* 0x00 */
    s32 pad04[2];
    s32 c;        /* 0x0C */
    s32 pad10[4];
    void *src;    /* 0x20 */
};

struct Obj {
    void *vt;
    s32 pad[4];
    Track *p;     /* 0x14 */
    u8 flag;      /* 0x18 */
    u8 pad2[7];
    Name name;    /* 0x20 */
};

class Sound {
public:
    s32 Sound_loadVabFromMemory(void *a, void *b, void *c, const char *name, s32 mode, s32 x, s32 y);
};

extern "C" {
extern char D_00713D80[];
extern void *D_006B3EB0 __attribute__((weak));
extern s32 D_00697F10;
void *operator_new(s32);
s32 Sound_construct(void *);
s32 Sound_createState(void *);
Name Octaword_fromText(const char *s);
void BgmTask_setName(Obj *self, Name n);
s32 strcmp(const char *, const char *);
s32 SoundBgm_isCostumeLoad(void);
void *SoundBgm_getCostumeHd(void);
void *SoundBgm_getCostumeMidi(void);
s32 SoundBgm_fillAllocForCostume(void *, void *);
s32 MemoryManager_free(void *);
void *SHandle_h2p(void *);
void *CVabdescTask_getVabId(void *);
s32 Sg2Sequence_open(void *, void *, s32);
s32 BgmTask_doNothing(Obj *);
s32 Sound_loadVabFromMemory(Sound *, void *a, void *b, void *c, const char *name, s32 mode, s32 x, s32 y);
}

static inline Sound *getSound()
{
    if (D_006B3EB0 == 0) {
        void *p = operator_new(0x34);
        Sound_construct(p);
        D_006B3EB0 = p;
    }
    if (D_00697F10 == 0) {
        Sound_createState(D_006B3EB0);
    }
    return (Sound *)D_006B3EB0;
}

extern "C" void BgmTask_load(Obj *self, void *a1, void *a2, void *a3, void *t0, const char *name, u8 t2)
{
    s32 flag;

    BgmTask_setName(self, Octaword_fromText(name));
    flag = 0;
    if (strcmp(name, D_00713D80) == 0) {
        Track *t = self->p;
        *(s32 *)t = Sound_loadVabFromMemory(getSound(), a2, a3, t0, name, 2, 0, 0);
    } else if (SoundBgm_isCostumeLoad() != 0) {
        flag = 1;
        if (a1 == 0) {
            Track *t = self->p;
            *(s32 *)t = Sound_loadVabFromMemory(getSound(), SoundBgm_getCostumeHd(), 0, 0, name, 3, 1, 0);
        } else {
            SoundBgm_fillAllocForCostume(a2, a1);
            MemoryManager_free(a2);
            MemoryManager_free(a1);
            Track *t = self->p;
            *(s32 *)t = Sound_loadVabFromMemory(getSound(), SoundBgm_getCostumeHd(), 0, t0, name, 3, 1, 0);
        }
    } else {
        Track *t = self->p;
        *(s32 *)t = Sound_loadVabFromMemory(getSound(), a2, a3, t0, name, 1, 0, t2);
    }
    if (flag == 0) {
        Track *t = self->p;
        t->src = a1;
        t->c = Sg2Sequence_open(CVabdescTask_getVabId(SHandle_h2p(t->h)), self->p->src, 2);
    } else {
        Track *t = self->p;
        self->flag = 1;
        t->src = SoundBgm_getCostumeMidi();
        Track *u = self->p;
        u->c = Sg2Sequence_open(CVabdescTask_getVabId(SHandle_h2p(u->h)), self->p->src, 2);
    }
    BgmTask_doNothing(self);
}
