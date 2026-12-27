void std_locale_id_construct(void *id);
extern char ctypeFacetId[] __asm__("_ZNSt5ctypeIcE2idE");
extern char codecvtFacetId[] __asm__("_ZNSt7codecvtIcciE2idE");
extern double hexadecimalLogRatio __asm__("D_0069E678"), octalLogRatio __asm__("D_0069E680");
double naturalLog(double) __asm__("log");
void std_locale_initStatics(int initialize, int priority)
{
    if (priority == 65535 && initialize == 1)
        std_locale_id_construct(ctypeFacetId);
    if (priority == 65535 && initialize == 1)
        std_locale_id_construct(codecvtFacetId);
    if (priority == 65535 && initialize == 1)
        hexadecimalLogRatio = naturalLog(10.0) / naturalLog(16.0);
    if (priority == 65535 && initialize == 1)
        octalLogRatio = naturalLog(10.0) / naturalLog(8.0);
}
