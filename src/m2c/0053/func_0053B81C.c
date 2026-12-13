#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0038D4FC(void *);
M2C_UNK func_0049C150(void *);
void func_0053ADE8(void *);
void _ZdlPv(void *);

void func_0053B81C(void *arg0) {
    u8 workspace[0x20] __attribute__((aligned(16)));

    void **entry;
    void *value;
    void *temp_t6;
    void *temp_t6_2;
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, void **, 0xAC);
    temp_t6 = M2C_FIELD(temp_t7, void **, 8);
    M2C_FIELD(workspace, void **, 0x10) = temp_t7;
    M2C_FIELD(workspace, void **, 0) = temp_t6;
    if (temp_t6 != temp_t7) {
        do {
            entry = M2C_FIELD(M2C_FIELD(workspace, void **, 0), void ***, 0x14);
            if (entry != NULL) {
                func_0038D4FC(*entry);
                value = *entry;
                if (value != 0) {
                    func_0038D4FC(value);
                    _ZdlPv(value);
                }
                _ZdlPv(entry);
            }
            func_0049C150(workspace);
            temp_t6_2 = M2C_FIELD(arg0, void **, 0xAC);
            M2C_FIELD(workspace, void **, 0x10) = temp_t6_2;
        } while (M2C_FIELD(workspace, void **, 0) != temp_t6_2);
    }
    func_0053ADE8(arg0 + 0xAC);
}
