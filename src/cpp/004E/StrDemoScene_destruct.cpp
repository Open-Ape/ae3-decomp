#pragma interface
#include "common.h"

extern "C" void stageFiles_free() throw();
extern "C" void StaticDataBuffer_removeArchives(void *) throw();
extern "C" s32 strDemo_isCommanderDemo(void *) throw();
extern "C" s32 strDemo_isMesalGearDemo(void *) throw();
extern "C" void DemoHeroModels_destruct(void *) throw();
extern "C" void ProcessList_destruct(void *) throw();
extern "C" void *playerDataBuffer;

struct Part_004EFD68 {
    s32 raw[4];
    ~Part_004EFD68() throw() { DemoHeroModels_destruct(this); }
};

struct Member_004EFD68 {
    s32 raw[4];
    ~Member_004EFD68() throw() { ProcessList_destruct(this); }
};

struct Scene {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual ~Scene() {}
};

struct StrDemoScene : Scene {
    virtual ~StrDemoScene();
    unsigned char reserved_4[0xC];
    unsigned char m10[0x20];
    bool active;
    unsigned char pad31[7];
    Part_004EFD68 *part;
    unsigned char pad3C[0x14];
    Member_004EFD68 m50;
};

StrDemoScene::~StrDemoScene() {
    if (active) {
        stageFiles_free();
        if (part != 0) {
            delete part;
        } else {
            StaticDataBuffer_removeArchives(playerDataBuffer);
        }
    } else if (strDemo_isCommanderDemo(m10) != 0 || strDemo_isMesalGearDemo(m10) != 0) {
        stageFiles_free();
    }
}
