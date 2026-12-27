#ifndef GAME_EFFECTS_PARAMETER_H
#define GAME_EFFECTS_PARAMETER_H

/*
 * The settings of an effect as named parameters. Effects are stored as XML texts (.efx). Each group of settings is a
 * ParameterSet: its constructor makes one parameter object for each value, with the name that the text uses, the address of
 * the value, its range and its default. While the file is read, a name is looked up in the set and the parameter turns the
 * text into the value. As soon as a group is complete, its parameters are deleted (ParameterSet_clear); only the plain values
 * stay. The developers' effects editor probably used the same objects for its input fields; that would explain the ranges and
 * steps, which the reading does not need.
 *
 *   Parameter                  the name, and what all kinds can do
 *     NumericParameter         one number: kind "Numeric"
 *       FloatParameter         ... in an f32
 *       ByteParameter          ... in a u8; also for switches
 *       FunctionParameter      which of the six functions a curve uses
 *     CurveParameter           a function and its three switches: kind "Func"
 *     TimeFloatParameter       a random number that changes with time: kind "TimeFloat"
 *     TimeVectorParameter      the same for four numbers: kind "TimeVector"
 *     TimeColorParameter       the same for a color: kind "TimeColor"
 *
 * The last three (all of them TimeParameter) are tables of parameters themselves: a column for each number, a row for each limit.
 */

#include "game/types.h"
#include "game/collision/geometry.h"

extern "C" {
/* A text of up to 31 letters as a name. */
simd::Octaword Octaword_fromText(const char *text);
/* The function of a curve that nobody has set: always 0, so the value stays at its start. */
f32 EffectCurve_constant();
/* The six functions of curves by number, and the number of a function: 0 "cnst", 1 "rand", 2 "line", 3 "acc" (faster and
 * faster), 4 "decel" (slower and slower), 5 "parab" (there and back). */
f32 (*EffectCurve_functionOf(u32 number))(f32);
s32 EffectCurve_numberOf(f32 (*function)(f32));
}

/* 1 if both names are the same. (sameName of game/player/vectors.h gives its answer as 64 bits, which is not the same here.) */
static inline s32 sameHalf(u128 a, u128 b)
{
    VecWords equal = __builtin_mips5900_pceqw((VecWords)a, (VecWords)b);
    u128 packed = (u128)__builtin_mips5900_ppach((VecHalves)(u128)0, (VecHalves)equal);
    u64 different = ~(u64)packed;
    s32 same;
    /* matching device: written as == 0, the compiler would merge the test with the branch that uses the answer. */
    asm("sltiu %0,%1,1" : "=r"(same) : "r"(different));
    return same;
}
static inline s32 sameNames(const simd::Octaword &a, const simd::Octaword &b)
{
    return sameHalf(a.lo, b.lo) && sameHalf(a.hi, b.hi);
}

/* The same for the kinds of parameters. */
static inline bool sameKind(const simd::Octaword &a, const simd::Octaword &b)
{
    return sameHalf(a.lo, b.lo) && sameHalf(a.hi, b.hi);
}

/* Octaword_fromText as a constructor. */
struct EffectName : simd::Octaword {
    EffectName(const char *text);
};

/* The function of a curve: takes the time from 0 to 1 and returns how far the value has come from its start to its end. */
typedef f32 (*CurveFunction)(f32 time);

/* How a value goes from its start to its end during the life of an effect, an emitter or a particle. */
struct EffectCurve {
    struct Switch {
        u8 on;
        Switch() : on(0) {}
    };

    CurveFunction function;     /* 0x00 */
    Switch reverseTime;         /* 0x04: "rev T": the time runs from 1 to 0 */
    Switch reverseValue;        /* 0x05: "rev T'": 1 minus the result of the function */
    Switch offset;              /* 0x06: "offset": dmin and dmax are added to the start; otherwise they are the end itself */

    EffectCurve() : function((CurveFunction)EffectCurve_constant) {}
};

/* A number that changes with time. The start is drawn between min and max, the end between dmin and dmax. */
struct TimeFloat {
    EffectCurve curve;          /* 0x00 */
    f32 limits[4];              /* 0x08: min, max, dmin, dmax */
};

/* The curves of a TimeVector: one for each lane. */
struct EffectCurves {
    EffectCurve lane[4];
    EffectCurves();
};

/* The same as TimeFloat for the four lanes of a vector or of a color. */
struct TimeVector {
    EffectCurves curves;        /* 0x00 */
    /* 0x20: min of x, y, z and w, then max, dmin, dmax */
    f32 limits[16] __attribute__((aligned(16)));
};

struct CurveParameter;

