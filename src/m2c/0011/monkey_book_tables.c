#include "common.h"

extern char D_006C51C0[], D_006C51D0[], D_006C51E0[], D_006C5208[];
extern char D_006C5210[], D_006C5220[], D_006C5240[];
extern void *D_0064968C;
extern void *fileReader(void);
extern int FileReader_getDefaultAllocator(void *);
extern int FileReader_load(void *, char *, int, int);
extern void FileList_construct(void *);
extern void FileReader_listDirectory(void *, void *, char *, char *);
extern void *FileList_findData(void *, char *);
extern s32 FileList_findSize(void *, char *);
extern void text_addFile(void *, int, char *, int);
extern void *operator_new(int);
extern void MonkeyDB_construct(void *, void *, int, int);
extern void FileList_destruct(void *);

static inline void load_book(u8 *flags) {
    void *manager, *data, *db;
    int size;
    u8 files[16];
    flags[0] = 0;
    flags[1] = 0;
    flags[2] = 0;
    flags[3] = 0;
    manager = fileReader();
    FileReader_load(manager, D_006C51E0, FileReader_getDefaultAllocator(manager), 0);
    FileList_construct(files);
    FileReader_listDirectory(manager, files, D_006C51D0, D_006C5208);
    void *text = FileList_findData(files, D_006C51C0);
    int length = FileList_findSize(files, D_006C51C0);
    text_addFile(text, length, D_006C51C0, 2);
    FileReader_load(manager, D_006C5220, FileReader_getDefaultAllocator(manager), 0);
    FileReader_listDirectory(manager, files, D_006C51D0, D_006C5240);
    data = FileList_findData(files, D_006C5210);
    size = FileList_findSize(files, D_006C5210);
    db = operator_new(8);
    MonkeyDB_construct(db, data, size, 2);
    D_0064968C = db;
    FileList_destruct(files);
}

/* Constructor copy for derived classes: loads the texts and the table about the monkeys. */
void CinemaFiles_construct_base(u8 *flags) { load_book(flags); }
/* Loads the texts and the table about all monkeys (/etc/monkeybook) when the film mode starts; the pictures of the
 * screens are loaded later. */
void CinemaFiles_construct(u8 *flags) { load_book(flags); }
