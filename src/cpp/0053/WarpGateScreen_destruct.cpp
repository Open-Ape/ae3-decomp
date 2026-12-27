// WarpGateScreen_destruct / WarpGateScreen_delete: complete and deleting destructors of a class (vtable WarpGateScreen_vtable, base
// vtable ModalScreen_vtable restored at the end); the base-object copy is not in the retail program.
#include "common.h"

extern "C" {
void _ZdlPv(void *);
void Layout_clear(void *) throw();
void Layout_destruct(void *) throw();
void StageClearMark_destruct(void *) throw();
void MonkeyCount_destruct(void *) throw();
void StageTitle_destruct(void *) throw();
void BestTime_destruct(void *) throw();
void StageModeHelp_destruct(void *) throw();
void StageArrows_destruct(void *) throw();
void PackDirectory_destruct(void *) throw();
void Ipicture_close(void *) throw();
void Ipicture_destruct(void *) throw();
void spriteLayers_delete(s32) throw();
void StepRunner_stop(void *) throw();
void MemoryManager_popGroup(void) throw();
void cameras_remove(s32) throw();
void *fileReader(void) throw();
void *FileReader_getChunk(void *, s32, s32) throw();
void FileReader_closeChunkFile(void *, s32) throw();
void ArchiveReader_construct(void *, void *) throw();
void ArchiveReader_removeResources(void *) throw();
void ArchiveReader_destruct(void *) throw();
extern s32 warpGate_step;
extern char ModalScreen_vtable[];
}

struct Inner { ~Inner() { Layout_destruct(this); } };
struct Holder { Inner *p; ~Holder() { Layout_clear(p); delete p; } };
struct T1 { ~T1() { StageClearMark_destruct(this); } };
struct T2 { ~T2() { MonkeyCount_destruct(this); } };
struct T3 { ~T3() { StageTitle_destruct(this); } };
struct T4 { ~T4() { BestTime_destruct(this); } };
struct T5 { ~T5() { StageModeHelp_destruct(this); } };
struct T6 { ~T6() { StageArrows_destruct(this); } };
struct Scene { ~Scene() { PackDirectory_destruct(this); } };
struct Elem {
    u8 pad[0x18];
};
struct Table {
    Elem e[2];
    ~Table()
    {
        register Elem *p asm("s1") = e + 2; /* matching device: register pin */
        Ipicture_close(&e[0]);
        Ipicture_close(&e[1]);
        while (e != p) {
            --p;
            Ipicture_destruct(p);
        }
    }
};
struct Cursor {
    u8 pad[0x10];
    Cursor(void *p) { ArchiveReader_construct(this, p); }
    ~Cursor() { ArchiveReader_destruct(this); }
};

extern "C" {
extern Holder *warpGate_stageRow;
extern T1 *warpGate_clearMark;
extern T2 *warpGate_monkeyCount;
extern T3 *warpGate_stageTitle;
extern T4 *warpGate_bestTime;
extern T5 *warpGate_modeHelp;
extern T6 *warpGate_arrows;
extern Table *warpGate_preview;
}

struct WarpGateScreen {
    s32 f4;
    Scene *scene;
    s32 handle;
    u8 pad10[0x30];
    bool active;
    s32 f44;
    s32 f48;
    virtual void key();
    virtual ~WarpGateScreen();
};

WarpGateScreen::~WarpGateScreen()
{
    if (active) {
        delete warpGate_stageRow;
        delete warpGate_clearMark;
        delete warpGate_monkeyCount;
        delete warpGate_stageTitle;
        delete warpGate_bestTime;
        delete warpGate_modeHelp;
        delete warpGate_arrows;
        spriteLayers_delete(15);
        StepRunner_stop(&warpGate_step);
        delete scene;
        MemoryManager_popGroup();
        active = false;
    }
    cameras_remove(handle);
    if (warpGate_preview) {
        delete warpGate_preview;
        void *mgr = fileReader();
        if (f48 >= 0) {
            Cursor c(FileReader_getChunk(mgr, f44, f48));
            ArchiveReader_removeResources(&c);
        }
        FileReader_closeChunkFile(mgr, f44);
    }
    *(void **)this = ModalScreen_vtable;
}
extern "C" void WarpGateScreen_destruct(WarpGateScreen *) __attribute__((alias("_ZN14WarpGateScreenD1Ev")));
extern "C" void WarpGateScreen_delete(WarpGateScreen *) __attribute__((alias("_ZN14WarpGateScreenD0Ev")));
