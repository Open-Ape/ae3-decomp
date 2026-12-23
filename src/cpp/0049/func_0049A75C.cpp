#include "common.h"

struct Name { u128 a, b; };

extern "C" {
s32 strcmp(const char *, const char *);
Name Octaword_fromText(const char *) throw();
extern Name D_00635510;
extern const char D_006CCE48[];
extern const char D_006CCE60[];
extern const char D_006CCE70[];
extern const char D_006CCE80[];
extern const char D_006CCE98[];
extern const char D_006CCEA8[];
extern const char D_006CCEC0[];
extern const char D_006CCED0[];
extern const char D_006CCEE8[];
extern const char D_006CCEF8[];
extern const char D_006CCF08[];
extern const char D_006CCF18[];
extern const char D_006CCF28[];
extern const char D_006CCF38[];
extern const char D_006CCF50[];
extern const char D_006CCF68[];
extern const char D_006CCF80[];
extern const char D_006CCF90[];
extern const char D_006CCFA8[];
extern const char D_006CCFC0[];
extern const char D_006CCFD8[];
extern const char D_006CCFF0[];
extern const char D_006CD000[];
extern const char D_006CD010[];
extern const char D_006CD028[];
extern const char D_006CD040[];
extern const char D_006CD050[];
extern const char D_006CD060[];
extern const char D_006CD078[];
extern const char D_006CD088[];
extern const char D_006CD098[];
extern const char D_006CD0A8[];
extern const char D_006CD0B8[];
extern const char D_006CD0D0[];
extern const char D_006CD0E8[];
extern bool D_006354E2, D_006354E3, D_006354E4, D_006354E5;
extern bool D_006354E6, D_006354E7, D_006354E8, D_006354E9;
extern bool D_006354EA, D_006354EB, D_006354EC, D_006354ED;
extern bool D_006354EE, D_006354EF, D_006354F0, D_006354F1;
extern bool D_006354F2, D_006354F3, D_006354F4, D_006354F5;
extern bool D_006354F6, D_006354F7, D_006354F8, D_006354F9;
extern bool D_006354FA, D_006354FB, D_006354FC, D_006354FD;
extern bool D_006354FE, D_006354FF, D_00635500, D_00635501;
}

extern "C" void func_0049A75C(const char *self, const char *key)
{
    if (strcmp(key, D_006CCE60) == 0)
        D_006354E2 = strcmp(self + 8, D_006CCE48) == 0;
    else if (strcmp(key, D_006CCE70) == 0)
        D_006354E3 = strcmp(self + 8, D_006CCE48) == 0;
    else if (strcmp(key, D_006CCE80) == 0)
        D_006354E4 = strcmp(self + 8, D_006CCE48) == 0;
    else if (strcmp(key, D_006CCE98) == 0)
        D_006354E5 = strcmp(self + 8, D_006CCE48) == 0;
    else if (strcmp(key, D_006CCEA8) == 0)
        D_006354E6 = strcmp(self + 8, D_006CCE48) == 0;
    else if (strcmp(key, D_006CCEC0) == 0)
        D_006354E7 = strcmp(self + 8, D_006CCE48) == 0;
    else if (strcmp(key, D_006CCED0) == 0)
        D_006354E8 = strcmp(self + 8, D_006CCE48) == 0;
    else if (strcmp(key, D_006CCEE8) == 0)
        D_006354E9 = strcmp(self + 8, D_006CCE48) == 0;
    else if (strcmp(key, D_006CCEF8) == 0)
        D_006354EA = strcmp(self + 8, D_006CCE48) == 0;
    else if (strcmp(key, D_006CCF08) == 0)
        D_006354EB = strcmp(self + 8, D_006CCE48) == 0;
    else if (strcmp(key, D_006CCF18) == 0)
        D_006354EC = strcmp(self + 8, D_006CCE48) == 0;
    else if (strcmp(key, D_006CCF28) == 0)
        D_006354ED = strcmp(self + 8, D_006CCE48) == 0;
    else if (strcmp(key, D_006CCF38) == 0)
        D_006354EE = strcmp(self + 8, D_006CCE48) == 0;
    else if (strcmp(key, D_006CCF50) == 0)
        D_006354EF = strcmp(self + 8, D_006CCE48) == 0;
    else if (strcmp(key, D_006CCF68) == 0)
        D_006354F0 = strcmp(self + 8, D_006CCE48) == 0;
    else if (strcmp(key, D_006CCF80) == 0)
        D_006354F1 = strcmp(self + 8, D_006CCE48) == 0;
    else if (strcmp(key, D_006CCF90) == 0)
        D_006354F2 = strcmp(self + 8, D_006CCE48) == 0;
    else if (strcmp(key, D_006CCFA8) == 0)
        D_006354F3 = strcmp(self + 8, D_006CCE48) == 0;
    else if (strcmp(key, D_006CCFC0) == 0)
        D_006354F4 = strcmp(self + 8, D_006CCE48) == 0;
    else if (strcmp(key, D_006CCFD8) == 0)
        D_006354F5 = strcmp(self + 8, D_006CCE48) == 0;
    else if (strcmp(key, D_006CCFF0) == 0)
        D_006354F6 = strcmp(self + 8, D_006CCE48) == 0;
    else if (strcmp(key, D_006CD000) == 0)
        D_006354F7 = strcmp(self + 8, D_006CCE48) == 0;
    else if (strcmp(key, D_006CD010) == 0)
        D_006354F8 = strcmp(self + 8, D_006CCE48) == 0;
    else if (strcmp(key, D_006CD028) == 0)
        D_006354F9 = strcmp(self + 8, D_006CCE48) == 0;
    else if (strcmp(key, D_006CD040) == 0)
        D_006354FA = strcmp(self + 8, D_006CCE48) == 0;
    else if (strcmp(key, D_006CD050) == 0)
        D_006354FB = strcmp(self + 8, D_006CCE48) == 0;
    else if (strcmp(key, D_006CD060) == 0)
        D_006354FC = strcmp(self + 8, D_006CCE48) == 0;
    else if (strcmp(key, D_006CD078) == 0)
        D_006354FD = strcmp(self + 8, D_006CCE48) == 0;
    else if (strcmp(key, D_006CD088) == 0)
        D_006354FE = strcmp(self + 8, D_006CCE48) == 0;
    else if (strcmp(key, D_006CD098) == 0)
        D_006354FF = strcmp(self + 8, D_006CCE48) == 0;
    else if (strcmp(key, D_006CD0A8) == 0)
        D_00635500 = strcmp(self + 8, D_006CCE48) == 0;
    else if (strcmp(key, D_006CD0B8) == 0)
        D_00635510 = Octaword_fromText(self + 8);
    else if (strcmp(key, D_006CD0D0) == 0)
        return;
    else if (strcmp(key, D_006CD0E8) == 0)
        D_00635501 = strcmp(self + 8, D_006CCE48) == 0;
}
