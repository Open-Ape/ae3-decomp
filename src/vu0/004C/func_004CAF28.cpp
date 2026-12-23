/* Builds the state of a text: empty names, empty lists, the default colors and timings. */
#include "text_panel.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the default point (0, 0, 0, 1). */
register Vec unit asm("vf0");

inline void *operator new(unsigned int, void *p) { return p; }

struct Alloc { Alloc() throw() {} ~Alloc() throw(); } __attribute__((aligned(16)));
extern "C" void func_00626C70(Alloc *) throw();
inline Alloc::~Alloc() throw() { func_00626C70(this); }

/* The shared empty string of the C++ library: length, capacity and reference count, then the text. */
struct Rep {
    s32 length, capacity, references;
    char *text() { return (char *)(this + 1); }
    char *grab() { ++references; return text(); }
};
extern "C" Rep D_00772900;
struct Holder {
    char *p;
    Holder(char *text, const Alloc &) : p(text) {}
};
struct String {
    Holder holder;
    String(const Alloc &a) : holder(D_00772900.grab(), a) {}
    String() : holder(D_00772900.grab(), Alloc()) {}
};

struct Tag { u8 pad[16]; } __attribute__((aligned(16)));

extern "C" {
extern const char D_006DBBA8[];
s32 func_003705AC();
/* matching device: the definition ignores the second argument, an empty object. */
void func_004CC304(HandleList *, const Tag *);
/* matching device: the definition is empty and takes no argument. */
void func_004CC2FC(Tag *);
/* matching device: the definition returns its first argument, unused here. */
void func_004CA8B0(TextStyle *, const TextStyle *);
void func_001E3F04(TextStyle *);
/* matching device: the definition is empty and takes no argument. */
void func_001E3A4C(TextStyle *);
void Octaword_fromText(TextName *, const char *);
/* matching device: the definition ignores the second argument, an empty object. */
void func_004CC5B4(void **, const Tag *);
void func_004CC5F4(void **);
}

extern "C" void func_004CAF28(TextPanel *self, TextLabel *label, const TextStyle *style)
{
    /* matching device: store the label as a number. With the store of a pointer the compiler takes other registers. */
    *(s32 *)&self->label = (s32)label;
    TextStyle *own = &self->style;
    new (&self->fileName) String;
#ifdef VERSION_SCPS_15096
    new (&self->key) String;
#else
    void **widths;
    {
        Alloc alloc;
        new (&self->key) String(alloc);
        /* matching device: finish the string before the address of the widths is taken. */
        asm("" : "+r"(self) : "m"(self->key));
        widths = &self->widths;
    }
#endif
    self->document = func_003705AC();
    self->part = 0;
    self->state = 0;
    self->letter = 0;
    self->stays = 0;
    self->instant = 0;
    self->quiet = 0;
    self->fadesIn = 1;
    self->yellow = 0;
    self->colored = 1;
    self->readingCount = 0;
    self->readingLetter = 0;
    *(Vec *)&self->wordStart = unit;
    *(Vec *)&self->wordEnd = unit;
    self->wordMiddle = 0;
    Tag tag[4];
    func_004CC304(&self->reading, tag);
    func_004CC2FC(tag);
    self->command = 0;
    self->commands.first = 0;
    self->commands.last = 0;
    self->commands.limit = 0;
    self->texts.first = 0;
    self->texts.last = 0;
    self->texts.limit = 0;
    self->text = 0;
    self->readings.first = 0;
    self->readings.last = 0;
    self->readings.limit = 0;
    self->nextReading = 0;
#ifndef VERSION_SCPS_15096
    self->letters.first = 0;
    self->letters.last = 0;
    self->letters.limit = 0;
#endif
    self->line.first = 0;
    self->line.last = 0;
    self->line.limit = 0;
    self->given = 0;
    self->plain = 0;
    self->entrance = 0;
    self->entry = 0;
    self->entryCommands = 0;
    self->partCount = 0;
    self->ownCommands.first = 0;
    self->ownCommands.last = 0;
    self->ownCommands.limit = 0;
    self->opacity = 1.0f;
    self->ended = 0;
    self->field0E8 = 300;
    self->style.file = 0;
    func_004CA8B0(own, style);
    func_001E3F04(own);
    func_001E3A4C(own);
    self->tints.first = 0;
    self->tints.last = 0;
    self->tints.limit = 0;
    self->shades.first = 0;
    self->shades.last = 0;
    self->shades.limit = 0;
    self->nextPage = 0;
    self->nextPageTime = 0;
    *(Vec *)&self->box = unit;
    Octaword_fromText(&self->listener, D_006DBBA8);
    self->showsNextPage = 1;
    self->canHurry = 0;
    self->hurries = 0;
    self->field234 = 0;
    self->canSkip = 0;
    self->followsVoice = 0;
    self->effect = 2;
    self->nextPageFrame = -1;
    self->frame = 0;
    self->column = 0;
    self->goesOn = 0;
    self->ignoresButtons = 0;
    self->page.first = 0;
    self->page.last = 0;
    self->page.limit = 0;
    self->moved = 0;
    self->lastLetter = 0;
    self->placeSumX = 0;
    self->placeSumY = 0;
    self->canMove = 0;
    self->settleFrame = 20;
    self->letterDelay = 0;
    self->stepsPerFrame = 255;
#ifndef VERSION_SCPS_15096
    Tag last;
    func_004CC5B4(widths, &last);
    self->widthCount = 0;
    func_004CC5F4(widths);
    self->placeFrame = 0;
    self->resetsColor = 0;
    self->tintFrame = 0;
#endif
    self->look = -1;
    /* matching device: store the vector after the scalar fields. */
    asm("" : : "m"(self->look));
    *(Vec *)&self->place = unit;
}
