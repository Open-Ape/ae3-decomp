#include "common.h"

/* Virtual slots inferred from the two loop bounds and the lookup by row and column.
 * Both error formats print the parameter name as a string. */
struct Parameter {
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void unused4();
    virtual void unused5();
    virtual s32 read(const char *name);
};

struct ParameterGrid {
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual s32 columns();
    virtual s32 rows();
    virtual Parameter *get(s32 row, s32 column);
};

extern "C" {
extern const char D_006CDBD0[], D_006CDC00[];
void func_0016F1F8(const char *, ...);

bool func_00165A70(ParameterGrid *self, const char *name)
{
    for (s32 row = 0; row < self->rows(); row++) {
        for (s32 col = 0; col < self->columns(); col++) {
            Parameter *item = self->get(row, col);
            if (item) {
                if (!(u8)item->read(name)) {
                    func_0016F1F8(D_006CDBD0, name);
                    return false;
                }
            } else {
                func_0016F1F8(D_006CDC00, name);
                return false;
            }
        }
    }
    return true;
}
}
