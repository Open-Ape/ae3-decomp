#include "common.h"

namespace {
/* Inferred from the string header, allocator calls and two-byte text buffer. */
struct Rep { u32 length, capacity; s32 refs; };
/* matching device: preserve the three local stack slots for tag, allocator and buffer. */
struct Alloc { u8 pad[16]; };
struct String;
struct Buffer;
struct Command { s32 kind, value; };
struct Entry {
#ifdef VERSION_SCPS_15096
    u8 pad[16]; /* the color at 0x8 has 64 bits in the older class */
#else
    u8 pad[12];
#endif
    s32 value;
    u32 word;
};
struct Object { u8 pad[0x18]; u8 *state; };

extern "C" {
extern Rep D_00772900;
extern const char D_0072BFB4, D_006DB8D8[], D_006DB8E8[];
void func_00626D48(Rep *, const Alloc &) throw();
void func_00626C70(Alloc *) throw();
void func_00626C68(String *) throw();
void func_00627A78(String *, char *, char *, u32, char) throw();
void func_00626D78(String *, u32, u32, u32) throw();
void func_004C5EC0(Buffer *, u16 *, const u16 &) throw();
void func_004CBDDC(u16 *, u32) throw();
void *func_003704E8(s32) throw();
u32 *func_001E7C60(void *, const char *, u32) throw();
Command *func_001E7CD8(void *, u32 *) throw();
const char *func_001E7CF4(void *, Command *) throw();
u32 strlen(const char *) throw();
u16 *func_001E1FA4(s32, const char *) throw();
void func_001F12B0(const char *, s32, u16 *, s32) throw();
void func_001E2194(u16 *, const char *) throw();
void func_001E5068(u8 *, const String &) throw();
void func_001E4DEC(u8 *, Buffer *) throw();
void func_001E4F50(u8 *, Buffer *) throw();
#ifdef VERSION_SCPS_15096
u32 func_001DFE0C(s32) throw();
void func_001F04BC(Entry *, u64) throw();
#else
void func_001E689C(Object *) throw();
void func_001E59AC(Object *, s32) throw();
#endif
void *_Znwj(u32) throw();
void func_001F0430(Entry *, s32) throw();
void func_004CBD84(u8 *, Entry *const &) throw();
void *memmove(void *, const void *, u32) throw();
}

struct String {
    char *data;
    u8 pad[12];
    void init(Alloc &a) {
        ++D_00772900.refs;
        data = (char *)(&D_00772900 + 1);
        func_00626C70(&a);
    }
    void dispose(Alloc &a) {
        func_00626D48(rep(), a);
        func_00626C70(&a);
        func_00626C68(this);
    }
    Rep *rep() const { return (Rep *)data - 1; }
    void clear() { func_00626D78(this, 0, rep()->length, 0); }
    void append(char c) {
        char *end = data + rep()->length;
        func_00627A78(this, end, end, 1, c);
    }
};

struct Buffer {
    u16 *begin, *end, *limit;
    u8 pad[20];
    void init() { begin = 0; end = 0; limit = 0; }
    void dispose() { func_004CBDDC(begin, limit - begin); }
    u32 size() const { return end - begin; }
    void clear() {
        u16 *first = begin;
        u16 *last = end;
        memmove(first, last, 0);
        s32 count = last - first;
        /* matching device: retain the conversion to an element count before adjusting the end. */
        asm("" : "+r"(count));
        end -= count;
    }
    void append(const u16 &ch) {
        if (end != limit) {
            if (end)
                *end = ch;
            ++end;
        } else {
            func_004C5EC0(this, end, ch);
        }
    }
};

inline bool opening(u16 c) { return c == '{' || c == 0xFF5B; }
inline bool closing(u16 c) { return c == '}' || c == 0xFF5D; }
inline bool separator(u16 c) { return c == '|' || c == 0xFF5C; }
inline void *lookup(Object *self) { return func_003704E8(*(s32 *)(self->state + 0x148)); }
inline void queue(Object *self, Entry *const &cmd) {
#ifdef VERSION_SCPS_15096
    func_004CBD84(self->state + 0xC4, cmd);
#else
    func_004CBD84(self->state + 0xD0, cmd);
#endif
    func_004CBD84(self->state + 0x74, cmd);
}
#ifdef VERSION_SCPS_15096
inline u32 swapRedBlue(u32 color) {
    return (color & 0xFF00FF00) | (((color & 0xFF) << 16) + ((color >> 16) & 0xFF));
}
#endif
inline Entry *create(s32 type) {
    Entry *cmd = (Entry *)_Znwj(sizeof(Entry));
    func_001F0430(cmd, type);
    return cmd;
}
}

