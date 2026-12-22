// func_00512788: MotStreamChunkHandler::onVisit. The class and method names come from the function's own string.
#include "common.h"

class MotStreamChunkHandler {
public:
    virtual ~MotStreamChunkHandler();
    virtual void onVisit(int, int, void *, int);
};

extern "C" {
extern s32 D_006AF5A0;
int abs(int);
int strncmp(const char *, const char *, unsigned);
void func_00266D78(s32);
/* matching device: the definition returns the allocated address as an s32 and takes the two texts as void pointers. */
u8 *func_0036EDAC(s32, const char *, const char *);
/* matching device: the definition is a wrapper declared without parameters that passes them on; this caller passes four. */
void func_0036CC44(s32 *, s32, u8 *, s32);
void func_00265948(u8 *, u8, u8);
void func_0036EDE8(void *);
}

/* A compressed chunk starts with "COMP" and its expanded size. It is expanded into a temporary buffer first. */
void MotStreamChunkHandler::onVisit(int first, int second, void *data, int size)
{
    abs(first - second);
    if (second < 2)
        D_006AF5A0 = second;
    else
        D_006AF5A0++;
    func_00266D78(second);

    if (strncmp((const char *)data, "COMP", 4) == 0) {
        s32 *packed = (s32 *)data + 1;
        s32 length = *packed;
        u8 *buffer = func_0036EDAC(length, "command Inflate", __PRETTY_FUNCTION__);
        func_0036CC44(packed, size - 4, buffer, length);
        func_00265948(buffer, 1, 1);
        func_0036EDE8(buffer);
    } else {
        func_00265948((u8 *)data, 1, 1);
    }
}
