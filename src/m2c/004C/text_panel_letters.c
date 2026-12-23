#include "common.h"
#include "m2c_macros.h"

/* The argument is a TextPanel (include/text_panel.h), of which only the label is read. It stands as a plain pointer
   here, because with the types of the class the loads in the loop come in another order. */

M2C_UNK func_001E3A38(s32);
s32 func_003704E8(s32);
s32 func_0037052C(s32);
M2C_UNK func_001E3A10(s32, f32, f32);
M2C_UNK func_001E3A2C(s32, f32, f32);

/* Lets all letters of a text fade out. */
void func_004CB46C(void **arg0) {
    struct {
        void *current;
        u8 pad04[12];
        void **end;
        u8 pad14[12];
    } frame;

    s32 temp_s0;
    void ***temp_t7_2;
    void **temp_t7_3;
    void **temp_t7_4;
    void *temp_t5;
    void *temp_t6;
    void *temp_t7;

    temp_t7 = *arg0;
    if (temp_t7 != NULL) {
        temp_t7_2 = *M2C_FIELD(temp_t7, void *****, 8);
        if (temp_t7_2 != NULL) {
            temp_t7_3 = *temp_t7_2;
            temp_t6 = *temp_t7_3;
            frame.end = temp_t7_3;
            frame.current = temp_t6;
            if (temp_t6 != temp_t7_3) {
                do {
                    temp_s0 = M2C_FIELD(frame.current, s32 *, 8);
                    if (func_0037052C(temp_s0) & 0xFF) {
                        func_001E3A38(func_003704E8(temp_s0));
                    }
                    temp_t5 = M2C_FIELD(frame.current, void **, 0);
                    frame.current = temp_t5;
                    temp_t7_4 = **M2C_FIELD(*arg0, void *****, 8);
                    frame.end = temp_t7_4;
                } while (temp_t5 != temp_t7_4);
            }
        }
    }
}

/* Moves all letters of a text and gives them another offset. */
void func_004CB8B8(void **arg0, f32 x, f32 y, f32 offsetX, f32 offsetY) {
    struct {
        void *current;
        u8 pad04[12];
        void **end;
        u8 pad14[12];
    } frame;

    s32 temp_s0;
    void ***temp_t7_2;
    void **temp_t7_3;
    void **temp_t7_4;
    void *temp_t5;
    void *temp_t6;
    void *temp_t7;

    temp_t7 = *arg0;
    if (temp_t7 != NULL) {
        temp_t7_2 = *M2C_FIELD(temp_t7, void *****, 8);
        if (temp_t7_2 != NULL) {
            temp_t7_3 = *temp_t7_2;
            temp_t6 = *temp_t7_3;
            frame.end = temp_t7_3;
            frame.current = temp_t6;
            if (temp_t6 != temp_t7_3) {
                do {
                    temp_s0 = M2C_FIELD(frame.current, s32 *, 8);
                    if (func_0037052C(temp_s0) & 0xFF) {
                        func_001E3A10(func_003704E8(temp_s0), x, y);
                        func_001E3A2C(func_003704E8(temp_s0), offsetX, offsetY);
                    }
                    temp_t5 = M2C_FIELD(frame.current, void **, 0);
                    frame.current = temp_t5;
                    temp_t7_4 = **M2C_FIELD(*arg0, void *****, 8);
                    frame.end = temp_t7_4;
                } while (temp_t5 != temp_t7_4);
            }
        }
    }
}
