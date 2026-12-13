typedef struct { void *data; int list[1]; } Entry;
typedef struct { void *vtable; void *value; } Visitor;
extern char D_006AF640[], D_006AF610[], D_006AF628[];
extern void func_00518A3C(Visitor *);
extern void func_00518A6C(Visitor *);
extern void func_0036D8C8(void *, Visitor *);
extern void func_0036D844(void *, Visitor *);
extern void func_004E3D9C(Visitor *);
extern void func_0036F178(void *);
extern void func_0036D5A8(void *);
extern void _ZdlPv(void *);

extern void func_00518DD8(void *);

#define DEFINE_RELEASE(name, destroy) \
void name(Entry **self) \
{ \
    Entry *entry = *self; \
    if (entry) { \
        Visitor visitor; \
        func_00518A3C(&visitor); \
        visitor.vtable = D_006AF640; \
        func_0036D8C8(entry->list, &visitor); \
        func_00518A6C(&visitor); \
        void *data = entry->data; \
        if (data) { \
            destroy(data); \
            _ZdlPv(data); \
        } \
        func_0036D5A8(entry->list); \
        _ZdlPv(entry); \
    } \
}

DEFINE_RELEASE(func_002722E4, func_0036F178)
DEFINE_RELEASE(func_00272378, func_00518DD8)

void func_0027242C(Entry **self, void *value)
{
    Visitor visitor;
    visitor.value = value;
    visitor.vtable = D_006AF610;
    func_0036D844((*self)->list, &visitor);
    visitor.vtable = D_006AF628;
    func_004E3D9C(&visitor);
}
