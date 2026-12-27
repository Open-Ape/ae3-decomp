/*
 * How the settings of effects are read from the text (see parameter.h for the classes). effect_data.cpp and emitter.cpp make the
 * parameters and walk through the XML file; for each tag they call ParameterSet_read, which finds the parameter with the name of
 * the tag and hands it the text. Here is what each kind of parameter does with it:
 *
 *   a number             "0.5"
 *   a curve              "line/x/o:": the function, then its switches (CurveParameter::read)
 *   a changing number    "line:0 1 5 6": the curve for each column, then all numbers (TimeParameter::read)
 */
#include "game/effects/effect_data.h"
#include "game/effects/array.h"

extern "C" {
char *strchr(const char *, int);
char *strncpy(char *, const char *, u32);
double atof(const char *);
void effectErrors_add(const char *format, ...);    /* puts a message for the developers into a list */
/* 0 to 5 for the names "cnst" to "parab", -1 for all others. */
s32 EffectCurve_numberOfName(const char *name);

/* All numbers of the table; its curves have been read before. */
u8 TimeParameter_readNumbers(TimeParameter *self, ParameterText *text);
}

/* The parameters of a set. It owns them. */
struct ParameterList : Array<Parameter *> {
    ParameterList() { clear(); }
    ~ParameterList() { deleteAll(); }
    void deleteAll();
};

void ParameterList::deleteAll()
{
    iterator it;
    for (it = begin(); it != end(); ++it) {
        if (*it) {
            delete *it;
            *it = 0;
        }
    }
    clear();
}

extern "C" {
extern const void *ParameterSet_vtable[];

void ParameterList_constructEmpty(Array<Parameter *> *self, const ListAllocator &);
ParameterList::iterator ParameterList_erase(ParameterList *self, ParameterList::iterator from, ParameterList::iterator to);
Parameter *ParameterList_find(ParameterList *self, const simd::Octaword &name);
u8 ParameterList_read(ParameterList *self, const simd::Octaword &name, ParameterText *text);

/* Copies the next word of the text and returns how many letters it has used up, with the spaces in front. A word ends at a space,
 * a tab or one of the separators (0: none); the letter at which it ends is not used up. */
s32 ParameterText_nextWord(const char *text, char *word, const char *separators)
{
    s32 used = 0;
    s32 begun = false;
    s8 letter;

    for (;;) {
        letter = *text++;
        if (letter == 0)
            break;
        if (letter == ' ' || letter == '\t' || (separators != 0 && strchr(separators, letter) != 0)) {
            if (begun)
                break;
        } else {
            *word++ = letter;
            begun = true;
        }
        used++;
    }
    *word = 0;
    return used;
}

/* Row by row: the lowest start of each column, the highest start of each, then the two for the end. */
u8 TimeParameter_readNumbers(TimeParameter *self, ParameterText *text)
{
    for (s32 row = 0; row < self->rows(); row++) {
        for (s32 column = 0; column < self->columns(); column++) {
            Parameter *number = self->at(row, column);
            if (number) {
                /* matching device: of the answer of read only the low byte counts, as in the functions below. */
                if (!(u8)number->read(text)) {
                    /* The name is the first field of the text, so its address does for %s. */
                    effectErrors_add("Error: Failed to read a parameter. -> [%s]", text);
                    return false;
                }
            } else {
                effectErrors_add("Error:?? [%s]", text);
                return false;
            }
        }
    }
    return true;
}

/* Lets a parameter read a text that is not from a file. No caller is known; probably it was for the effects editor. */
void Parameter_readText(Parameter *self, const char *plain)
{
    ParameterText text;
    text.name = Octaword_fromText("");
    text.text = plain;
    text.version = 100;
    text.lastCurve = 0;
    text.curvesRead = 0;
    self->read(&text);
}

} // extern "C"

inline FunctionParameter::~FunctionParameter()
{
}

/* The name of a function, up to a space or a slash. */
s32 FunctionParameter::read(ParameterText *text)
{
    char word[0x40];
    text->text += ParameterText_nextWord(text->text, word, "/");
    s32 number = EffectCurve_numberOfName(word);
    if (number == -1) {
        effectErrors_add("Bad function name. [%s]", word);
        return false;
    }
    curve->function = EffectCurve_functionOf(number);
    return true;
}

/* The steps below work on pointers to the four parts, so that the calls stay virtual. */
static inline NumericParameter *functionOf(CurveParameter *self) { return &self->function; }
static inline NumericParameter *switchOf(CurveParameter *self, s32 number) { return &self->switches[number]; }

/* The numbers of the switches. */
enum { REVERSE_TIME = 0, REVERSE_VALUE = 1, OFFSET = 2 };

static inline void setAll(CurveParameter *self, s32 number)
{
    f32 value = number;
    functionOf(self)->set(value);
    switchOf(self, REVERSE_TIME)->set(value);
    switchOf(self, REVERSE_VALUE)->set(value);
    switchOf(self, OFFSET)->set(value);
}

static inline void copyCurve(CurveParameter *self, CurveParameter *from)
{
    if (self == from)
        return;
    functionOf(self)->set(functionOf(from)->get());
    switchOf(self, REVERSE_TIME)->set(switchOf(from, REVERSE_TIME)->get());
    switchOf(self, REVERSE_VALUE)->set(switchOf(from, REVERSE_VALUE)->get());
    switchOf(self, OFFSET)->set(switchOf(from, OFFSET)->get());
}

/* Everything up to the colon. Without a colon the curve is constant and nothing is used up; with nothing in front of the colon it
 * is a copy of the curve before it. The answer of the function's parameter is not looked at: with an unknown name the function
 * stays as it was. */
