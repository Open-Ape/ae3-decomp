typedef unsigned int _Unwind_Ptr;
typedef unsigned int _Unwind_Internal_Ptr;
typedef unsigned long _Unwind_Word __attribute__((mode(DI)));
typedef long _Unwind_Sword __attribute__((mode(DI)));

extern const unsigned char *read_uleb128(const unsigned char *p, _Unwind_Word *val);
extern const unsigned char *read_sleb128(const unsigned char *p, _Unwind_Sword *val);
extern void abort(void) __attribute__((noreturn));

const unsigned char *
read_encoded_value_with_base(unsigned char encoding, _Unwind_Ptr base,
              const unsigned char *p, _Unwind_Ptr *val)
{
    union unaligned {
        void *ptr;
        unsigned u2 __attribute__((mode(HI)));
        unsigned u4 __attribute__((mode(SI)));
        unsigned u8 __attribute__((mode(DI)));
        signed s2 __attribute__((mode(HI)));
        signed s4 __attribute__((mode(SI)));
        signed s8 __attribute__((mode(DI)));
    } __attribute__((__packed__));

    union unaligned *u = (union unaligned *)p;
    _Unwind_Internal_Ptr result;

    if (encoding == 0x50) {
        _Unwind_Internal_Ptr a = (_Unwind_Internal_Ptr)p;
        a = (a + sizeof(void *) - 1) & -sizeof(void *);
        result = *(_Unwind_Internal_Ptr *)a;
        p = (const unsigned char *)(a + sizeof(void *));
    } else {
        switch (encoding & 0x0f) {
        case 0x00:
            result = (_Unwind_Internal_Ptr)u->ptr;
            p += sizeof(void *);
            break;
        case 0x01: {
            _Unwind_Word tmp;
            p = read_uleb128(p, &tmp);
            result = (_Unwind_Internal_Ptr)tmp;
        } break;
        case 0x09: {
            _Unwind_Sword tmp;
            p = read_sleb128(p, &tmp);
            result = (_Unwind_Internal_Ptr)tmp;
        } break;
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
        case 0x0A:
            result = u->s2;
            p += 2;
            break;
        case 0x0B:
            result = u->s4;
            p += 4;
            break;
        case 0x0C:
            result = u->s8;
            p += 8;
            break;
        default:
            abort();
        }

        if (result != 0) {
            result += ((encoding & 0x70) != 0x10 ? base : (_Unwind_Internal_Ptr)u);
            if (encoding & 0x80)
                result = *(_Unwind_Internal_Ptr *)result;
        }
    }

    *val = result;
    return p;
}