/* A text on its way into the parameters. What has been read is cut off at its beginning. */
struct ParameterText {
    simd::Octaword name;            /* 0x00: the tag it stood in, which is the name of the parameter */
    const char *text;               /* 0x20 */
    s32 version;                    /* 0x24: of the file: 104 is "1.04" */
    CurveParameter *lastCurve;      /* 0x28: the curve that was read last; an empty one becomes a copy of it */
    s32 curvesRead;                 /* 0x2C */
};

struct Parameter {
    simd::Octaword name;            /* 0x10 */
    bool unknown_30;                /* 0x30: false in all of them */
    s32 unknown_34;                 /* 0x34: 0 in all of them */

    Parameter() : name(Octaword_fromText(""))
    {
        unknown_30 = false;
        unknown_34 = 0;
    }
    Parameter(const simd::Octaword &name);
    /* Without the two values behind the name: for CurveParameter::CurveParameter. */
    enum OnlyName { ONLY_NAME };
    Parameter(OnlyName) : name(Octaword_fromText("")) {}

    virtual ~Parameter() {}
    /* The object itself if it is of this kind ("Numeric", "Func", ...), otherwise 0. */
    virtual void *as(const simd::Octaword &kind) = 0;
    virtual s32 columns() = 0;
    virtual s32 rows() = 0;
    virtual Parameter *at(s32 row, s32 column) = 0;
    /* Sets the value from the beginning of the text, which is then cut off; 0 if the text makes no sense, otherwise 1. */
    virtual s32 read(ParameterText *text) = 0;
};

/* sizeof is 0x40, but a class below it begins with its own members at 0x38. */

struct NumericParameter : Parameter {
    NumericParameter() {}
    NumericParameter(OnlyName part) : Parameter(part) {}
    virtual ~NumericParameter() {}
    NumericParameter(const simd::Octaword &name) : Parameter(name) {}

    virtual void *as(const simd::Octaword &kind);
    virtual void set(f32 value) = 0;
    virtual f32 get() = 0;
    virtual f32 initialValue() = 0;
    virtual void range(f32 *min, f32 *max, f32 *step) = 0;
    /* Puts the value back into its range; true if it was outside. */
    virtual u8 limit() = 0;
};

extern "C" bool NumericParameter_read(NumericParameter *self, ParameterText *text);

struct FloatParameter : NumericParameter {
    f32 *value;                     /* 0x38 */
    f32 min, max;                   /* 0x3C */
    f32 step;                       /* 0x44: of the input field in the editor */
    f32 initial;                    /* 0x48 */

    FloatParameter() {}
    virtual ~FloatParameter() {}
    FloatParameter(const simd::Octaword &name) : NumericParameter(name) {}
    /* Also gives the value its default. */
    FloatParameter(const simd::Octaword &name, f32 *target, const f32 lowest, const f32 highest, const f32 stepSize,
                   const f32 standard)
        : NumericParameter(name), value(target)
    {
        min = lowest;
        max = highest;
        step = stepSize;
        initial = standard;
        *target = standard;
    }

    virtual s32 columns() { return 1; }
    virtual s32 rows() { return 1; }
    virtual Parameter *at(s32, s32) { return this; }
    virtual s32 read(ParameterText *text) { return NumericParameter_read(this, text); }
    virtual void set(f32 number) { *value = number; }
    virtual f32 get() { return *value; }
    virtual f32 initialValue() { return initial; }
    virtual void range(f32 *lowest, f32 *highest, f32 *stepSize)
    {
        *lowest = min;
        *highest = max;
        *stepSize = step;
    }
    virtual u8 limit()
    {
        f32 *number = value;
        f32 end = min;
        s32 outside = false;
        if (*number < end || (end = max, *number > end)) {
            *number = end;
            outside = true;
        }
        return outside;
    }
};

/* sizeof is 0x50. */

/* A limit of a number that changes with time: value number `index` of a list. */
struct LimitParameter : FloatParameter {
    template <class Values>
    LimitParameter(const simd::Octaword &name, Values *values, s32 index, f32 lowest, f32 highest, f32 stepSize, f32 standard)
        : FloatParameter(name)
    {
        value = &values->limits[index];
        min = lowest;
        max = highest;
        step = stepSize;
        initial = standard;
        *value = standard;
    }
};

struct ByteParameter : NumericParameter {
    u8 *value;                      /* 0x38 */
    u8 min, max;                    /* 0x3C */
    u8 step;                        /* 0x3E */
    u8 initial;                     /* 0x3F */

    ByteParameter() {}
    virtual ~ByteParameter() {}
    ByteParameter(const simd::Octaword &name, u8 *target, const u8 lowest, const u8 highest, const u8 stepSize, const u8 standard)
        : NumericParameter(name), value(target)
    {
        min = lowest;
        max = highest;
        step = stepSize;
        initial = standard;
        *target = standard;
    }

