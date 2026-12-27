#include "common.h"
#include "m2c_macros.h"
#include "game/game/MonkeyMapReader.h"

M2C_UNK XmlReader_destruct_base();
M2C_UNK operator_delete();

extern void *MonkeyMapReader_vtable[];

typedef struct {
    u8 data[0x30];
} E50D8B4;

void vector_destroyPointers_MonkeyMapEntry(E50D8B4 *, E50D8B4 *, s32);
void vector_free_MonkeyMapEntry(E50D8B4 *, s32);

/* Destroys the reader for the file of the monkeys and frees its memory. */
void MonkeyMapReader_delete(MonkeyMapReader *arg0)
{
  E50D8B4 *new_var;
  E50D8B4 *new_var2;
  arg0->vtable = MonkeyMapReader_vtable;
  new_var = arg0->begin;
  vector_destroyPointers_MonkeyMapEntry(new_var, new_var2 = arg0->end, 0);
  vector_free_MonkeyMapEntry(arg0->begin, (E50D8B4 *)arg0->cap - (E50D8B4 *)(*arg0).begin);
  XmlReader_destruct_base(arg0);
  operator_delete(arg0);
}
