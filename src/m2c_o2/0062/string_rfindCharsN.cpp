#include "common.h"

/* std::string::rfind(const char *s, size_type pos, size_type n) const (libstdc++, -O2) */

struct Rep { u32 len; u32 cap; s32 ref; };

extern "C" s32 memcmp(const void *, const void *, u32);

struct String {
    char *p;
    char *data() const { return p; }
    u32 size() const { return ((Rep *)p)[-1].len; }
};

template <typename T>
static inline const T &min(const T &a, const T &b) {
    if (b < a) return b;
    return a;
}

static inline s32 compare(const char *a, const char *b, u32 n) { return memcmp(a, b, n); }

/* Returns the last position at or before the supplied limit where the counted character sequence starts, or npos if
 * absent. */
extern "C" u32 string_rfindCharsN(const String *self, const char *s, u32 pos, u32 n) {
    u32 size = self->size();
    if (n <= size) {
        pos = min(size - n, pos);
        const char *data = self->data();
        do {
            if (compare(data + pos, s, n) == 0) {
                return pos;
            }
        } while (pos-- > 0);
    }
    return (u32)-1;
}
