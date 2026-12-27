# Texts on the screen

How a text gets from a file to the screen, and which source does what. The sources are in
[src/game/text](../../src/game/text), the types in [include/game/text](../../include/game/text). Some files of this
area are still in parts; [files.tsv](files.tsv) says to which original file an address belongs.

## From the file to the screen

1. **A file is entered.** The texts are UTF-8 in files of their own inside of the packages of the game. When a part of the
   game starts, `text_files` enters what it needs: the common texts, those of the cinema, of the fortune teller and so on.
   The texts of a stage come from the package of the stage, with
   [`stageText_load`](../../src/game/text/stage_text.cpp). The file is then a task in the tree of texts, below
   `RichDocument/BinStaticData`, under a short name such as `area`. When the part ends, the file is removed.
2. **A label is made.** A menu asks for a text by the name of its file and a key. It gets the handle of a label, a task
   below `RichDocument` as well. A style, one row of the table `font_desc.exdb`, says where the text stands, how big the
   letters are, how many come at once and how they move.
3. **The text is split.** The label turns a part of the text into commands
   ([command.h](../../include/game/text/command.h)): show letters, change the color, show a face, wait at a tag. The
   letters go from UTF-8 to 16 bits each with `textCode_fromUtf8`
   ([text_window.cpp](../../src/game/text/text_window.cpp)).
4. **The letters appear.** In each frame the label takes one or more steps. For each new letter it makes a task `CSpr`
   below itself. The place of the next letter follows from the metrics of the font
   ([tags.cpp](../../src/game/text/tags.cpp)), and a motion moves the letter in
   ([text_motion.cpp](../../src/game/text/text_motion.cpp)).
5. **The letters are drawn.** Each `CSpr` adds a sprite to the list of `FrontFntPkt`. `font_loader` sorts the sprites by
   the page of the font on which their letter stands, and `font_cache` draws them page by page, some of them more than once:
   a shadow or an outline is a copy of the letter in another place and color.

## The classes

| Class | What it is | Source |
| --- | --- | --- |
| `CTask` | a node of the tree of texts: it is updated and drawn with all below it, and is found by a path of names | [rich_text.h](../../include/game/text/rich_text.h) |
| `CRichTextElement` | one command of a text | [rich_text.h](../../include/game/text/rich_text.h) |
| `CBox` and the windows | frames around texts, mostly unused | [rich_text.h](../../include/game/text/rich_text.h) |
| `FrontFntPkt` | the sprites of all letters of a frame | original file `fntpkt` |
| `CSpr` | one letter of a label | original file `fntpkt` |
| `TagHandler` | carries a tag out | [tags.h](../../include/game/text/tags.h) |
| `LetterMotion` | how a letter comes in | [text_motion.h](../../include/game/text/text_motion.h) |
| `LetterEffects` | the copies of a letter: shadow, outline, added light | [text_motion.h](../../include/game/text/text_motion.h) |
| `StateStack` | not a part of the texts: a small tool of the sound and debug menus that stands in the same place | [stage_text.h](../../include/game/text/stage_text.h) |

The tree belongs to the texts alone. The tasks of the game itself are another system.

## Tags

A tag is a word in the middle of a text, with parameters behind a `%`. The label hands it to all handlers. The handler whose
word it is carries it out, and may tell the label to wait. The label also has a few tags of its own, for example for the
color.

| Word | Handler | What it does |
| --- | --- | --- |
| `stop` | `StopTagHandler` ([tags.cpp](../../src/game/text/tags.cpp)) | ends the text here |
| `bitmap` | `BitmapTagHandler` ([bitmap_tag.cpp](../../src/game/text/bitmap_tag.cpp)) | shows the picture of a button: triangle, square, circle or cross |

There is one more handler, for voices. A picture of a button is a letter like the others. It has one of the codes 0xFFEB
to 0xFFEE, and the font takes a picture of the interface for it.

## Fonts and languages

The Japanese version has one font. Its letters stand in the order of the standard JIS X 0208, 94 in a row:
`textCode_unicodeToJis` and `textCode_jisToIndex` give the place of a letter. Each letter is as wide as the others.

The later versions have fonts in the order of Unicode, in blocks, and set proportional texts. The widths come from a table
in the font; for some letters the program has its own (`letterMetrics_setForFont`, `letterMetrics_scaleWidth`). They have a
list of 15 languages: `jp`, `us`, `uk`, `de`, `es`, `fr`, `it`, all of them twice (`jp2`, `us2` and so on), and `kr`. The
number in this list decides about the fonts:

| Language | Main font | Also loaded |
| --- | --- | --- |
| `us`, `us2` | `seurat_20x20` | `limited_jis` |
| `kr` | `korea_ascii_18x18` | `korea_18x18`, `limited_jis` |
| all others | `seurat_20x20_1ff` | `limited_jis` |

## What is left of the development

- `FontTest` ([text_window.h](../../include/game/text/text_window.h)) shows a font, a label or a picture. It is made and
  updated with the text system, but nothing switches it on.
- Windows with titles and folders in [rich_text.cpp](../../src/game/text/rich_text.cpp) have no callers.
- Some of the string tools in [test_states.cpp](../../src/game/text/test_states.cpp) have no callers either;
  `text_split`, which cuts a tag at its `%`, is used in many places.
