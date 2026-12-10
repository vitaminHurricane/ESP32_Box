#ifndef __CLOCK_FUC_H
#define __CLOCK_FUC_H
#include <Menu_clock.h>

extern bool clock_warning_flag;
extern char s_buf[8];
extern char min_buf[8];
extern char h_buf[8];

void Stopwatch_Refresh_Label(void);
void Countdown_Refresh_Time(void);
void Countdown_warning(void);
void Clock_shakeoff(void);

#endif
