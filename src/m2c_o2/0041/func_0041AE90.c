#include "common.h"

typedef struct {
    u32 Start;
    u32 LPStart;
    u32 ttype_base;
    const u8 *TType;
    const u8 *action_table;
    u8 ttype_encoding;
    u8 call_site_encoding;
} lsda_header_info;

extern u32 _Unwind_GetRegionStart(void *context);
extern u32 func_0041AC08(u8 encoding, void *context);
extern const u8 *func_0041AD48(u8 encoding, u32 base, const u8 *p, u32 *val);
extern const u8 *func_0041ACB8(const u8 *p, u64 *val);

static inline const u8 *read_encoded_value(void *context, u8 encoding, const u8 *p, u32 *val)
{
    return func_0041AD48(encoding, func_0041AC08(encoding, context), p, val);
}

const u8 *func_0041AE90(void *context, const u8 *p, lsda_header_info *info)
{
    u64 tmp; /* _Unwind_Word */
    u8 lpstart_encoding;

    info->Start = (context ? _Unwind_GetRegionStart(context) : 0);

    lpstart_encoding = *p++;
    if (lpstart_encoding != 0xff)
        p = read_encoded_value(context, lpstart_encoding, p, &info->LPStart);
    else
        info->LPStart = info->Start;

    info->ttype_encoding = *p++;
    if (info->ttype_encoding != 0xff) {
        p = func_0041ACB8(p, &tmp);
        info->TType = p + tmp;
    } else
        info->TType = 0;

    info->call_site_encoding = *p++;
    p = func_0041ACB8(p, &tmp);
    info->action_table = p + tmp;

    return p;
}
