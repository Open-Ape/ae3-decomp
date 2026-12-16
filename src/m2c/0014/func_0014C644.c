#include "common.h"

typedef struct { u8 pad[0x64]; s16 ids[4]; u8 pad6C[5]; s8 mode; } Selection;
typedef struct { u8 enabled; u8 pad[0x13]; s32 number; u8 pad18[0x54]; u8 flag, mode; u8 pad6E[6]; u8 last; } Info;
typedef struct { u8 pad[0x1C]; Info info; } Window;
typedef struct { u8 pad[0x10]; f32 value; s16 id; s16 pad16; } Frame;
typedef struct { u8 pad[0x64]; Frame *tracks[4]; } Tracks;
typedef struct { u8 pad[0x10]; int frame; } Clock;

extern void *D_006A5AAC;
extern Window *D_006A5AB4;
extern Clock *D_006A59F8;
extern Tracks *D_006A5AA4;
extern const char D_006CB460[], D_006CB470[], D_006CB490[], D_006CB4A0[];
extern const char D_006CB4B0[], D_006CB4C8[], D_006CB4E0[], D_006CB4F0[];
s32 func_0012FB3C(void *);
s32 *func_0015DA88(void);
void func_0015DAD8(s32 *, int, int);
void func_0015DAE8(s32 *, ...);
int sprintf(char *, const char *, ...);
s64 fptodp(float);

void func_0014C644(void)
{
    char buf[64];
    Selection *selection = (Selection *)func_0012FB3C(D_006A5AAC);
    Window *window = D_006A5AB4;
    Info *info = &window->info;
    int row;

    func_0015DAD8(func_0015DA88(), 32, 86);
    func_0015DAE8(func_0015DA88(), D_006CB460);
    if (info->enabled) {
        Frame *frame;
        /* matching device: hold id in s1 for the formatted call. */
        register int id asm("s1");
        /* matching device: hold frameId in s0 for the formatted call. */
        register int frameId asm("s0");
        id = selection->ids[0];
        frame = &D_006A5AA4->tracks[0][D_006A59F8->frame];
        frameId = frame->id;
        {
            s64 value = fptodp(frame->value);
            /* matching device: hold out in a0 for the formatted call. */
            register char *out asm("a0") = buf;
            /* matching device: hold fmt in s2 for the formatted call. */
            register const char *fmt asm("s2") = D_006CB470;
            sprintf(out, fmt, id, frameId, value);
        }
        func_0015DAD8(func_0015DA88(), 32, 102);
        func_0015DAE8(func_0015DA88(), buf);
        id = selection->ids[1];
        frame = &D_006A5AA4->tracks[1][D_006A59F8->frame];
        frameId = frame->id;
        sprintf(buf, D_006CB470, id, frameId, fptodp(frame->value));
        func_0015DAD8(func_0015DA88(), 32, 118);
        func_0015DAE8(func_0015DA88(), buf);
        id = selection->ids[2];
        frame = &D_006A5AA4->tracks[2][D_006A59F8->frame];
        frameId = frame->id;
        sprintf(buf, D_006CB470, id, frameId, fptodp(frame->value));
        func_0015DAD8(func_0015DA88(), 32, 134);
        func_0015DAE8(func_0015DA88(), buf);
        id = selection->ids[3];
        frame = &D_006A5AA4->tracks[3][D_006A59F8->frame];
        frameId = frame->id;
        sprintf(buf, D_006CB470, id, frameId, fptodp(frame->value));
        func_0015DAD8(func_0015DA88(), 32, 150);
        func_0015DAE8(func_0015DA88(), buf);
    } else {
        sprintf(buf, D_006CB4F0, selection->ids[0]);
        func_0015DAD8(func_0015DA88(), 32, 102);
        func_0015DAE8(func_0015DA88(), buf);
        sprintf(buf, D_006CB4F0, selection->ids[1]);
        func_0015DAD8(func_0015DA88(), 32, 118);
        func_0015DAE8(func_0015DA88(), buf);
        sprintf(buf, D_006CB4F0, selection->ids[2]);
        func_0015DAD8(func_0015DA88(), 32, 134);
        func_0015DAE8(func_0015DA88(), buf);
        sprintf(buf, D_006CB4F0, selection->ids[3]);
        func_0015DAD8(func_0015DA88(), 32, 150);
        func_0015DAE8(func_0015DA88(), buf);
    }
    sprintf(buf, D_006CB490, selection->mode);
    func_0015DAD8(func_0015DA88(), 32, 286);
    func_0015DAE8(func_0015DA88(), buf);
    row = 1;
    if (info->flag) {
        if (info->mode)
            sprintf(buf, D_006CB4B0);
        else
            sprintf(buf, D_006CB4A0);
        func_0015DAD8(func_0015DA88(), 32, 286 + row++ * 16);
        func_0015DAE8(func_0015DA88(), buf);
    }
    if (info->last) {
        sprintf(buf, D_006CB4C8);
        func_0015DAD8(func_0015DA88(), 32, 286 + row++ * 16);
        func_0015DAE8(func_0015DA88(), buf);
    }
    if (info->enabled) {
        sprintf(buf, D_006CB4E0, info->number);
        func_0015DAD8(func_0015DA88(), 32, 286 + row * 16);
        func_0015DAE8(func_0015DA88(), buf);
    }
}
