#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00165220(s32);                         /* extern */
M2C_UNK func_0020AF68(void *);                      /* extern */
s32 (***func_0032161C())(M2C_UNK);                  /* extern */
extern s32 *D_00697CF8;

void func_0032ABCC(void *arg0) {
    void **temp_t7;

    func_00165220(arg0 + 0x3D8);
    func_00165220(arg0 + 0x3DC);
    temp_t7 = M2C_FIELD(arg0, void ***, 0x68);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
        M2C_FIELD(arg0, void ***, 0x68) = NULL;
    }
    func_0031C390(D_00697CF8, arg0);
    func_0020AF68(arg0);
}
