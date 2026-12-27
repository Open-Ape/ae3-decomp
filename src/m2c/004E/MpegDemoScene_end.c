#include "common.h"
#include "m2c_macros.h"

s32 FileReader_load();
M2C_UNK FileReader_free();
s32 FileReader_getDefaultAllocator();
s32 fileReader();
M2C_UNK PackageReader_construct();
M2C_UNK PackageReader_destruct();
M2C_UNK PackageReader_removeResources();
M2C_UNK screen_setOptions();
M2C_UNK spriteLayers_delete();
M2C_UNK NamedLayout_free();
extern M2C_UNK D_006E36B0;
extern M2C_UNK D_006E36F0;

/* Restores the output options of the screen and frees the title picture of the play demos. */
s32 MpegDemoScene_end(void *arg0) {
    u8 sp[0x10];
    s32 temp_v0;

    screen_setOptions(arg0 + 0x124);
    if (M2C_FIELD(arg0, u8 *, 0x33) != 0) {
        NamedLayout_free(arg0 + 0x38);
        spriteLayers_delete(0x1E);
        temp_v0 = fileReader();
        PackageReader_construct(sp, FileReader_load(temp_v0, &D_006E36B0, FileReader_getDefaultAllocator(temp_v0), 0));
        PackageReader_removeResources(sp);
        PackageReader_destruct(sp);
        FileReader_free(temp_v0, &D_006E36F0);
    }
    return 2;
}
