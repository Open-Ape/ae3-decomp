struct Record {
    unsigned char prefix[0x28];
    unsigned int value;
    unsigned char suffix[0x44];
};

struct RecordList {
    struct Record *records;
    struct RecordList *next;
    int count;
    unsigned int generation;
};

void func_0021AFB8(struct RecordList *list)
{
    int i;

    if (list->next) {
        func_0021AFB8(list->next);
        return;
    }
    if (++list->generation == 0) {
        for (i = 0; i < list->count; ++i)
            list->records[i].value = 0;
    }
}
