#include "common.h"

typedef struct {
    u8 status, second, minute, hour, reserved, day, month, year;
} Clock;
typedef struct { signed char days[12]; } MonthLengths;
extern const MonthLengths monthLengths __asm__("D_00721840");
void clockToBinary(Clock *) __asm__("func_003C4E00");
void clockToBcd(Clock *) __asm__("func_003C4E68");
int sceScfGetTimeZone(void);
int sceScfGetSummerTime(void);

void adddate(Clock *clock)
{
    int day = clock->day + 1;
    int year = clock->year;
    MonthLengths lengths = monthLengths;
    clock->day = day;
    if ((year & 3) == 0)
        lengths.days[1] = 29;
    if (clock->day > lengths.days[clock->month - 1]) {
        clock->day = 1;
        if (++clock->month == 13) {
            if (clock->year == 99)
                clock->year = 0;
            else
                ++clock->year;
            clock->month = 1;
        }
    }
}

void subdate(Clock *clock)
{
    int day = clock->day - 1;
    int year = clock->year;
    MonthLengths lengths = monthLengths;
    clock->day = day;
    if ((year & 3) == 0)
        lengths.days[1] = 29;
    if (!clock->day) {
        if (!--clock->month) {
            if (!clock->year)
                clock->year = 99;
            else
                --clock->year;
            clock->month = 12;
        }
        clock->day = lengths.days[clock->month - 1];
    }
}

void addHour(Clock *clock) __asm__("func_003C5030");
void addHour(Clock *clock)
{
    int next = clock->hour + 1;
    clock->hour = next;
    if (clock->hour == 24) {
        clock->hour = 0;
        adddate(clock);
    }
}

void subHour(Clock *clock) __asm__("func_003C5060");
void subHour(Clock *clock)
{
    if (clock->hour == 0) {
        clock->hour = 23;
        subdate(clock);
    } else {
        --clock->hour;
    }
}

void AdjustTime(Clock *clock, int offset)
{
    int currentMinute;
    int minutes;
    clockToBinary(clock);
    currentMinute = clock->minute;
    minutes = currentMinute + offset;
    if (minutes >= 0) {
        while (minutes >= 60) {
            minutes -= 60;
            addHour(clock);
        }
    } else {
        while (minutes < 0) {
            minutes += 60;
            subHour(clock);
        }
    }
    clock->minute = minutes;
    clockToBcd(clock);
}

void func_003C5118(Clock *clock)
{
    /* The console RTC uses Japan Standard Time. */
    AdjustTime(clock, -540);
}

void sceScfGetLocalTimefromRTC(Clock *clock)
{
    int zone = sceScfGetTimeZone();
    int daylight = sceScfGetSummerTime() * 60 - 540;
    __asm__("" : "+r"(daylight));
    AdjustTime(clock, zone + daylight);
}
