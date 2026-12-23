/* DWARF2 location-expression interpreter (libgcc unwind-dw2.c, execute_stack_op): runs the expression
   op_ptr..op_end on a 64-entry stack seeded with initial and returns the value left on top. */
typedef unsigned int _Unwind_Word __attribute__((__mode__(__word__)));
typedef signed int _Unwind_Sword __attribute__((__mode__(__word__)));
typedef unsigned int _Unwind_Ptr __attribute__((__mode__(__pointer__)));

struct _Unwind_Context {
    void *reg[1];
};

union unaligned {
    void *p;
    unsigned u2 __attribute__((mode(HI)));
    unsigned u4 __attribute__((mode(SI)));
    unsigned u8 __attribute__((mode(DI)));
    signed s2 __attribute__((mode(HI)));
    signed s4 __attribute__((mode(SI)));
    signed s8 __attribute__((mode(DI)));
} __attribute__((packed));

static inline void *read_pointer(const void *p)
{
    const union unaligned *up = p;
    return up->p;
}
static inline int read_1u(const void *p) { return *(const unsigned char *)p; }
static inline int read_1s(const void *p) { return *(const signed char *)p; }
static inline int read_2u(const void *p) { const union unaligned *up = p; return up->u2; }
static inline int read_2s(const void *p) { const union unaligned *up = p; return up->s2; }
static inline unsigned int read_4u(const void *p) { const union unaligned *up = p; return up->u4; }
static inline int read_4s(const void *p) { const union unaligned *up = p; return up->s4; }
static inline unsigned long long read_8u(const void *p) { const union unaligned *up = p; return up->u8; }
static inline long long read_8s(const void *p) { const union unaligned *up = p; return up->s8; }

extern const unsigned char *read_uleb128_00424628(const unsigned char *p, _Unwind_Word *val);
extern const unsigned char *read_sleb128_00424660(const unsigned char *p, _Unwind_Sword *val);
extern void func_00428B28(void) __attribute__((noreturn));
#define abort func_00428B28

static inline _Unwind_Word _Unwind_GetGR(struct _Unwind_Context *context, int index)
{
    return *(_Unwind_Word *)context->reg[index];
}

_Unwind_Word execute_stack_op(const unsigned char *op_ptr, const unsigned char *op_end,
                           struct _Unwind_Context *context, _Unwind_Word initial)
{
    _Unwind_Word stack[64];
    int stack_elt;

    stack[0] = initial;
    stack_elt = 1;