extern "C" void func_001E53D8(Object *self, u32 index)
{
    u32 i;
    String *str = (String *)(self->state + 8);
    char *data = str->data;
    u8 term = D_0072BFB4;
    /* matching device: tie the counter initialization to the terminator load.
       The EE zero register always reads as zero. */
    register u32 zero asm("$0");
    asm("" : "=r"(zero) : "r"(term));
    i = zero;
    data[((Rep *)data - 1)->length] = term;
    const char *name = str->data;
    u32 *count = func_001E7C60(lookup(self), name, index);
    Command *cmd = func_001E7CD8(lookup(self), count);
    if (!*count)
        return;
    do {
        switch (cmd->kind) {
        case 1: {
            const char *source = func_001E7CF4(lookup(self), cmd);
            s32 len = strlen(source);
            u16 *text = func_001E1FA4(len * 3, D_006DB8D8);
            func_001F12B0(source, len, text, len * 3);
            {
                String tag;
                Alloc alloc;
                Buffer buf;
                tag.init(alloc);
                buf.init();
                s32 inTag = 0, inGroup = 0, divided = 0;
                for (u16 *p = text; *p; ++p) {
                    if (*p == '>') {
                        inTag = 0;
                        func_001E5068(self->state, tag);
                        tag.clear();
                    } else if (closing(*p)) {
                        inGroup = 0;
                        func_001E4F50(self->state, &buf);
                        buf.clear();
                    }
                    if (inTag) {
                        if (*p < 128)
                            tag.append((char)*p);
                    } else if (*p != '>' && *p != '<' && !opening(*p) && !closing(*p)) {
                        s32 store = 1;
                        if (inGroup && !divided && separator(*p)) {
                            divided = 1;
                            store = 0;
                            if (buf.size()) {
                                --*(s32 *)(self->state + 0x30);
                                func_001E4DEC(self->state, &buf);
                                buf.clear();
                            }
                        }
                        if (store)
                            buf.append(*p);
                    }
                    if (*p == '<') {
                        inTag = 1;
                        if (buf.size())
                            func_001E4DEC(self->state, &buf);
                    } else if (opening(*p)) {
                        inGroup = 1;
                        divided = 0;
                        if (buf.size())
                            func_001E4DEC(self->state, &buf);
                        ++*(s32 *)(self->state + 0x30);
                    }
                }
                if (buf.size())
                    func_001E4DEC(self->state, &buf);
                buf.dispose();
                /* matching device: keep the allocator address and count live across cleanup. */
                asm("" : : "r"(&alloc), "r"(count));
                tag.dispose(alloc);
            }
            func_001E2194(text, D_006DB8E8);
#ifndef VERSION_SCPS_15096
            if (self->state[0x2A0])
                func_001E689C(self);
#endif
            break;
        }
        case 5: {
            Entry *entry = create(5);
            entry->value = cmd->value;
            queue(self, entry);
            break;
        }
        case 2: {
            Entry *entry = create(2);
            queue(self, entry);
            break;
        }
        case 3: {
            Entry *entry = create(3);
            queue(self, entry);
            break;
        }
#ifdef VERSION_SCPS_15096
        /* US and PAL have this case in a function of its own, func_001E59AC. */
        case 4: {
            Entry *entry = create(4);
            if (cmd->value == 0)
                self->state[0x25] = 0;
            else
                self->state[0x25] = 1;
            cmd->value = func_001DFE0C(cmd->value);
            func_001F04BC(entry, swapRedBlue(cmd->value) | 0x80000000);
            queue(self, entry);
            break;
        }
#else
        case 4:
            func_001E59AC(self, cmd->value);
            break;
#endif
        }
        ++cmd;
    } while (++i < *count);
}
