typedef unsigned int Ptr;
typedef unsigned long long Word;
typedef long long Sword;

union Unaligned {
    void *ptr;
    unsigned u2 __attribute__((mode(HI)));
    unsigned u4 __attribute__((mode(SI)));
    unsigned u8 __attribute__((mode(DI)));
    signed s2 __attribute__((mode(HI)));
    signed s4 __attribute__((mode(SI)));
    signed s8 __attribute__((mode(DI)));
} __attribute__((__packed__));

const unsigned char *read_uleb128_00426EA0(const unsigned char *p, Word *val);
const unsigned char *read_sleb128_00426ED8(const unsigned char *p, Sword *val);
void func_00428B28(void) __attribute__((noreturn));

const unsigned char *read_encoded_value_with_base_00426F30(unsigned char encoding, Ptr base, const unsigned char *p, Ptr *val)
{
    const union Unaligned *u = (const union Unaligned *)p;
    Ptr result;

    if (encoding == 0x50) {
        Ptr a = (Ptr)p;
        a = (a + sizeof(void *) - 1) & -sizeof(void *);
        result = *(Ptr *)a;
        p = (const unsigned char *)(a + sizeof(void *));
    } else {
        switch (encoding & 0x0f) {
        case 0x00:
            result = (Ptr)u->ptr;
            p += sizeof(void *);
            break;
        case 0x01: {
            Word tmp;
            p = read_uleb128_00426EA0(p, &tmp);
            result = (Ptr)tmp;
            break;
        }
        case 0x09: {
            Sword tmp;
            p = read_sleb128_00426ED8(p, &tmp);
            result = (Ptr)tmp;
            break;
        }
        case 0x02:
            result = u->u2;
            p += 2;
            break;
        case 0x03:
            result = u->u4;
            p += 4;
            break;
        case 0x04:
            result = u->u8;
            p += 8;
            break;
        case 0x0a:
            result = u->s2;
            p += 2;
            break;
        case 0x0b:
            result = u->s4;
            p += 4;
            break;
        case 0x0c:
            result = u->s8;
            p += 8;
            break;
        default:
            func_00428B28();
        }

        if (result != 0) {
            result += ((encoding & 0x70) == 0x10 ? (Ptr)u : base);
            if (encoding & 0x80)
                result = *(Ptr *)result;
        }
    }

    *val = result;
    return p;
}

struct Object {
    void *pc_begin;
    void *tbase;
    void *dbase;
    void *single;
    union {
        struct {
            unsigned long sorted : 1;
            unsigned long from_array : 1;
            unsigned long mixed_encoding : 1;
            unsigned long encoding : 8;
            unsigned long count : 21;
        } b;
        unsigned int i;
    } s;
    struct Object *next;
};

int DIntr(void);
int EIntr(void);
extern int D_00769784;
extern struct Object *D_00769788;

static inline int mutex_lock(int *m)
{
    *m = DIntr();
    return 0;
}

static inline int mutex_unlock(int *m)
{
    if (*m)
        EIntr();
    return 0;
}

void __register_frame_info_bases(void *begin, struct Object *ob, void *tbase, void *dbase)
{
    if (*(unsigned int *)begin == 0)
        return;

    ob->pc_begin = (void *)-1;
    ob->tbase = tbase;
    ob->dbase = dbase;
    ob->single = begin;
    ob->s.i = 0;
    ob->s.b.encoding = 0xff;

    mutex_lock(&D_00769784);
    ob->next = D_00769788;
    D_00769788 = ob;
    mutex_unlock(&D_00769784);
}
