struct Alloc { char pad; } __attribute__((aligned(16)));
struct Rep { int length; int capacity; int refcount; };
struct String { char *p; } __attribute__((aligned(16)));
extern "C" {
void string_constructWithConstCharRange(String *s, void *a, void *b, Alloc *al);
void string_Rep_M_dispose(Rep *r, Alloc *a);
void allocator_destruct_Char(Alloc *a);
void allocator_destruct_base_Char(String *s);
int string_M_replace_safe_iteratorRange(void *a0, void *a1, void *a2, char *begin, char *end);
}
static inline void destroy(String *s, Alloc *a)
{
    string_Rep_M_dispose((Rep *)s->p - 1, a);
    allocator_destruct_Char(a);
    allocator_destruct_base_Char(s);
}

/* Copies a read-only character range into a temporary string before replacement so the source may overlap the
 * destination. */
extern "C" int string_M_replace_constCharRange(void *a0, void *a1, void *a2, void *a3, void *t0)
{
    String s;
    Alloc a;
    string_constructWithConstCharRange(&s, a3, t0, &a);
    int r = string_M_replace_safe_iteratorRange(a0, a1, a2, s.p, s.p + ((Rep *)s.p - 1)->length);
    destroy(&s, &a);
    return r;
}
