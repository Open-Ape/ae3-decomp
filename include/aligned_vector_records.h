#ifndef AE3_ALIGNED_VECTOR_RECORDS_H
#define AE3_ALIGNED_VECTOR_RECORDS_H

// These records share a 32-byte member copied in two quadword transfers.
struct AlignedRecordHead {
    float lanes[8];
} __attribute__((aligned(16)));

typedef unsigned AlignedRecordQuadword __attribute__((mode(TI)));

struct AlignedRecordOneWord {
    AlignedRecordHead head;
    unsigned word;
    AlignedRecordOneWord() {}
    AlignedRecordOneWord(const AlignedRecordOneWord& src) : head(src.head), word(src.word) {}
};

struct AlignedRecordTwoWords {
    AlignedRecordHead head;
    unsigned first, second;
    AlignedRecordTwoWords() {}
    AlignedRecordTwoWords(const AlignedRecordTwoWords& src)
        : head(src.head), first(src.first), second(src.second) {}
};

struct AlignedRecordWithTail {
    AlignedRecordHead head;
    unsigned first, second, third;
    AlignedRecordQuadword tail;
    AlignedRecordWithTail() {}
    AlignedRecordWithTail(const AlignedRecordWithTail& src)
        : head(src.head), first(src.first), second(src.second), third(src.third), tail(src.tail) {}
};

struct Record004EF428 : AlignedRecordOneWord {};
struct Record00514CC8 : AlignedRecordWithTail {};
struct Record00514D28 : AlignedRecordWithTail {};
struct Record00514D88 : AlignedRecordOneWord {};
struct Record00514DF4 : AlignedRecordTwoWords {};
struct Record00517168 : AlignedRecordTwoWords {};

#endif