    while (op_ptr < op_end) {
        unsigned int op = *op_ptr++;
        _Unwind_Word result, reg, utmp;
        _Unwind_Sword offset, stmp;

        switch (op) {
        case 0x30: case 0x31: case 0x32: case 0x33: case 0x34: case 0x35: case 0x36: case 0x37:
        case 0x38: case 0x39: case 0x3a: case 0x3b: case 0x3c: case 0x3d: case 0x3e: case 0x3f:
        case 0x40: case 0x41: case 0x42: case 0x43: case 0x44: case 0x45: case 0x46: case 0x47:
        case 0x48: case 0x49: case 0x4a: case 0x4b: case 0x4c: case 0x4d: case 0x4e: case 0x4f:
            result = op - 0x30;
            break;

        case 0x03:
            result = (_Unwind_Word)(_Unwind_Ptr)read_pointer(op_ptr);
            op_ptr += sizeof(void *);
            break;

        case 0x08:
            result = read_1u(op_ptr);
            op_ptr += 1;
            break;
        case 0x09:
            result = read_1s(op_ptr);
            op_ptr += 1;
            break;
        case 0x0a:
            result = read_2u(op_ptr);
            op_ptr += 2;
            break;
        case 0x0b:
            result = read_2s(op_ptr);
            op_ptr += 2;
            break;
        case 0x0c:
            result = read_4u(op_ptr);
            op_ptr += 4;
            break;
        case 0x0d:
            result = read_4s(op_ptr);
            op_ptr += 4;
            break;
        case 0x0e:
            result = read_8u(op_ptr);
            op_ptr += 8;
            break;
        case 0x0f:
            result = read_8s(op_ptr);
            op_ptr += 8;
            break;
        case 0x10:
            op_ptr = read_uleb128_00424628(op_ptr, &result);
            break;
        case 0x11:
            op_ptr = read_sleb128_00424660(op_ptr, &stmp);
            result = stmp;
            break;

        case 0x50: case 0x51: case 0x52: case 0x53: case 0x54: case 0x55: case 0x56: case 0x57:
        case 0x58: case 0x59: case 0x5a: case 0x5b: case 0x5c: case 0x5d: case 0x5e: case 0x5f:
        case 0x60: case 0x61: case 0x62: case 0x63: case 0x64: case 0x65: case 0x66: case 0x67:
        case 0x68: case 0x69: case 0x6a: case 0x6b: case 0x6c: case 0x6d: case 0x6e: case 0x6f:
            result = _Unwind_GetGR(context, op - 0x50);
            break;
        case 0x90:
            op_ptr = read_uleb128_00424628(op_ptr, &reg);
            result = _Unwind_GetGR(context, reg);
            break;

        case 0x70: case 0x71: case 0x72: case 0x73: case 0x74: case 0x75: case 0x76: case 0x77:
        case 0x78: case 0x79: case 0x7a: case 0x7b: case 0x7c: case 0x7d: case 0x7e: case 0x7f:
        case 0x80: case 0x81: case 0x82: case 0x83: case 0x84: case 0x85: case 0x86: case 0x87:
        case 0x88: case 0x89: case 0x8a: case 0x8b: case 0x8c: case 0x8d: case 0x8e: case 0x8f:
            op_ptr = read_sleb128_00424660(op_ptr, &offset);
            result = _Unwind_GetGR(context, op - 0x70) + offset;
            break;
        case 0x92:
            op_ptr = read_uleb128_00424628(op_ptr, &reg);
            op_ptr = read_sleb128_00424660(op_ptr, &offset);
            result = _Unwind_GetGR(context, reg) + offset;
            break;

        case 0x12:
            if (stack_elt < 1)
                abort();
            result = stack[stack_elt - 1];
            break;

        case 0x13:
            if (--stack_elt < 0)
                abort();
            goto no_push;

        case 0x15:
            offset = *op_ptr++;
            if (offset >= stack_elt - 1)
                abort();
            result = stack[stack_elt - 1 - offset];
            break;

        case 0x14:
            if (stack_elt < 2)
                abort();
            result = stack[stack_elt - 2];
            break;

        case 0x17: {
            _Unwind_Word t1, t2, t3;

            if (stack_elt < 3)
                abort();
            t1 = stack[stack_elt - 1];
            t2 = stack[stack_elt - 2];
            t3 = stack[stack_elt - 3];
            stack[stack_elt - 1] = t2;
            stack[stack_elt - 2] = t3;
            stack[stack_elt - 3] = t1;
            goto no_push;
        }

        case 0x06:
        case 0x94:
        case 0x19:
        case 0x1f:
        case 0x20:
        case 0x23:
            if (--stack_elt < 0)
                abort();
            result = stack[stack_elt];

            switch (op) {
            case 0x06: {
                void *ptr = (void *)(_Unwind_Ptr)result;
                result = (_Unwind_Ptr)read_pointer(ptr);
            } break;

            case 0x94: {
                void *ptr = (void *)(_Unwind_Ptr)result;
                switch (*op_ptr++) {
                case 1:
                    result = read_1u(ptr);
                    break;
                case 2:
                    result = read_2u(ptr);
                    break;
                case 4:
                    result = read_4u(ptr);
                    break;
                case 8:
                    result = read_8u(ptr);
                    break;
                default:
                    abort();
                }
            } break;

            case 0x19:
                if ((_Unwind_Sword)result < 0)
                    result = -result;
                break;
            case 0x1f:
                result = -result;
                break;
            case 0x20:
                result = ~result;
                break;
            case 0x23:
                op_ptr = read_uleb128_00424628(op_ptr, &utmp);
                result += utmp;
                break;

            default:
                abort();
            }
            break;

        case 0x1a:
        case 0x1b:
        case 0x1c:
        case 0x1d:
        case 0x1e:
        case 0x21:
        case 0x22:
        case 0x29:
        case 0x2a:
        case 0x2b:
        case 0x2c:
        case 0x2d:
        case 0x2e: {
            _Unwind_Word first, second;
            if ((stack_elt -= 2) < 0)
                abort();
            second = stack[stack_elt];
            first = stack[stack_elt + 1];

            switch (op) {
            case 0x1a:
                result = second & first;
                break;
            case 0x1b:
                result = (_Unwind_Sword)second / (_Unwind_Sword)first;
                break;
            case 0x1c:
                result = second - first;
                break;
            case 0x1d:
                result = (_Unwind_Sword)second % (_Unwind_Sword)first;
                break;
            case 0x1e:
                result = second * first;
                break;
            case 0x21:
                result = second | first;
                break;
            case 0x22:
                result = second + first;
                break;
            case 0x24:
                result = second << first;
                break;
            case 0x25:
                result = second >> first;
                break;
            case 0x26:
                result = (_Unwind_Sword)second >> first;
                break;
            case 0x27:
                result = second ^ first;
                break;
            case 0x2c:
                result = (_Unwind_Sword)first <= (_Unwind_Sword)second;
                break;
            case 0x2a:
                result = (_Unwind_Sword)first >= (_Unwind_Sword)second;
                break;
            case 0x29:
                result = (_Unwind_Sword)first == (_Unwind_Sword)second;
                break;
            case 0x2d:
                result = (_Unwind_Sword)first < (_Unwind_Sword)second;
                break;
            case 0x2b:
                result = (_Unwind_Sword)first > (_Unwind_Sword)second;
                break;
            case 0x2e:
                result = (_Unwind_Sword)first != (_Unwind_Sword)second;
                break;

            default:
                abort();
            }
        } break;

        case 0x2f:
            offset = read_2s(op_ptr);
            op_ptr += 2;
            op_ptr += offset;
            goto no_push;

        case 0x28:
            if (--stack_elt < 0)
                abort();
            offset = read_2s(op_ptr);
            op_ptr += 2;
            if (stack[stack_elt] != 0)
                op_ptr += offset;
            goto no_push;

        case 0x96:
            goto no_push;

        default:
            abort();
        }

        if ((unsigned int)stack_elt >= sizeof(stack) / sizeof(*stack))
            abort();
        stack[++stack_elt] = result;
    no_push:;
    }

    if (--stack_elt < 0)
        abort();
    return stack[stack_elt];
}
