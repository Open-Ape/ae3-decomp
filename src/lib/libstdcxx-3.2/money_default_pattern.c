typedef struct { unsigned char fields[4]; } MoneyPattern;
extern const MoneyPattern defaultPattern __asm__("_ZNSt10money_base18_S_default_patternE");
MoneyPattern *func_00419800(MoneyPattern *out)
{
    *out = defaultPattern;
    return out;
}
