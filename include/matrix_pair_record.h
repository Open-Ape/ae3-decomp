#ifndef AE3_MATRIX_PAIR_RECORD_H
#define AE3_MATRIX_PAIR_RECORD_H

extern "C" void Matrix_construct(void*);

struct AlignedRecordPayload {
    float matrices[2][16];
} __attribute__((aligned(16)));

struct Record0051B7FC {
    void* target;
    bool firstFlag, secondFlag;
    AlignedRecordPayload payload;

    explicit Record0051B7FC(void* target) : target(target), firstFlag(false), secondFlag(false)
    {
        Matrix_construct(payload.matrices[0]);
        Matrix_construct(payload.matrices[1]);
    }

    Record0051B7FC(const Record0051B7FC& src)
        : target(src.target), firstFlag(src.firstFlag), secondFlag(src.secondFlag), payload(src.payload) {}
};

#endif
