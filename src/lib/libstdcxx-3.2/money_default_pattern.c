typedef struct { unsigned char fields[4]; } MoneyPattern;
extern const MoneyPattern defaultPattern __asm__("_ZNSt10money_base18_S_default_patternE");
MoneyPattern *std_money_base_S_construct_pattern(MoneyPattern *out)
{
    *out = defaultPattern;
    return out;
}
