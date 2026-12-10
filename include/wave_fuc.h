#ifndef __WAVE_FUC_H
#define __WAVE_FUC_H
#include <Menu_wave.h>

#define PWM_CH      0
#define PWM_PIN     15

#define ADC_PIN         2
#define BAT_ADC_PIN     35

extern bool adc_flag;

void PWM_DutySet(uint8_t index);
void PWM_Start(void);
void PWM_Stop(void);
void ADC_Draw(void);

#endif
