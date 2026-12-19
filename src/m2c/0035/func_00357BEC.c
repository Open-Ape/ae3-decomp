/* Builds a string from D_00713820, passes it to func_00357B80 and sets state 2 on success. */
typedef struct Alloc { char pad; } __attribute__((aligned(16))) Alloc;
typedef struct Rep { int length; int capacity; int refcount; } Rep;
typedef struct String { char *p; } __attribute__((aligned(16))) String;
extern const char D_00713820[];
void func_001E1F5C(char *buf, int size);
void func_00627128(String *s, const char *str, Alloc *a);
void func_00626D48(Rep *r, Alloc *a);
void func_00626C70(Alloc *a);
void func_00626C68(String *s);
int func_00357B80(void *self, String *s, char *buf);

static inline void destroy(String *s, Alloc *a)
{
    func_00626D48((Rep *)s->p - 1, a);
    func_00626C70(a);
    func_00626C68(s);
}

void func_00357BEC(int *self)
{
    char buf[256];
    String s;
    Alloc a;
    func_001E1F5C(buf, 256);
    func_00627128(&s, D_00713820, &a);
    if (func_00357B80(self, &s, buf) < 0) {
        destroy(&s, &a);
        return;
    }
    self[3] = 2;
    destroy(&s, &a);
}