    virtual s32 columns() { return 1; }
    virtual s32 rows() { return 1; }
    virtual Parameter *at(s32, s32) { return this; }
    virtual s32 read(ParameterText *text) { return NumericParameter_read(this, text); }
    virtual void set(f32 number) { *value = (s32)number; }
    virtual f32 get() { return *value; }
    virtual f32 initialValue() { return initial; }
    virtual void range(f32 *lowest, f32 *highest, f32 *stepSize)
    {
        *lowest = min;
        *highest = max;
        *stepSize = step;
    }
    virtual u8 limit()
    {
        u8 *number = value;
        u8 lowest = min, current = *number;
        s32 outside = false;
        if (current < lowest) {
            *number = lowest;
            outside = true;
        } else {
            u8 highest = max;
            if (current > highest) {
                *number = highest;
                outside = true;
            }
        }
        return outside;
    }
};

/* sizeof is 0x40. */

/* The function of a curve as a number from 0 to 5 (EffectCurve_functionOf); in the text it stands by name. */
struct FunctionParameter : NumericParameter {
    EffectCurve *curve;             /* 0x38 */

    FunctionParameter() {}
    FunctionParameter(OnlyName part) : NumericParameter(part) {}
    /* matching device: noinline; in the original it is called although it does nothing. */
    virtual inline ~FunctionParameter() __attribute__((noinline));
    FunctionParameter(const simd::Octaword &name) : NumericParameter(name) {}

    virtual s32 columns() { return 1; }
    virtual s32 rows() { return 1; }
    virtual Parameter *at(s32, s32) { return this; }
    virtual s32 read(ParameterText *text);
    virtual void set(f32 number) { curve->function = EffectCurve_functionOf((s32)number); }
    virtual f32 get() { return EffectCurve_numberOf(curve->function); }
    virtual f32 initialValue() { return 6.0f; }
    virtual void range(f32 *lowest, f32 *highest, f32 *stepSize)
    {
        *lowest = 0.0f;
        *highest = 6.0f;
        *stepSize = 1.0f;
    }
    virtual u8 limit() { return false; }
};

/* In the text: the name of the function, then /x for "rev T", /y for "rev T'", /o for "offset", then a colon. Without a colon
 * the curve is constant; with nothing in front of the colon it is the same as the one before it. */
struct CurveParameter : Parameter {
    ByteParameter switches[3];      /* 0x40: "rev T", "rev T'", "offset" */
    FunctionParameter function;     /* 0x100 */

    CurveParameter();
    CurveParameter &operator=(const CurveParameter &other);
    virtual ~CurveParameter() {}
    CurveParameter(const simd::Octaword &name, EffectCurve *curve);
    template <int number> void setSwitch(const ByteParameter &from);

    /* "Func" */
    static inline const simd::Octaword &kindName();
    virtual inline void *as(const simd::Octaword &kind);
    virtual s32 columns() { return 4; }
    virtual s32 rows() { return 1; }
    virtual Parameter *at(s32, s32 column)
    {
        if (column == 3)
            return &function;
        return &switches[column];
    }
    virtual s32 read(ParameterText *text);
};

/* sizeof is 0x140. */

inline const simd::Octaword &CurveParameter::kindName()
{
    static EffectName own("Func");
    return own;
}

inline void *CurveParameter::as(const simd::Octaword &kind)
{
    return sameKind(kind, kindName()) ? this : 0;
}

/* A table of numbers with a curve for each column. In the text: all curves, then all numbers. */
struct TimeParameter : Parameter {
    TimeParameter() {}
    virtual ~TimeParameter() {}
    TimeParameter(const simd::Octaword &name) : Parameter(name) {}

    virtual s32 read(ParameterText *text);
    virtual CurveParameter *curveOf(s32 column) = 0;
};

struct TimeFloatParameter : TimeParameter {
    TimeFloat *value;               /* 0x38 */
    FloatParameter limits[4];       /* 0x40: "min", "max", "dmin", "dmax" */
    CurveParameter curve[1];        /* 0x180 */

    TimeFloatParameter(const simd::Octaword &name, TimeFloat *target, f32 min, f32 max, f32 step, f32 standard);
    void setFirstLimit(const FloatParameter &from);

    virtual void *as(const simd::Octaword &kind);
    virtual s32 columns() { return 1; }
    virtual s32 rows() { return 4; }
    virtual Parameter *at(s32 row, s32 column) { return &limits[row + column]; }
    virtual CurveParameter *curveOf(s32 column) { return &curve[column]; }
};

/* sizeof is 0x2C0. */

struct TimeVectorParameter : TimeParameter {
    TimeVector *value;              /* 0x38 */
    FloatParameter limits[16];      /* 0x40: "min:X", "min:Y", "min:Z", "min:W", "max:X" ... */
    CurveParameter curve[4];        /* 0x540 */

