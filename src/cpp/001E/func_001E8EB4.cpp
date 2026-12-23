#include "text_panel.h"

extern "C" {
extern s32 D_0063F91C;
extern char D_006DBA60[];
extern char D_006DBAC0[];
extern char D_006DB830[];
extern char D_006DBAD8[];
s32 func_001EEE34(void) throw();
s32 func_003704E8(s32) throw();
s32 func_001EF82C(s32, const char *) throw();
void func_00370560(s32, const char *) throw();
s32 sprintf(char *, const char *, ...) throw();
void *func_0041B800(unsigned int) throw();
s32 func_001EF4CC(s32, void *) throw();
void func_001E4D54(s32, const u16 *) throw();
void func_001EF708(s32, const char *) throw();
}

extern "C" void func_001E3B9C(TextStyle *, const TextName *) throw();

struct Label : TextLabel {
    static void *operator new(unsigned int n) { return func_0041B800(n); }
};
extern "C" void func_001E438C(Label *, const char *, const char *, TextStyle *) throw();

/* The part of the list of texts for one file: "RichDocument", then "DynamicData", then the name. */
static inline s32 textsOf(const char *name)
{
    s32 documents = func_001EF82C(func_003704E8(func_001EEE34()), D_006DBA60);
    s32 texts = func_001EF82C(func_003704E8(documents), D_006DBAC0);
    return func_001EF82C(func_003704E8(texts), name);
}

/* Makes a label for a text that is given with 16 bits for a letter. "name" is the name of the group it goes into. */
extern "C" s32 func_001E8EB4(const char *name, const u16 *text)
{
    s32 node = textsOf(name);
    func_00370560(node, D_006DB830);
    char buf[64];
    sprintf(buf, D_006DBAD8, D_0063F91C++);
    TextStyle d;
    TextName z;
    z.lo = 0;
    z.hi = 0;
    func_001E3B9C(&d, &z);
    d.source = 4;
    Label *o = new Label;
    func_001E438C(o, name, buf, &d);
    s32 r = func_001EF4CC(func_003704E8(node), o);
    func_001E4D54(func_003704E8(r), text);
    func_001EF708(func_003704E8(r), buf);
    return r;
}
