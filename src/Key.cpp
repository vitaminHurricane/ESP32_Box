#include <Key.h>

bool count_flag = false;
uint16_t time_cnt = 0;
bool pre1 = true, pre2 = true, pre3 = true;
bool cur1 = true, cur2 = true, cur3 = true;


uint8_t key_state = 0;

void Key_Init(void)
{
    pinMode(12, INPUT_PULLUP);
    pinMode(14, INPUT_PULLUP);
    pinMode(27, INPUT_PULLUP);
}

bool __Key_GetLevel(uint8_t pin_id)
{
	bool statu = digitalRead(pin_id);
	return statu;
}

void Key_GetState(void)
{
	pre1 = cur1, pre2 = cur2, pre3 = cur3;
	cur1 = __Key_GetLevel(14);
	cur2 = __Key_GetLevel(27);
    cur3 = __Key_GetLevel(12);
}