s32 CurveParameter::read(ParameterText *text)
{
    char *colon = strchr(text->text, ':');
    if (!colon) {
        setAll(this, 0);
    } else {
        text->curvesRead++;
        if (colon == text->text) {
            text->text++;
            if (!text->lastCurve)
                setAll(this, 0);
            else
                copyCurve(this, text->lastCurve);
        } else {
            char own[0x80];
            s32 length = colon - text->text;
            strncpy(own, text->text, length + 1);
            own[length] = 0;
            text->text += length + 1;
            ParameterText part = *text;
            part.text = own;
            functionOf(this)->read(&part);
            const char *at = part.text;
            char letter;
            while ((letter = *at++) != 0) {
                if (letter == '/') {
                    char word[0x80];
                    at += ParameterText_nextWord(at, word, "/:");
                    if (word[0] == 0)
                        break;
                    if (word[0] == 'y')
                        switchOf(this, REVERSE_VALUE)->set(1.0f);
                    else if (word[0] == 'x')
                        switchOf(this, REVERSE_TIME)->set(1.0f);
                    else if (word[0] == 'o')
                        switchOf(this, OFFSET)->set(1.0f);
                }
            }
        }
    }
    text->lastCurve = this;
    return true;
}

extern "C" {

/* The next word as a number. A word that is no number counts as 0. */
bool NumericParameter_read(NumericParameter *self, ParameterText *text)
{
    char word[0x80];
    const char *start = text->text;
    s32 used = ParameterText_nextWord(start, word, 0);
    self->set(atof(word));
    text->text = start + used;
    return true;
}

} // extern "C"

/* The curve that belongs to a column of the table. */
static inline EffectCurve *curveValue(TimeParameter *self, s32 column)
{
    CurveParameter *parameter = self->curveOf(column);
    return ((CurveParameter *)parameter->as(CurveParameter::kindName()))->function.curve;
}

/* A curve for each column, then the numbers. If the text has fewer curves than there are columns, the last one is also used for
 * the columns that are left; a text without any curve leaves all of them constant.
 *
 * (This function makes the compiler write a table of virtual functions for TimeParameter itself. The game does not have it;
 * probably the linker left it out, because no object is only a TimeParameter.) */
s32 TimeParameter::read(ParameterText *text)
{
    s32 count = columns();
    for (s32 i = 0; i < count; i++) {
        if (!(u8)curveOf(i)->read(text))
            return false;
    }
    s32 column = text->curvesRead;
    if (column > 0 && column < count) {
        EffectCurve *last = curveValue(this, column - 1);
        do {
            *curveValue(this, column++) = *last;
        } while (column < count);
    }
    return TimeParameter_readNumbers(this, text);
}

/* A set begins with an empty list; the constructors of the settings fill it. */
extern "C" {

/* For a class that is derived from ParameterSet, as all sets are. */
void ParameterSet_construct_base(ParameterSet *self)
{
    *(const void ***)self = ParameterSet_vtable;
    self->parameters = new ParameterList;
}

/* The other copy of the constructor, for a set by itself. matching device: here the original calls the steps of the list. */
void ParameterSet_construct(ParameterSet *self)
{
    *(const void ***)self = ParameterSet_vtable;
    ParameterList *list = (ParameterList *)operator new(sizeof(ParameterList));
    ParameterList_constructEmpty(list, ListAllocator());
    ParameterList_erase(list, list->begin(), list->end());
    self->parameters = list;
}

} // extern "C"

/* Deletes the parameters if ParameterSet_clear has not done so. */
ParameterSet::~ParameterSet()
{
    delete parameters;
}

extern "C" {

void ParameterSet_add(ParameterSet *self, Parameter *parameter)
{
    self->parameters->push_back(parameter);
}

void ParameterSet_clear(ParameterSet *self)
{
    delete self->parameters;
    self->parameters = 0;
}

s32 ParameterSet_read(ParameterSet *self, const simd::Octaword *name, ParameterText *text)
{
    return ParameterList_read(self->parameters, *name, text);
}

/* false: there is no parameter with this name, or it could not read the text. */
u8 ParameterList_read(ParameterList *self, const simd::Octaword &name, ParameterText *text)
{
    Parameter *parameter = ParameterList_find(self, name);
    u8 done = false;
    if (parameter)
        done = (u8)parameter->read(text);
    return done;
}

/* The parameter with this name or 0. No caller is known. */
Parameter *ParameterSet_find(ParameterSet *self, const simd::Octaword *name)
{
    return ParameterList_find(self->parameters, *name);
}

Parameter *ParameterList_find(ParameterList *self, const simd::Octaword &name)
{
    for (ParameterList::iterator it = self->begin(); it != self->end(); ++it) {
        s32 found = sameHalf((*it)->name.lo, name.lo) && sameHalf((*it)->name.hi, name.hi);
        if (found)
            return *it;
    }
    return 0;
}

/* Goes through all parameters and does nothing with them; probably it wrote them out in the developers' version. No caller is
 * known. */
void ParameterSet_walk(ParameterSet *self)
{
    ParameterList *parameters = self->parameters;
    ParameterList::iterator it;
    for (it = parameters->begin(); it != parameters->end(); ++it) {
    }
}

} // extern "C"

/* Two functions of Array (array.h) that ParameterSet_construct calls: its constructor and erase. */
extern "C" {

void ParameterList_constructEmpty(Array<Parameter *> *self, const ListAllocator &)
{
    self->first = 0;
    self->last = 0;
    self->memoryEnd = 0;
}

ParameterList::iterator ParameterList_erase(ParameterList *self, ParameterList::iterator from, ParameterList::iterator to)
{
    return self->erase(from, to);
}

} // extern "C"
