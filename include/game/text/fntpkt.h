#ifndef GAME_TEXT_FNTPKT_H
#define GAME_TEXT_FNTPKT_H

/*
 * The functions for texts on the screen (src/game/text/fntpkt.cpp). The types and what they are for: fntpkt_types.h.
 *
 * A menu makes a label with text_create, sets it up with the functions TextLabel_set..., and removes it with CTask_kill.
 * It keeps the handle and asks for the address anew each time.
 */

#include "game/text/fntpkt_types.h"
#include "m2c_ee_packed.h"

/* The Japanese version does not know the last parameter of TextLabel_setPlace: with 0, the place is one of a screen of 448
 * lines and is fitted to a European screen. */
#ifdef VERSION_SCPS_15096
#define TEXT_FITTED_PARAMETER
#else
#define TEXT_FITTED_PARAMETER , u8 fitted
#endif

extern "C" {

/* Making texts. All four functions return a handle. "file" is the name under which text_addFile has entered the file; for a
 * given text it is only the name of the group into which the label goes. "style" is a row of font_desc.exdb. */
s32 text_create(const char *file, const char *key, TextName style);     /* an empty handle if there is no such text */
s32 text_createFromFile(const char *file, const char *key, TextName style);
s32 text_createUtf8(const char *group, const char *text);
s32 text_createWide(const char *group, const u16 *text);

/* Files with texts. */
void text_addFile(void *file, s32 size, const char *name, s32 unknown);
void text_removeFile(const char *name);
s32 text_exists(const char *file, const char *key);
void text_copy(const char *file, const char *key, char *out, s32 size); /* without its tags carried out */
void text_listKeys(const char *file, void *list);
s32 text_findDocument(const char *file, const char *key);

void text_setEntranceRatio(f32 ratio);
f32 text_getEntranceRatio();

/* Settings of a label. */
void TextLabel_setPlace(TextLabel *self, s128 place TEXT_FITTED_PARAMETER);
void TextLabel_setScreenPlace(TextLabel *self, s128 place);     /* in parts of the screen, from 0 to 1 */
void TextLabel_setScale(TextLabel *self, s128 scale);
void TextLabel_setCentred(TextLabel *self, s32 on);
void TextLabel_setSettleFrame(TextLabel *self, s32 frame);
void TextLabel_allowMoving(TextLabel *self);
f32 TextLabel_setOpacity(TextLabel *self, f32 opacity);         /* returns the old one */
void TextLabel_fadeTint(TextLabel *self, f32 red, f32 green, f32 blue, f32 alpha, f32 seconds, u32 index);
void TextLabel_fadeShade(TextLabel *self, f32 red, f32 green, f32 blue, f32 alpha, f32 seconds, u32 index);
void TextLabel_setLook(TextLabel *self, s32 look);
void TextLabel_setDrawMode(TextLabel *self, s32 mode);
s32 TextLabel_getDrawMode(TextLabel *self);
void TextLabel_setEffect(TextLabel *self, s32 effect);
void TextLabel_makeYellow(TextLabel *self);
void TextLabel_setEntrance(TextLabel *self, s32 entrance);
void TextLabel_setInstant(TextLabel *self, s32 on);
void TextLabel_setFadesIn(TextLabel *self, s32 on);
void TextLabel_setLetterDelay(TextLabel *self, s32 frames);
void TextLabel_setStepsPerFrame(TextLabel *self, s32 steps);
void TextLabel_setStays(TextLabel *self, s32 on);
void TextLabel_setShowsNextPage(TextLabel *self, s32 on);
void TextLabel_setCanHurry(TextLabel *self, s32 on);
void TextLabel_setCanSkip(TextLabel *self, s32 on);
void TextLabel_followVoice(TextLabel *self);
void TextLabel_ignoreButtons(TextLabel *self);
void TextLabel_goOn(TextLabel *self);                           /* as if the button for the next page had been pressed */
u8 TextLabel_mute(TextLabel *self);
void TextLabel_setListener(TextLabel *self, TextName name);

/* Questions to a label. */
s32 TextLabel_hasEnded(TextLabel *self);
s32 TextLabel_isSkipped(TextLabel *self);
f32 TextLabel_getLineHeight(TextLabel *self);
TextVector TextLabel_getLastLetterBox(TextLabel *self);
s128 TextLabel_getBox(TextLabel *self);
s128 TextLabel_getLetterBox(TextLabel *self, u32 index);
#ifndef VERSION_SCPS_15096
void TextLabel_setLetterWidth(TextLabel *self, s32 letter, f32 width);
bool TextLabel_findLetterWidth(TextLabel *self, s32 letter, f32 *width);
void TextLabel_resetColorAfterText(TextLabel *self);
#endif

/* A label from the inside. */
void TextLabel_construct_base(TextLabel *self, const char *file, const char *key, const TextStyle *style);
void TextLabel_construct(TextLabel *self, const char *file, const char *key, const TextStyle *style);
void TextLabel_begin(TextLabel *self);
void TextLabel_update(TextLabel *self);
void TextLabel_draw(TextLabel *self);
void TextLabel_onKill(TextLabel *self);
void TextLabel_setUtf8Text(TextLabel *self, const char *text);
void TextLabel_setWideText(TextLabel *self, u16 *text);
void TextLabel_beginPart(TextLabel *self, u32 part);
void TextLabel_readFilePart(TextLabel *self, u32 part);
void TextLabel_readDocumentPart(TextLabel *self, u32 part);
void TextLabel_readUtf8Text(TextLabel *self);
void TextLabel_readWideText(TextLabel *self);
void TextLabel_addColor(TextLabel *self, s32 color);
void TextLabel_addPlainColor(TextLabel *self);
void TextLabel_stepParts(TextLabel *self);
bool TextLabel_stepCommand(TextLabel *self);
void TextLabel_stepPlain(TextLabel *self);
void TextLabel_nextPart(TextLabel *self);
void TextLabel_nextCommand(TextLabel *self);
void TextLabel_endLetters(TextLabel *self);
void TextLabel_endReading(TextLabel *self);
void TextLabel_addLetter(TextLabel *self, u16 code, bool isReading);
s32 TextLabel_replaceLetter(TextLabel *self, s32 letter);
void TextLabel_centreLine(TextLabel *self);
void TextLabel_setBox(TextLabel *self, s128 box);
void TextLabel_applyPlace(TextLabel *self);

void TextPanel_construct(TextPanel *self, TextLabel *label, const TextStyle *style);
void TextPanel_destruct(TextPanel *self);
void TextPanel_addTag(TextPanel *self, const struct String &tag);
void TextPanel_clearPart(TextPanel *self);
void TextPanel_makeNextPageMark(TextPanel *self, s128 box);
void TextPanel_updateNextPageMark(TextPanel *self);
void TextPanel_dismissLetters(TextPanel *self);
void TextPanel_moveLetters(TextPanel *self, f32 x, f32 y, f32 offsetX, f32 offsetY);
void TextPanel_tintLetters(TextPanel *self);
void TextPanel_placeReading(TextPanel *self);
u128 TextPanel_getReadingBox(TextPanel *self);

void TextStyle_construct_base(TextStyle *self, TextName name);
void TextStyle_construct(TextStyle *self, TextName name);
void TextStyle_load(TextStyle *self, const TextName &name);
TextStyle *TextStyle_assign(TextStyle *self, const TextStyle *other);
void TextStyle_resetColor(TextStyle *self);
s32 TextStyle_hasName(const TextStyle *self);
void TextStyle_onChanged(TextStyle *self);                            /* empty; called when a style has been changed */

void TextTint_construct_base(TextTint *self);
void TextTint_construct(TextTint *self);
void TextTint_destruct_base(TextTint *self);
void TextTint_destruct(TextTint *self);
s128 TextTint_getColor(TextTint *self);
void TextTint_fadeTo(TextTint *self, u128 color, f32 seconds);
void TextTint_update(TextTint *self);

/* Letters. */
void LetterStyle_construct_base(LetterStyle *self);
void LetterStyle_construct(LetterStyle *self);
void LetterStyle_setLook(LetterStyle *self, s32 look);
void CSpr_construct(CSpr *self, u16 code, const LetterStyle *style);
void CSpr_beginFade(CSpr *self);
void CSpr_updateColor(CSpr *self, s32 opacity);
void CSpr_setPlace(CSpr *self, f32 x, f32 y);
void CSpr_setVisible(CSpr *self, s32 on);
void CSpr_setMove(CSpr *self, u32 index, TextVector value);
s128 CSpr_getBox(CSpr *self);
#ifndef VERSION_SCPS_15096
f32 CSpr_getShift(CSpr *self);
#endif
void CSpr_move(CSpr *self, f32 x, f32 y);
void CSpr_setOffset(CSpr *self, f32 x, f32 y);
void CSpr_leave(CSpr *self);

void LetterSprite_setPosition(LetterSprite *self, f32 x, f32 y);
void LetterSprite_setSize(LetterSprite *self, f32 width, f32 height);
void LetterSprite_setScale(LetterSprite *self, f32 x, f32 y);
void LetterSprite_setColor(LetterSprite *self, Color color);
void LetterSprite_setRgba(LetterSprite *self, s32 red, s32 green, s32 blue, s32 alpha, f32 q);
void LetterSprite_setMode(LetterSprite *self, s32 mode);
void LetterSprite_setZ(LetterSprite *self, s32 z);

void FrontFntPkt_onExit(FrontFntPkt *self);
void FrontFntPkt_clear(FrontFntPkt *self);
void FrontFntPkt_afterFrame(FrontFntPkt *self);

/* Files with texts from the inside. */
void TextFile_construct_base(TextFile *self, void *file, s32 size, const char *name);
void TextFile_construct(TextFile *self, void *file, s32 size, const char *name);
void TextFile_update(TextFile *self);
void TextFile_relocate(TextFile *self);
void TextFile_buildIndex(TextFile *self);
void TextFile_listKeys(TextFile *self, void *list);
void TextFile_copyText(TextFile *self, const char *key, char *out, s32 size);
TextFileEntry *TextFile_find(TextFile *self, const char *key);
u32 TextFile_getPartCount(TextFile *self, const char *key);
TextFilePart *TextFile_getPart(TextFile *self, const char *key, u32 part);
TextFileCommand *TextFile_getCommands(TextFile *self, TextFilePart *part);
char *TextFile_getString(TextFile *self, TextFileCommand *command);

}

#endif
