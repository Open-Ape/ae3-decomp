/* matching device: -fno-exceptions, because cleanup regions split the block around the allocation. */
#include "common.h"

struct Name { u128 a, b; };
struct Archive { u8 pad[0x10]; };
struct Manager;
struct Task;
struct SecretScreen;
typedef void (SecretScreen::*Handler)(void *);

extern "C" {
extern s32 D_00649910;
extern const char *D_00647BD8[];
extern void *D_006AE450[];
extern Handler D_006E4B98;
extern const char D_006E4BE8[], D_006E4C20[], D_006E4C70[], D_006E4C78[];
extern const Name D_006E4C30, D_006E4C50;

void *_Znwj(u32);
int sprintf(char *, const char *, ...);
s32 func_0022D2B4(const Name &, bool);
s32 func_0022E32C();
/* matching device: the definitions of these two profiling stubs take no arguments; retail passes them. */
void func_0024B820(const char *, u32);
void func_0024B828(const char *);
void *func_00252B3C(Manager *, const char *, s32, s32);
s32 func_00252C18(Manager *);
Manager *func_00252E1C();
void func_0025B550(void *);
s32 func_0025B980(void *);
void func_0026DD4C(Archive *, void *);
void func_0026DDC8(Archive *);
void func_0026DF50(Archive *);
void *func_00281870();
void func_002819FC(void *);
void func_00288798();
/* matching device: the definition types the name as a word and the member function pointer as a pair of words. */
Task *func_004E9CF4(void *, const char *, Handler, s32);
}

/* Partial layouts. Field names are placeholders. */
struct Graph {
    void **vtable;
    u8 pad4[0x234];
    Graph() { func_0025B550(this); }
};

struct SecretScreen : Graph {
    s32 image;
    s32 movie;
    s32 page;
    u8 pad244[12];
    SecretScreen(s32 kind)
    {
        page = kind;
        vtable = D_006AE450;
        movie = 0;
        char path[0x40];
        sprintf(path, D_006E4BE8, D_00647BD8[kind]);
        Manager *files = func_00252E1C();
        func_00252B3C(files, path, func_00252C18(files), 0);
        /* matching device: a second archive reserves the stack slot that retail leaves empty. */
        Archive unused;
        Archive archive;
        func_0026DD4C(&archive, func_00252B3C(files, path, func_00252C18(files), 0));
        func_0026DF50(&archive);
        func_0026DDC8(&archive);
        func_004E9CF4(this, D_006E4C20, D_006E4B98, 16);
    }
};

struct SecretScene {
    void *vtable;
    s32 pad4;
    s32 page;
    SecretScreen *screen;
    void close()
    {
        if (screen)
            ((void (*)(SecretScreen *))screen->vtable[1])(screen);
    }
};

/* Advances the secret-item viewer: page 5 leaves for the stage named by D_00649910, pages 0 and 1 open the next
 * screen, and any other page leaves for the scene made by func_0022E32C. Returns the next scene, or 0 to stay.
 * matching device: each page number is written out twice, so that it is loaded after the old screen is gone. */
extern "C" s32 func_004E98DC(SecretScene *self)
{
    func_0024B820(D_006E4C70, 0x80000080);
    if (func_0025B980(self->screen) == 0) {
        if (self->page == 5) {
            Name stage;
            if (!D_00649910)
                stage = D_006E4C30;
            else
                stage = D_006E4C50;
            return func_0022D2B4(stage, false);
        }
        if (self->page == 0) {
            self->close();
            self->page = 1;
            self->screen = new SecretScreen(1);
        } else if (self->page == 1) {
            self->close();
            self->page = 4;
            self->screen = new SecretScreen(4);
        } else
            return func_0022E32C();
    }
    func_0024B828(D_006E4C70);
    func_0024B820(D_006E4C78, 0x80000080);
    func_00288798();
    func_0024B828(D_006E4C78);
    func_002819FC(func_00281870());
    return 0;
}
