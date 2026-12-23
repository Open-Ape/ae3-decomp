// Ends the work with the memory card (a member function of McAccess whose name is unknown): frees the saved games
// and, when no game was loaded, brings back the state from before the menu.
#include "mc_access.h"

struct Name { u128 a, b; };
/* matching device: volatile preserves the order of the buffer loads */
struct GZDeflator { void *volatile m_data; volatile int m_size; };
extern "C" {
extern Name D_006F1E90;
extern u8 D_00649910[];
void func_0036EDE8(void *);
void func_0036CC44(const void *source, s32 size, u8 *target, s32 targetSize);
s32 func_00270144(void *, u8 *);
void *func_002716BC();
void func_00371388(void *);
s32 func_003713E0(void *, u8 *);
void func_00371424(void *, const Name &, s32);
void func_0036C74C(GZDeflator *);
}

extern "C" void func_0052F9DC(McAccess *card)
{
    if (card->files) {
        for (s32 i = 0; i < MC_SLOTS; i++)
            func_0036EDE8(card->slots[i].save);
        if (!*card->loaded) {
            func_0036CC44(card->backup->m_data, card->backup->m_size, card->work, 0x10000);
            s32 offset = func_00270144(D_00649910, card->work);
            func_00371388(func_002716BC());
            func_003713E0(func_002716BC(), card->work + offset);
        }
        if (*card->loaded || *card->saved) {
            void *table = func_002716BC();
            Name name = D_006F1E90;
            func_00371424(table, name, 0);
        }
        func_0036EDE8(card->work);
        GZDeflator *backup = card->backup;
        if (backup) {
            func_0036C74C(backup);
            ::operator delete(backup);
        }
        func_0036EDE8(card->files);
        card->files = 0;
    }
}
