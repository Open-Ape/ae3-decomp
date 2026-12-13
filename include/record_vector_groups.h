#ifndef AE3_RECORD_VECTOR_GROUPS_H
#define AE3_RECORD_VECTOR_GROUPS_H

#include <bits/c++config.h>
#define __USE_MALLOC 1
#include <vector>

struct Record004ED480 { unsigned words[11]; };
struct RecordGroup004ED504 {
    unsigned key;
    std::vector<Record004ED480> entries;
};

struct RecordSet004ECD08 {
    unsigned key;
    std::vector<RecordGroup004ED504> groups;
};

#endif
