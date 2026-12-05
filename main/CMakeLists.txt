idf_component_register(
    SRCS
        "sensor_template.c"
        "sensors/sensor_dummy.c"
    INCLUDE_DIRS
        "."
        "sensors"
    REQUIRES
        esp_eth
        esp_event
        esp_netif
        esp_http_server
        driver
)

