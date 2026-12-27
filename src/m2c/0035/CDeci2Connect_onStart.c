/* Builds a string from D_00713820, passes it to CDeci2Connect_returnStartSuccess and sets state 2 on success. */
typedef struct Alloc { char pad; } __attribute__((aligned(16))) Alloc;
typedef struct Rep { int length; int capacity; int refcount; } Rep;
typedef struct String { char *p; } __attribute__((aligned(16))) String;
extern const char D_00713820[];
void clearBytes(char *buf, int size);
void string_constructWithCString(String *s, const char *str, Alloc *a);
void string_Rep_M_dispose(Rep *r, Alloc *a);
void allocator_destruct_Char(Alloc *a);
void allocator_destruct_base_Char(String *s);
int CDeci2Connect_returnStartSuccess(void *self, String *s, char *buf);

static inline void destroy(String *s, Alloc *a)
{
    string_Rep_M_dispose((Rep *)s->p - 1, a);
    allocator_destruct_Char(a);
    allocator_destruct_base_Char(s);
}

void CDeci2Connect_onStart(int *self)
{
    char buf[256];
    String s;
    Alloc a;
    clearBytes(buf, 256);
    string_constructWithCString(&s, D_00713820, &a);
    if (CDeci2Connect_returnStartSuccess(self, &s, buf) < 0) {
        destroy(&s, &a);
        return;
    }
    self[3] = 2;
    destroy(&s, &a);
}
