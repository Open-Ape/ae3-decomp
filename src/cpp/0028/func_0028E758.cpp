// Loads one named UI animation from a script section into slot i, replacing the animation the slot held.
#include "common.h"

/* Handle layouts follow the constructors and the 16-byte table stride. Field names are inferred. */
struct File { void *entries; u8 pad[12]; };
struct Reader { void *table; u8 pad[12]; };
struct List { void *items; s32 index; u8 pad[8]; };
struct Entry { const char *name; s32 field4; s32 value; s32 fieldC; };

struct Clip { s32 pad[2]; f32 frames; };
struct Player {
    Clip *clip;
    void *field4, *field8, *fieldC, *field10, *field14, *field18;
    Player() { clip = 0; field8 = 0; field4 = 0; fieldC = 0; field10 = 0; field14 = 0; }
};

/* Parallel arrays with one entry per slot. */
struct Slots {
    Player *players[32];
    s32 state[32], flags[32], index[32];
    f32 scale[32], time[32], next[32], end[32], a[32], b[32];
};
struct Menu { s32 field0; Slots slots; };

extern "C" {
extern const char D_006EF3C0[], D_006EF3C8[];
void func_0024DA28(File *);
void func_0024DAC0(File *);
s32 func_0024DC84(File *, const char *);
s32 func_00252BC4(void **, File *, const char *, const char *);
void **func_00252E1C();
void func_0026D030(List *);
void func_0026D0D0(List *);
s32 func_0026D120(List *);
/* matching device: the result is used as a pointer; the definition returns the same word as an integer. */
Entry *func_0026D214(List *, s32);
/* matching device: the second argument is passed as a word; the definition reads it as a pointer. */
void func_0026DD4C(Reader *, s32);
void func_0026DDC8(Reader *);
void func_0026DF38(Reader *, const char *, List *);
void func_0028EA8C(Menu *, s32);
/* matching device: the second argument is passed as a word; the definition reads it as a pointer. */
void func_0038D2DC(Player *, s32);
void func_0038D610(Player *, s32);
void func_0038DA5C(Player *, s32);
s32 strcmp(const char *, const char *);
void func_0028E758(Menu *, s32, s32, const char *, const char *, const char *);
}

static inline bool done(const List &list, s32 count) { return list.index >= count; }

void func_0028E758(Menu *self, s32 i, s32 mode, const char *path, const char *key, const char *name)
{
    Reader reader;
    List list;
    File file;
    void **manager = func_00252E1C();
    func_0024DA28(&file);
    func_00252BC4(manager, &file, path, D_006EF3C0);
    func_0026DD4C(&reader, func_0024DC84(&file, key));
    const char *section = D_006EF3C8;
    func_0026D030(&list);
    list.index = 0;
    func_0026DF38(&reader, section, &list);
    for (; !done(list, func_0026D120(&list)); list.index++) {
        if (strcmp(func_0026D214(&list, list.index)->name, name) == 0) {
            Slots *s = &self->slots;
            if (s->players[i] && s->index[i] == -1)
                func_0028EA8C(self, i);
            Player *player = new Player;
            s->players[i] = player;
            func_0038D2DC(player, func_0026D214(&list, list.index)->value);
            func_0038D610(player, mode);
            func_0038DA5C(s->players[i], 4);
            s->state[i] = 0;
            s->flags[i] = 15;
            s->index[i] = -1;
            s->scale[i] = 1.0f;
            s->end[i] = s->players[i]->clip->frames - 1.0f;
            s->next[i] = 0;
            s->time[i] = 0;
            s->a[i] = 0;
            s->b[i] = 0;
        }
    }
    func_0026D0D0(&list);
    func_0026DDC8(&reader);
    func_0024DAC0(&file);
}
