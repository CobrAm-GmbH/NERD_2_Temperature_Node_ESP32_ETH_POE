#pragma once

#include <stdbool.h>

void sensor_dummy_init(void);
void sensor_dummy_update(void);

float sensor_dummy_get_value(void);
bool sensor_dummy_is_valid(void);
const char *sensor_dummy_get_name(void);
const char *sensor_dummy_get_unit(void);
