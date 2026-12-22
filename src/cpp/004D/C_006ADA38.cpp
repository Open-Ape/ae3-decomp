// C_006ADA38: constructor. func_00207F84 selects the first handler, which func_004D715C and its siblings replace.
#include "common.h"

struct C_006ADA38;
typedef int (C_006ADA38::*Handler)();

extern "C" s32 func_00207F84(void);
extern const Handler D_006DF298;
extern const Handler D_006DF2A0;

struct C_006ADA38 {
    int owner;
    Handler handler;
    u8 mode;
    int count;
    float scale;

    C_006ADA38(int owner, int mode);
    virtual void key();
};

C_006ADA38::C_006ADA38(int newOwner, int newMode) : mode(newMode), count(0), scale(-1.0f)
{
    /* matching device: one store, written as asm so that it is scheduled after the other members. */
    asm("sw %1,%0" : "=m"(owner) : "r"(newOwner));
    handler = func_00207F84() ? D_006DF298 : D_006DF2A0;
}
