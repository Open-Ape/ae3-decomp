# One declaration for each class

Thousands of sources describe the object they work on by themselves: a local struct with a few fields and `pad` between
them, or `M2C_FIELD(x, type, offset)`. The same class is described up to several hundred times. `tools/shared_struct.py`
collects everything that is said about a class, prints one struct, writes it into a shared header and changes the sources
to use it. What is left for you is to give the fields their names.

It needs the NTSC-U split in `asm/`, the compiler and at least one version of the game. Set up all three versions before you
write: only the versions that are there are checked ([building.md](../build/building.md)). The first run reads the whole
split and takes a few minutes. It keeps the result in `build/`, and later runs take seconds.

## Steps

1. **Print it.** `python3 tools/shared_struct.py CSpr`. `python3 tools/shared_struct.py --most-used 40` lists the classes
   that the most functions work on, with the header where there is one.
2. **Read the contradictions**, the entries behind `ALSO` in the last column
   ([what they mean](#how-to-read-the-output)). Look into the sources where the tool cannot know who is right. Correct a
   source that is wrong before you go on.
3. **Try to write.** `python3 tools/shared_struct.py CSpr --write include/game/text/sprite.h --dry-run` checks everything and
   changes nothing. Without `--dry-run` it writes the header and the sources. A class that has a header already
   needs no path: `--write` alone. The old lines stay, and new fields go into the gaps.
4. **Look at the sources that were left as they were** ([the reasons](#sources-that-are-left-as-they-were)), correct what
   can be corrected, and run step 3 again. A header that the tool has written stays as it is then, only the remaining sources get
   another try; add a missing field by hand, with its offset in a comment behind it.
   With `--area enemies,monkeys` only sources of these areas are changed, with `--not-area` all others
   ([files.tsv](../game/files.tsv)); `--at-least 3` writes nothing if fewer sources would change.
5. **Give names to the fields.** Write a list with one field on each line, the old name, a tab and the new name, for example
   `unknown_14`, tab, `framesAfterEnd`. `python3 tools/shared_struct.py CSpr --fields LIST.tsv` checks it, and with
   `--write` it renames the fields in the header and in all sources that include it. Either everything matches and is
   changed, or nothing is. A name needs a reason ([style.md](style.md)); a field that nobody understands stays
   `unknown_14`.
6. **Check the result** with `git diff --name-only | python3 tools/check_sources.py -`. A header in that list stands for all
   sources that include it.

## Which class

| You know | Write |
| --- | --- |
| the name of the class | `AntLionEntity` |
| only its table of virtual functions | `AlertTriggerPart_vtable` |
| the function that makes the object | `--constructor func_00123456` |
| only functions that get the object (a struct without a table) | `--functions func_00123456:0,func_00123460:1 --name Settings` |
| the address of the only object | `--at D_00712345 --name Settings` |

The number behind a function is the place of the parameter that points to the object, from 0. Parameters in float
registers do not count. Give functions of which you are sure; the tool finds those that they call. `--name` also gives a
better name to a class that has none. A struct that cannot be found by its name gets a line in `config/shared_types.tsv`
when it is written, and after that its name is enough.

## How to read the output

```
CSpr: 121 functions get it, 127 sources, 79 local structs; size 0x140, base CTask_vtable

 offset  type           name               read write  code; names; other types
0x00014  s32            framesAfterEnd       27     4  lw sw; framesAfterEnd 30, pulse 20, f14 2, tree 1; ALSO void * 15.5, char * 2
0x000B0  f32            opacity               3     5  lq lwc1 sq swc1; opacity 20, nA0_b 1.0; ALSO SimdVector 1.5
0x000D0  SimdVector     tint                  1     3  lqc2 sq; tint 20

parts of the object that functions get by address (objects of their own):
0x000B4  std_vector_Vector_insertAux:0
```

This is a part of the output from the time before `CSpr` had its declaration in `include/game/text/fntpkt_types.h`, with
shorter lists of names.

- **size** comes from the `new` in front of the constructor, **base** from the tables that a constructor or destructor
  stores one after the other. Without a known size, look at the last fields with care.
- **type** is the choice of the tool. A pointer is `void *`, or `struct Dialog *` if sources have a struct of a telling name
  there. Everything that is 128 bits wide is a `SimdVector`, two of them together (a name of up to 32 letters) a
  `SimdOctaword`; `b8` is true or false (`include/game/types.h`).
- **name** is the name that most sources use, otherwise `unknown_` and the offset. Names such as `unk14` or `field_14` do not
  count. The others stand in the header behind the offset (`/* 0x1D0: also selected */`): decide, and remove them.
- **read** and **write**: how many sources load and store the field, counted in the machine code. A field that is only
  written may be unused, or a function that the tool did not recognise reads it.
- **code**: the instructions that access it. `+i` means with an index: it is an array.
- **names**: what the local structs call it, and how many do. A field inside a member counts half.
- **ALSO**: other types for the same offset, or for a place that overlaps (`+0x4: u8` is a byte four bytes further on). If
  it ends with `-> Name`, the field points to an object of that class.

A contradiction has one of these causes:

- **Somebody is wrong.** `lwc1` and `swc1` mean `f32`, `lbu` an unsigned byte, `lh` an `s16`. `lw` alone fits an integer and a
  pointer, and also a float that is only copied.
- **Several fields at once.** `lq` and `sq` on fields that are floats otherwise copy or clear 16 bytes together. The small
  fields are right.
- **A union**, if the same bytes really have two meanings. The tool does not write one: do it by hand.
- **Different classes.** Names that have nothing to do with each other (`framesAfterEnd` and `pulse` above) often mean that
  derived classes use the same offset for different things. Such a field belongs into the derived classes.

## Sources that are left as they were

A source is changed only if it gives the retail code in all versions that are set up. The tool tries the plain field first
and then a cast to the type that the source had. If nothing matches, the source stays as it was, with one of these reasons:

| Reason | What it means and what to do |
| --- | --- |
| `offset 0x74 is behind the end: ...` | The function works on a class derived from this one. Do that class next; this is the most frequent reason. |
| `offset 0x1A4 is not in the shared struct` | The offset is unknown, or the field was taken out because it overlaps another one. Look at the printed struct and add it to the header by hand. |
| `one local struct stands for several classes` | The functions of the source get different objects. Write one struct for each, or use the common base class. |
| `Follower has functions or a base of its own` | The local type is a real C++ class. Move its functions into the header, or change the source by hand. |
| `the definition of X is not a simple one` | It also defines a variable, a second name or an attribute. Write it as a plain `typedef struct` first. |
| `the source already uses the name X for something else` | Rename the other thing. |
| `it uses the table of virtual functions by hand` | In C++ the compiler looks after the table. Declare the functions as `virtual`, or leave the source as it is. |
| `it sees other fields than most sources: ...` | The source would be full of casts: it divides the object in another way than the shared struct, or it is about another class. Compare its struct with the header. |
| `the header calls the field at 0x3C unknown_3C, here it is duration: ...` | The name would get lost. Give it to the field in the header (`--fields`), then run the tool again. |
| `a use of X cannot be found` | Mostly a macro that accesses the field. Replace the macro in this source. |
| `does not compile` | The compiler finds no such member even in the source as it is. Correct the source first. |
| `compile failed; ...` | The message of the compiler follows. Often the header brings a struct that the source defines as well, or a function is declared in another way. |
| `...: DIFFERS (first difference at +0x48)`, `DIFFERS (size)` | It compiles to other code. Mostly the type of a field decides which loads the compiler may move ([workflow.md](workflow.md#what-changes-the-generated-code)). |

A single `M2C_FIELD` whose offset is not in the struct stays in a source that is changed otherwise.

If the reason is about the whole header, nothing is written. `these sources include the old header and do not match with the
new one` lists the sources that need the old form.

## How it knows

The machine code decides which object a function gets, and the local structs give types and names.

- `tools/object_flow.py` follows every parameter of every function through registers and the stack. A function in a table of
  virtual functions gets an object of that class, and so does every function that is called with this object. A function
  that gets objects of several classes belongs to the class from which they are all derived. If there is none (a list,
  `memcpy`), it belongs to no class. `python3 tools/object_flow.py func_00123456` prints what is known about one
  function, `--classes` lists all classes.
- `tools/source_types.py` compiles each source with debugging information and reads the structs, parameters and variables
  from there.
- `tools/source_text.py` changes the text. The compiler says which `->next` belongs to which struct: the tool renames the
  members in a copy and looks where it complains.
- `tools/check_sources.py` compares every changed source with the game.

`python3 tools/test_shared_struct.py` tests these parts on small examples.

## Limits

- **Derived classes.** Do the base class first. Its header holds only its own fields, as a macro `NAME_FIELDS`, with which the
  structs of the derived classes begin (`ENTITY_FIELDS` for those below `Entity`). A header that exists already is extended
  only for classes directly below `Entity`; it then has one list of fields for C and C++ and the functions for C++ alone.
- **One struct for several classes** cannot be divided by the tool.
- **Macros** that access a field are followed only if one use at a time explains the message of the compiler.
- **Calls through pointers** are not followed. Functions that are only called in this way, and are in no table, are missing
  from the count. Name them with `--functions` if they matter.
- **Bit fields and unions** become one plain field.
- A type that the tool chose can be wrong where all sources only copy the value.

## Pointers to methods

An object that runs through steps keeps a pointer to the method that is called next, 8 bytes: the function and what is added
to `this`. The sources call this struct `State`, `Handler`, `Action` or `Pair`. `python3 tools/method_pointers.py --area enemies`
finds those whose constants hold the address of a function in the game, and `--write` replaces them by `MethodPointer`
(`include/game/types.h`).

## Checking many files

`python3 tools/check_sources.py FILE ...` compares sources with all versions at once, and is much faster than one call of
`tools/check_one.sh` for each. It uses the options of each folder (`build.flags`). With `--joined` it takes the options with
which the game was built instead, those of `src/game/`. A small file that matches with `--joined` can become a part of its
original file; one that does not still needs its own options.

A function that is not compared counts as a mistake if `config/cpp_symbols*.txt` has it under another encoded name. That
happens when a type in the parameters of a C++ function gets another name: correct the line in the list. `tools/shared_struct.py` has the same option.
