/* matching device: -mno-check-zero-division omits the divide trap, as in the game. */
#include "common.h"

/* Layouts and names are inferred from the calls and the field accesses. */
struct Name {
    s128 lo, hi;
};
struct Motion {
    virtual void play(const char *) = 0;
    virtual void loop(const char *) = 0;
};
struct Actor {
    virtual void slot0();
    virtual void slot1();
    virtual Motion *find(s128);
};
struct Parser {
    u8 data[0x150];
};
struct Text {
    u8 pad[0xA4];
    s32 wait;
};
struct Self {
    u8 pad[0x30];
    Text *text;
};

extern "C" {
extern const char D_0071D220[], D_0071D168[], D_0071D9B0[], D_0071D9B8[], D_0071D9C8[];
extern const s128 D_0071D1F0;
extern s32 D_00635480;
void Octaword_fromText(Name *, const char *);
Actor *entities_find_0020B130(const Name &);
void func_00385740(Parser *, const char *);
const char *func_00385790(Parser *);
s32 strcmp(const char *, const char *);
s32 atoi(const char *);
}

/* Runs a command line that starts with the word at D_0071D168: two commands take a motion name and the third sets
   the waiting time of the text, given in 60 Hz frames and converted for the 50 Hz video mode. */
extern "C" s32 func_00617AEC(Self *self, const char *line)
{
    Name name;
    Octaword_fromText(&name, D_0071D220);
    Actor *actor = entities_find_0020B130(name);
    if (!actor)
        return 1;

    Motion *motion = actor->find(D_0071D1F0);
    Parser parser;
    func_00385740(&parser, line);
    if (strcmp(func_00385790(&parser), D_0071D168) != 0)
        return 1;

    while (const char *word = func_00385790(&parser)) {
        if (strcmp(word, D_0071D9B0) == 0) {
            word = func_00385790(&parser);
            motion->play(word);
        } else if (strcmp(word, D_0071D9B8) == 0) {
            word = func_00385790(&parser);
            motion->loop(word);
        } else if (strcmp(word, D_0071D9C8) == 0) {
            s32 wait = atoi(func_00385790(&parser));
            s32 scaled = wait * 50;
            if (D_00635480 == 1)
                wait = scaled / 60;
            self->text->wait = wait;
        }
    }
    return 1;
}
