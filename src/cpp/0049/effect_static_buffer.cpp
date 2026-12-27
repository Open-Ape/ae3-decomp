// EffectHost_allocate: virtual void* <unnamed>::PS2Customizer::doGetStaticBuffer(unsigned int) (name from the game's own
// debug text at 0x006CDE00). The effects system asks for its work memory here.
#include "common.h"

extern "C" {
extern const char D_006CDE00[]; /* "virtual void* <unnamed>::PS2Customizer::doGetStaticBuffer(unsigned int)" */
extern const char D_006CDE48[]; /* "EffectPtBuf" */
void *MemoryManager_allocate(u32 size, const char *name, const char *function);
}

/* The game's virtual table of the class is at 0x006A5FB0. The class is outside the unnamed namespace here, because the
   table is built elsewhere and has to find the function. */
class PS2Customizer {
public:
    void *doGetStaticBuffer(unsigned int size) __asm__("EffectHost_allocate"); /* virtual in the game */
};

void *PS2Customizer::doGetStaticBuffer(unsigned int size)
{
    return MemoryManager_allocate(size, D_006CDE48, D_006CDE00);
}
