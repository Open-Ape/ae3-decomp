#include "common.h"
#include "m2c_macros.h"

M2C_UNK std_locale_id_construct();
extern M2C_UNK D_0072D5A0;
extern s64 D_0072D5A8;
extern s64 D_0072D5B0;
extern M2C_UNK D_0072D5B8;
extern M2C_UNK D_0072D5C0;
extern s64 D_0072D5C8;
extern M2C_UNK D_0072D5D0;
extern s64 D_0072D5D8;
extern s64 D_0072D5E0;
extern M2C_UNK D_0072D5E8;
extern s64 D_0072D5F0;
extern s64 D_0072D5F8;
extern s64 D_0072D600;
extern s64 D_0072D608;
extern s64 D_0072D610;
extern M2C_UNK D_0072D618;
extern M2C_UNK D_0072D620;
extern M2C_UNK D_0072D628;
extern M2C_UNK D_0072D630;
extern s64 D_0072D638;
extern M2C_UNK D_0072D640;
extern M2C_UNK D_0072D648;
extern M2C_UNK D_0072D650;
extern s64 D_0072D658;

/* Constructs the ids of twelve further kinds of locale components, each only once although several source files may
 * contain them. */
void std_localeInst_initStatics(s32 arg0, s32 arg1) {
    s64 temp_t6;
    s64 temp_t6_10;
    s64 temp_t6_11;
    s64 temp_t6_12;
    s64 temp_t6_2;
    s64 temp_t6_3;
    s64 temp_t6_4;
    s64 temp_t6_5;
    s64 temp_t6_6;
    s64 temp_t6_7;
    s64 temp_t6_8;
    s64 temp_t6_9;

    if ((arg1 == 0xFFFF) && (arg0 == 1)) {
        temp_t6 = D_0072D608 + 1;
        D_0072D608 = temp_t6;
        if (temp_t6 == 1) {
            std_locale_id_construct(&D_0072D5B8);
        }
    }
    if ((arg1 == 0xFFFF) && (arg0 == 1)) {
        temp_t6_2 = D_0072D600 + 1;
        D_0072D600 = temp_t6_2;
        if (temp_t6_2 == 1) {
            std_locale_id_construct(&D_0072D618);
        }
    }
    if ((arg1 == 0xFFFF) && (arg0 == 1)) {
        temp_t6_3 = D_0072D5F0 + 1;
        D_0072D5F0 = temp_t6_3;
        if (temp_t6_3 == 1) {
            std_locale_id_construct(&D_0072D5C0);
        }
    }
    if ((arg1 == 0xFFFF) && (arg0 == 1)) {
        temp_t6_4 = D_0072D5B0 + 1;
        D_0072D5B0 = temp_t6_4;
        if (temp_t6_4 == 1) {
            std_locale_id_construct(&D_0072D630);
        }
    }
    if ((arg1 == 0xFFFF) && (arg0 == 1)) {
        temp_t6_5 = D_0072D638 + 1;
        D_0072D638 = temp_t6_5;
        if (temp_t6_5 == 1) {
            std_locale_id_construct(&D_0072D5E8);
        }
    }
    if ((arg1 == 0xFFFF) && (arg0 == 1)) {
        temp_t6_6 = D_0072D5C8 + 1;
        D_0072D5C8 = temp_t6_6;
        if (temp_t6_6 == 1) {
            std_locale_id_construct(&D_0072D650);
        }
    }
    if ((arg1 == 0xFFFF) && (arg0 == 1)) {
        temp_t6_7 = D_0072D610 + 1;
        D_0072D610 = temp_t6_7;
        if (temp_t6_7 == 1) {
            std_locale_id_construct(&D_0072D5D0);
        }
    }
    if ((arg1 == 0xFFFF) && (arg0 == 1)) {
        temp_t6_8 = D_0072D5D8 + 1;
        D_0072D5D8 = temp_t6_8;
        if (temp_t6_8 == 1) {
            std_locale_id_construct(&D_0072D620);
        }
    }
    if ((arg1 == 0xFFFF) && (arg0 == 1)) {
        temp_t6_9 = D_0072D5F8 + 1;
        D_0072D5F8 = temp_t6_9;
        if (temp_t6_9 == 1) {
            std_locale_id_construct(&D_0072D628);
        }
    }
    if ((arg1 == 0xFFFF) && (arg0 == 1)) {
        temp_t6_10 = D_0072D658 + 1;
        D_0072D658 = temp_t6_10;
        if (temp_t6_10 == 1) {
            std_locale_id_construct(&D_0072D640);
        }
    }
    if ((arg1 == 0xFFFF) && (arg0 == 1)) {
        temp_t6_11 = D_0072D5A8 + 1;
        D_0072D5A8 = temp_t6_11;
        if (temp_t6_11 == 1) {
            std_locale_id_construct(&D_0072D5A0);
        }
    }
    if (arg1 == 0xFFFF) {
        if (arg0 == 1) {
            temp_t6_12 = D_0072D5E0 + 1;
            D_0072D5E0 = temp_t6_12;
            if (temp_t6_12 == 1) {
                std_locale_id_construct(&D_0072D648);
            }
        }
    }
}
