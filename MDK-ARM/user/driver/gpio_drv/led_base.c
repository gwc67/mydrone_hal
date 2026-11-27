#include "led_base.h"
#include "mesc.h"

int led_set_raw(led_base* me, int32_t value) 
{
	CHECKIF(me && me->ops->led_set_raw)
		me->ops->led_set_raw(me, value);
	return 0;
}

int led_set_active(led_base* me, bool active) 
{
	CHECKIF(me && me->ops->led_set_active)
		me->ops->led_set_active(me, active);
	return 0;
}

int led_set_color(led_base* me, uint32_t color) 
{
	CHECKIF(me && me->ops->led_set_color)
		me->ops->led_set_color(me, color);
	return 0;
}
int led_toggle(led_base* me) 
{
	CHECKIF(me && me->ops->led_toggle)
		me->ops->led_toggle(me);
	return 0;
}
