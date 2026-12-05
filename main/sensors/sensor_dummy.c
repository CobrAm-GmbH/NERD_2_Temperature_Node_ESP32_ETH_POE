#include "sensor_dummy.h"

#include "esp_log.h"

static const char *TAG = "DUMMY_SENSOR";

static float dummy_value = 0.0f;
static bool dummy_valid = false;

void sensor_dummy_init(void)
{
    dummy_value = 0.0f;
    dummy_valid = true;

    ESP_LOGI(TAG, "Dummy sensor initialized");
}

void sensor_dummy_update(void)
{
    // Template placeholder.
    // Replace this module in real nodes with temperature, pressure, flow, etc.
    dummy_value += 1.0f;

    if (dummy_value > 999.0f) {
        dummy_value = 0.0f;
    }

    dummy_valid = true;
}

float sensor_dummy_get_value(void)
{
    return dummy_value;
}

bool sensor_dummy_is_valid(void)
{
    return dummy_valid;
}

const char *sensor_dummy_get_name(void)
{
    return "dummy";
}

const char *sensor_dummy_get_unit(void)
{
    return "count";
}