    /* The range and the step are for x, y and z; w is always between 0 and 1. */
    TimeVectorParameter(const simd::Octaword &name, TimeVector *target, f32 min, f32 max, f32 step, f32 standard);
    void setFirstLimit(const FloatParameter &from);

    virtual void *as(const simd::Octaword &kind);
    virtual s32 columns() { return 4; }
    virtual s32 rows() { return 4; }
    virtual Parameter *at(s32 row, s32 column) { return &limits[row * 4 + column]; }
    virtual CurveParameter *curveOf(s32 column) { return &curve[column]; }
};

/* sizeof is 0xA40. */

/* The same for a color: red, green, blue and alpha between 0 and 2 (1 is the color of the texture), in steps of 1/128. */
struct TimeColorParameter : TimeParameter {
    TimeVector *value;              /* 0x38 */
    FloatParameter limits[16];      /* 0x40: "min:R", "min:G", "min:B", "min:A", "max:R" ... */
    CurveParameter curve[4];        /* 0x540 */

    TimeColorParameter(const simd::Octaword &name, TimeVector *target);
    void setFirstLimit(const FloatParameter &from);

    virtual void *as(const simd::Octaword &kind);
    virtual s32 columns() { return 4; }
    virtual s32 rows() { return 4; }
    virtual Parameter *at(s32 row, s32 column) { return &limits[row * 4 + column]; }
    virtual CurveParameter *curveOf(s32 column) { return &curve[column]; }
};

/* sizeof is 0xA40. */

inline void *NumericParameter::as(const simd::Octaword &kind)
{
    static EffectName own("Numeric");
    return sameKind(kind, own) ? this : 0;
}

/* The name of a limit and its number in the values. */
struct LimitName {
    s32 number;
    const char *name;
};
struct VectorLimitName {
    s32 number;
    const char *name;
    bool isW;           /* its range is 0 to 1 */
};

extern "C" {
extern const LimitName TimeFloatParameter_limits[4];
extern const VectorLimitName TimeVectorParameter_limits[16];
extern const LimitName TimeColorParameter_limits[16];
}

inline void *TimeFloatParameter::as(const simd::Octaword &kind)
{
    static EffectName own("TimeFloat");
    return sameKind(kind, own) ? this : 0;
}

inline void *TimeVectorParameter::as(const simd::Octaword &kind)
{
    static EffectName own("TimeVector");
    return sameKind(kind, own) ? this : 0;
}

inline void TimeColorParameter::setFirstLimit(const FloatParameter &from)
{
    limits[0].name.lo = from.name.lo;
    limits[0].name.hi = from.name.hi;
    limits[0].unknown_30 = from.unknown_30;
    limits[0].unknown_34 = from.unknown_34;
    limits[0].value = from.value;
    limits[0].min = from.min;
    limits[0].max = from.max;
    limits[0].step = from.step;
    limits[0].initial = from.initial;
}

/* matching device: each limit is written as the first one of an object that is moved by i limits. */
inline TimeColorParameter::TimeColorParameter(const simd::Octaword &text, TimeVector *target) : TimeParameter(text), value(target)
{
    for (s32 i = 0; i < 16; i++) {
        u32 shifted = (u32)this + i * sizeof(FloatParameter);
        const LimitName *names = TimeColorParameter_limits;
        const char *limit = (&TimeColorParameter_limits->name)[i * 2];
        ((TimeColorParameter *)shifted)->setFirstLimit(
            LimitParameter(EffectName(limit), target, names[i].number, 0.0f, 2.0f, 1.0f / 128.0f, 1.0f));
    }
    for (s32 i = 0; i < 4; i++)
        curve[i] = CurveParameter(EffectName("func"), &target->curves.lane[i]);
}

inline void *TimeColorParameter::as(const simd::Octaword &kind)
{
    static EffectName own("TimeColor");
    return sameKind(kind, own) ? this : 0;
}

/* A group of settings and, while they are read, its parameters. */
struct ParameterSet {
    struct ParameterList *parameters;       /* 0x04: 0 as soon as the settings are complete */

    ParameterSet();
    virtual ~ParameterSet();
    /* The parameters belong to one set and are not copied with the values. */
    ParameterSet &operator=(const ParameterSet &) { return *this; }
};

extern "C" {
/* The set owns the parameter from now on. */
void ParameterSet_add(ParameterSet *self, Parameter *parameter);
/* Deletes the parameters; the values stay. */
void ParameterSet_clear(ParameterSet *self);
/* Finds the parameter with this name and lets it read the text; 0 if there is none or the text makes no sense. */
s32 ParameterSet_read(ParameterSet *self, const simd::Octaword *name, ParameterText *text);
}

#endif
