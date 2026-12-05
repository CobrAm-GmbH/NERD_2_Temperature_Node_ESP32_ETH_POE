#pragma once

// ============================================================
// NERD S3 Sensor Template Configuration
// ESP-IDF 5.5.4 - ESP32-S3 - native W5500 support
// ============================================================

// -------------------- Node identity --------------------

#define NODE_NAME               "nerd-s3-temperature-node"
#define NODE_TYPE               "temperature"

// -------------------- Static IP configuration --------------------

#define NODE_IP_1               192
#define NODE_IP_2               168
#define NODE_IP_3               0
#define NODE_IP_4               83

#define NODE_GW_1               192
#define NODE_GW_2               168
#define NODE_GW_3               0
#define NODE_GW_4               1

#define NODE_NETMASK_1          255
#define NODE_NETMASK_2          255
#define NODE_NETMASK_3          255
#define NODE_NETMASK_4          0

// Locally administered MAC address.
// Last byte should normally follow the node IP last byte.
#define NODE_MAC_0              0x02
#define NODE_MAC_1              0x23
#define NODE_MAC_2              0x45
#define NODE_MAC_3              0x67
#define NODE_MAC_4              0x89
#define NODE_MAC_5              0x83

// -------------------- W5500 Ethernet pins --------------------

#define W5500_MISO_PIN          12
#define W5500_MOSI_PIN          11
#define W5500_SCLK_PIN          13
#define W5500_CS_PIN            14
#define W5500_RST_PIN           9
#define W5500_INT_PIN           10
#define W5500_SPI_HOST          SPI2_HOST

// -------------------- Runtime --------------------

#define SENSOR_UPDATE_INTERVAL_MS   1000
