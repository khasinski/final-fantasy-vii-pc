//! PSYQ=3.6 CC1=2.6.3 COMM=true

#include "region.h"
#include "run_time.h"
#include "prims.h"
#include <libgte.h>
#include <libgpu.h>

#if defined(SNOW_PAL) || defined(SNOW_SECOND_COURSE)
#define SNOW_TIMER_STEP
#endif

void SnowInitHud(void) { SetDrawMode(&g_SnowHudMode, 1, 0, GetTPage(0, 0, 0x180, 0x100), NULL); }

#ifdef SNOW_TIMER_STEP
// Advances the clock. The step has a decimal digit in every four bits.
SnowTime SnowTickTimer(SnowTime time, u16 step) {
    u16 digit;

    digit = time.digits.tenThousandths + (step & 0xF);
    step >>= 4;
    if (digit >= 10) {
        digit -= 10;
        step++;
    }
    time.digits.tenThousandths = digit;
    digit = time.digits.thousandths + (step & 0xF);
    step >>= 4;
    if (digit >= 10) {
        digit -= 10;
        step++;
    }
    time.digits.thousandths = digit;
    time.digits.hundredths += step;
#else
// Advances the clock by a sixtieth of a second.
SnowTime SnowTickTimer(SnowTime time) {
    u32 digit;
    s32 carry;

    digit = time.digits.tenThousandths + 7;
    if (digit >= 10) {
        digit -= 10;
        carry = 7;
    } else {
        carry = 6;
    }
    time.digits.tenThousandths = digit;
    digit = time.digits.thousandths + carry;
    carry = 1;
    if (digit >= 10) {
        digit -= 10;
        carry = 2;
    }
    time.digits.thousandths = digit;
    time.digits.hundredths += carry;
#endif
    if (time.digits.hundredths >= 10) {
        time.digits.hundredths -= 10;
        time.digits.tenths++;
        if (time.digits.tenths >= 10) {
            time.digits.tenths -= 10;
            time.digits.seconds++;
            if (time.digits.seconds >= 10) {
                time.digits.seconds -= 10;
                time.digits.tensOfSeconds++;
                if (time.digits.tensOfSeconds >= 6) {
                    time.digits.tensOfSeconds -= 6;
                    time.digits.minutes++;
                    if (time.digits.minutes >= 10) {
                        time.digits.minutes -= 10;
                        time.digits.tensOfMinutes++;
                        if (time.digits.tensOfMinutes >= 10) {
#ifdef SNOW_TIMER_STEP
                            time.value = 0x99999999;
#else
                            time.digits.tensOfMinutes = 0;
#endif
                        }
                    }
                }
            }
        }
    }
    return time;
}
