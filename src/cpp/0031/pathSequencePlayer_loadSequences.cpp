#include "common.h"

struct Iter;
extern "C" {
void *fileReader(void) throw();
void FileList_construct(Iter *it) throw();
s32 FileReader_listDirectory(void *mgr, Iter *it, const char *name, const char *pat) throw();
void FileList_destruct(Iter *it) throw();
void *FileList_findData(Iter *it, const char *name) throw();
s32 FileList_findSize(Iter *it, const char *name) throw();
extern char D_007080B0[];
extern char D_007080C0[];
extern char D_007080C8[];
}

/* handle to a matching file entry (one pointer to its implementation) */
struct Iter {
    void *impl;
    Iter() { FileList_construct(this); }
    ~Iter() { FileList_destruct(this); }
    void *data(const char *n) { return FileList_findData(this, n); }
    s32 size(const char *n) { return FileList_findSize(this, n); }
};

struct XmlParser {
    XmlParser() throw();
    virtual void key();
    virtual ~XmlParser() throw();
    s32 f4;
};
struct PathSequenceReader : XmlParser {
    PathSequenceReader() throw();
    virtual void key();
    virtual ~PathSequenceReader() throw();
    s32 f8[10];
    s32 f30[3];
    s32 f3C[3];
    s32 f48[3];
};

extern "C" s32 XmlReader_parse(XmlParser *self, void *buf, s32 size, s32 mode) throw();

/* Reads all motion sequences of the monkeys from the startup file monkey_pathseq when the game loads its static data. */
extern "C" void pathSequencePlayer_loadSequences(void)
{
    const char *n = D_007080B0;
    void *mgr = fileReader();
    Iter it;
    FileReader_listDirectory(mgr, &it, D_007080C8, D_007080C0);
    void *buf = it.data(n);
    PathSequenceReader obj;
    XmlReader_parse(&obj, buf, it.size(n), 1);
}
