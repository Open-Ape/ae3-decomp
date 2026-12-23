#include "common.h"

struct Name { s128 lo, hi; };

extern "C" {
void *_Znwj(unsigned);
void func_00118A30(void *);
void func_001324FC(void *);
void func_00114F08(void *);
/* matching device: the definition takes no argument, the caller passes the new object. */
void func_0011662C(void *);
void func_001315B4(void *);
void func_0012F9E4(void *);
void func_00116158(void *);
/* matching device: the definition takes no argument, the caller passes one. */
void func_0012665C(void *);
void func_00132708(void *);
void func_00115008(void *);
void _ZN10castKeeper4initEv(void *);
void func_00131778(void *);
void func_0012FA8C(void *);
void func_001309D0(void *);
/* matching device: the definition takes no argument, the caller passes one. */
void func_0011623C(void *);
Name Octaword_fromText(const char *);
void func_003648AC(Name);
void func_00255B34();
/* matching device: the definition takes no argument, the caller passes one. */
void func_0036EDFC(const char *);
/* matching device: the definition takes a u8; the caller passes a full word. */
void func_00290630(s32);
void func_00286EA4(s32);
/* matching device: the definition takes a word pointer; the caller passes a string. */
void func_00255718(const char *);
void *func_00281870();
void *func_002818B8(void *, void *);
bool func_00288498(s32, s32, s32);
void *func_002559A0();
void func_0026706C(void *);
void *func_00267608();
void func_0015A708(void *, s32);
void *func_001683DC();
void func_001EA018(Name, void *, void *);
void *func_00497C90(s32);
void func_00125E78(void *);
void *func_00498A38(s32);
void func_0036EE38();
void *func_00498AB8(s32);
extern void *D_006318B4, *D_006318B8, *D_006318BC, *D_006318C0, *D_006318C4, *D_006318C8, *D_006318CC, *D_006318D0;
extern void *D_006A59F8, *D_006A5A9C, *D_006A5AA0, *D_006A5AA4, *D_006A5AA8, *D_006A5AAC, *D_006A5AB0, *D_006A5AB4;
extern const Name D_006C50F0;
extern const char D_006C5110[], D_006C5118[], D_006C5128[];
}


/* Create a subsystem, keep it as the owned pointer and publish it as the current instance. */
/* matching device: the owner address is taken before the allocation. */
#define INSTALL(owner, current, size, construct) \
    do { \
        void **slot = &owner; \
        void *object = _Znwj(size); \
        construct(object); \
        *slot = object; \
        if (object) \
            current = object; \
    } while (0)

/* A list of loaded packages and three entries added to it at start-up. */
struct Game {
    u8 pad[8];
    u8 list[4];
    u8 first[4], second[4], third[4];
};

/* Starts the game: allocation labels, subsystems and package list. */
extern "C" void func_0049841C(Game *self)
{
    func_003648AC(Octaword_fromText(D_006C5110));
    func_00255B34();
    func_0036EDFC(D_006C5118);
    func_00290630(0);
    func_00286EA4(1);
    INSTALL(D_006318CC, D_006A5A9C, 0x14, func_00118A30);
    func_00255718(D_006C5128);
    {
        Name name = D_006C50F0;
        func_002818B8(func_00281870(), &name);
    }
    func_00288498(8, 0x20, 0);
    func_00288498(0x1A, 0x20, 0);
    func_0026706C(func_002559A0());
    func_0015A708(self->list, (s32)func_00267608());
    func_0015A708(self->list, (s32)self->first);
    func_0015A708(self->list, (s32)self->second);
    func_0015A708(self->list, (s32)func_001683DC());
    func_0015A708(self->list, (s32)self->third);
    func_001EA018(Octaword_fromText(D_006C5110), 0, 0);
#ifdef VERSION_SCPS_15096
    INSTALL(D_006318C0, D_006A59F8, 0x38, func_001324FC);
#else
    INSTALL(D_006318C0, D_006A59F8, 0x3C, func_001324FC);
#endif
    func_00132708(D_006318C0);
    INSTALL(D_006318B4, D_006A5AA0, 0x50, func_00114F08);
    func_00115008(D_006318B4);
    INSTALL(D_006318B8, D_006A5AA4, 0x100, func_0011662C);
    _ZN10castKeeper4initEv(D_006318B8);
    INSTALL(D_006318BC, D_006A5AA8, 0x14, func_001315B4);
    func_00131778(D_006318BC);
    INSTALL(D_006318C4, D_006A5AAC, 0x18, func_0012F9E4);
    func_0012FA8C(D_006318C4);
    func_001309D0(D_006318C4);
    INSTALL(D_006318C8, D_006A5AB0, 4, func_00116158);
    func_0011623C(D_006318C8);
    func_00125E78(func_00497C90(0));
    func_00498A38(0);
    func_0036EE38();
    INSTALL(D_006318D0, D_006A5AB4, 0xA0, func_0012665C);
    func_00498AB8(0);
}
