#include "common.h"
#include "m2c_macros.h"

void _ZdaPv(void *);
void _ZdlPv(void *);
void func_0023AC04(void *);
void func_0023B554(void *);
void func_0023BE70(void *);
void func_0023BF4C(void *);
void func_0023D4F4(void *);
void func_0036EDE8(void *);

/* The sizes and counts are inferred from the reverse destruction order. */
/* matching device: disable sibling calls to keep the final call and epilogue separate. */
/* matching device: inline the shared cleanup in both entry points. */
static inline __attribute__((always_inline)) void releaseMembers(void *self)
{
    u8 *cursor;
    void **child;
    u8 *items;
    u8 *base;
    u8 *block;
    u8 *end;

    func_0023BE70(self);
    func_0023BF4C(self);
    func_0036EDE8(M2C_FIELD(self, void **, 0x60));
    func_0036EDE8(M2C_FIELD(self, void **, 0x68));
    func_0036EDE8(M2C_FIELD(self, void **, 0x70));

    items = M2C_FIELD(self, u8 **, 0x130);
    if (items != NULL) {
        end = items + (M2C_FIELD(items, s32 *, -4) * 0x10);
nextItem:
        base = M2C_FIELD(self, u8 **, 0x130);
        if (base != end) {
            end -= 0x10;
            func_0023B554(end);
            goto nextItem;
        }
        _ZdaPv(base - 4);
    }

    block = M2C_FIELD(self, u8 **, 0x134);
    if (block != NULL) {
        cursor = block + 0x68;
        /* The embedded array begins eight bytes into the block. */
        if (block != (u8 *)-8) {
nextMember:
            if ((block + 8) != cursor) {
                cursor -= 0x18;
                func_0023AC04(cursor);
                goto nextMember;
            }
        }
        _ZdlPv(block);
    }

    child = M2C_FIELD(self, void ***, 0x140);
    if (child != NULL) {
        M2C_FIELD(*child, void (**)(void **), 4)(child);
    }
    func_0023D4F4(self + 0xC0);
}

void func_0023BBF4(void *self)
{
    releaseMembers(self);
}

void func_0023BCE0(void *self)
{
    releaseMembers(self);
}
