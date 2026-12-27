#include "common.h"

struct Iter;
struct Blk {
    u128 a;
    u128 b;
};
extern "C" {
void *fileReader(void) throw();
void FileList_construct(Iter *it) throw();
void FileList_destruct(Iter *it) throw();
s32 FileReader_listDirectory(void *mgr, Iter *it, const char *name, void *pat) throw();
s32 FileList_findData(Iter *it, Blk *b) throw();
s32 FileList_findSize(Iter *it, Blk *b) throw();
s32 text_addFile(s32 a, s32 b, Blk *blk, s32 n) throw();
extern char D_006DBD30[];
extern u8 D_006DBC10[];
}

struct Iter {
    u8 pad[0x10];
    Iter() { FileList_construct(this); }
    ~Iter() { FileList_destruct(this); }
};

/* Makes the texts of the radio talks in the minigame Mesal Gear Solid available. */
extern "C" void textFiles_addMgsCodec(Blk *src)
{
    Blk blk = *src;
    void *mgr = fileReader();
    Iter it;
    FileReader_listDirectory(mgr, &it, D_006DBD30, D_006DBC10);
    FileList_findData(&it, &blk);
    s32 a = FileList_findData(&it, &blk);
    text_addFile(a, FileList_findSize(&it, &blk), &blk, 2);
}
