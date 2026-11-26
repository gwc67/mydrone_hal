#ifndef __LX_FUN_H
#define __LX_FUN_H

#include "main.h"


bool fc_change_mode(uint8_t new_mode);
bool fc_lock(void);
bool fc_unlock(void);
bool mag_calibrate(void);
bool horizontal_calibrate(void);
bool one_key_land(void);
bool one_key_return_home(void);

#endif