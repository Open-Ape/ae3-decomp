#include "text_panel.h"

extern "C" {
extern s32 D_0063F918;
extern char D_006DBA60[];
extern char D_006DBAC0[];
extern char D_006DB830[];
extern char D_006DBAD0[];
s32 func_001EEE34(void) throw();
s32 func_003704E8(s32) throw();
s32 func_001EF82C(s32, const char *) throw();
void func_00370560(s32, const char *) throw();
s32 sprintf(char *, const char *, ...) throw();
void *func_0041B800(unsigned int) throw();
s32 func_001EF4CC(s32, void *) throw();
void func_001E4CF4(s32, s32) throw();
void func_001EF708(s32, const char *) throw();
}

extern "C" void func_001E3B9C(TextStyle *, const TextName *) throw();

struct Label : TextLabel {
    static void *operator new(unsigned int n) { return func_0041B800(n); }
};
extern "C" void func_001E438C(Label *, const char *, const char *, TextStyle *) throw();

extern "C" {
void func_001E3CE4(TextStyle *, const TextName *) throw();
s32 func_001E89B4(const char *, const char *, TextName *) throw();
s32 func_0037052C(s32) throw();
s32 func_001E85CC(const char *, const char *) throw();
s32 func_003705AC(void) throw();
u32 strlen(const char *) throw();
}

/* The part of the list of texts for one file: "RichDocument", then "DynamicData", then the name. */
static inline s32 textsOf(const char *name)
{
    s32 documents = func_001EF82C(func_003704E8(func_001EEE34()), D_006DBA60);
    s32 texts = func_001EF82C(func_003704E8(documents), D_006DBAC0);
    return func_001EF82C(func_003704E8(texts), name);
}

/* Makes a label for the text with a key in a text file. Without such a text the handle is an empty one: the code behind
   would make a label for a document, but func_001E85CC makes the same test as func_001E89B4. */
extern "C" s32 func_001E8BE8(const char *name, const char *key, TextName p)
{
    s32 r;
    if (strlen(key) == 0) {
        r = func_003705AC();
    } else {
        r = func_001E89B4(name, key, &p);
        if (!(u8)func_0037052C(r)) {
            if (!func_001E85CC(name, key)) {
                r = func_003705AC();
            } else {
            s32 node = textsOf(name);
            func_00370560(node, D_006DB830);
            TextStyle d;
            func_001E3B9C(&d, &p);
            func_001E3CE4(&d, &p);
            Label *o = new Label;
            func_001E438C(o, name, key, &d);
            r = func_001EF4CC(func_003704E8(node), o);
            func_001EF708(func_003704E8(r), key);
            }
        }
    }
    return r;
}
