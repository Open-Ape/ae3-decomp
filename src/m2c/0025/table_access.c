typedef struct {
    int pad[8];
    union {
        int bits;
        struct { unsigned char pad, byte; unsigned short half; } parts;
    } sub;
    int word;
    int pad28[3];
    int word34;
} Data;
typedef struct { int pad; Data *data; } Entry;
typedef struct { int pad[5]; Entry **entries; } Table;

int func_00253474(Table **table, unsigned i) {
    return (*table)->entries[i]->data->word;
}

int func_0025F230(Table **table, unsigned i) {
    return (*table)->entries[i]->data->word;
}

Data *func_0025F250(Table **table, unsigned i) {
    return (*table)->entries[i]->data;
}

Data *func_0025F26C(Table **table, unsigned i) {
    return (*table)->entries[i]->data;
}

int func_0025341C(Table **table, unsigned i) {
    return (*table)->entries[i]->data->sub.bits;
}

int func_0025F2E0(Table **table, unsigned i) {
    return (*table)->entries[i]->data->sub.parts.byte;
}

int func_0025F300(Table **table, unsigned i) {
    return (*table)->entries[i]->data->sub.parts.half;
}

int func_0025F4A8(Table **table, unsigned i) {
    return (*table)->entries[i]->data->word34;
}
