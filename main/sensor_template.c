// NERD S3 Sensor Template
// ESP-IDF 5.5.4
// ESP32-S3 + W5500 Ethernet + static IP + HTTP /status
//
// This is a clean template for future N.E.R.D. sensor nodes.
// Do not add sensor-specific logic here.
// Put sensor-specific code in main/sensors/.

#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "driver/spi_master.h"

#include "driver/gpio.h"

#include "esp_event.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "esp_eth.h"
#include "esp_eth_mac_spi.h"
#include "esp_http_server.h"

#include "lwip/ip4_addr.h"

#include "sensor_config.h"
#include "sensors/sensor_dummy.h"

static const char *TAG = "NERD_TEMPLATE";

static bool eth_ready = false;
static httpd_handle_t http_server = NULL;

// -------------------- HTTP status --------------------

static esp_err_t status_handler(httpd_req_t *req)
{
    char json[512];

    snprintf(json, sizeof(json),
        "{"
            "\"node\":\"%s\","
            "\"type\":\"%s\","
            "\"ok\":true,"
            "\"eth\":%s,"
            "\"ip\":\"%d.%d.%d.%d\","
            "\"sensor\":{"
                "\"name\":\"%s\","
                "\"value\":%.2f,"
                "\"unit\":\"%s\","
                "\"valid\":%s"
            "}"
        "}",
        NODE_NAME,
        NODE_TYPE,
        eth_ready ? "true" : "false",
        NODE_IP_1, NODE_IP_2, NODE_IP_3, NODE_IP_4,
        sensor_dummy_get_name(),
        sensor_dummy_get_value(),
        sensor_dummy_get_unit(),
        sensor_dummy_is_valid() ? "true" : "false"
    );

    httpd_resp_set_type(req, "application/json");
    return httpd_resp_sendstr(req, json);
}

static void start_http_server(void)
{
    httpd_config_t config = HTTPD_DEFAULT_CONFIG();
    config.server_port = 80;
    config.max_uri_handlers = 4;

    ESP_ERROR_CHECK(httpd_start(&http_server, &config));

    httpd_uri_t status_uri = {
        .uri = "/status",
        .method = HTTP_GET,
        .handler = status_handler,
        .user_ctx = NULL
    };

    ESP_ERROR_CHECK(httpd_register_uri_handler(http_server, &status_uri));

    ESP_LOGI(TAG, "HTTP server started on port %d", config.server_port);
}

// -------------------- Ethernet event handlers --------------------

static void eth_event_handler(void *arg, esp_event_base_t event_base,
                              int32_t event_id, void *event_data)
{
    switch (event_id) {
        case ETHERNET_EVENT_CONNECTED:
            ESP_LOGI(TAG, "Ethernet connected");
            break;

        case ETHERNET_EVENT_DISCONNECTED:
            ESP_LOGW(TAG, "Ethernet disconnected");
            eth_ready = false;
            break;

        case ETHERNET_EVENT_START:
            ESP_LOGI(TAG, "Ethernet started");
            break;

        case ETHERNET_EVENT_STOP:
            ESP_LOGW(TAG, "Ethernet stopped");
            eth_ready = false;
            break;

        default:
            ESP_LOGI(TAG, "Ethernet event: %" PRId32, event_id);
            break;
    }
}

static void got_ip_event_handler(void *arg, esp_event_base_t event_base,
                                 int32_t event_id, void *event_data)
{
    ip_event_got_ip_t *event = (ip_event_got_ip_t *)event_data;
    eth_ready = true;

    ESP_LOGI(TAG, "Ethernet got IP: " IPSTR, IP2STR(&event->ip_info.ip));
    ESP_LOGI(TAG, "Status URL: http://" IPSTR "/status", IP2STR(&event->ip_info.ip));
}

// -------------------- W5500 Ethernet --------------------

static void init_w5500_ethernet(void)
{
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());

    esp_netif_config_t netif_cfg = ESP_NETIF_DEFAULT_ETH();
    esp_netif_t *eth_netif = esp_netif_new(&netif_cfg);
    ESP_ERROR_CHECK(eth_netif == NULL ? ESP_FAIL : ESP_OK);

    spi_bus_config_t buscfg = {
        .miso_io_num = W5500_MISO_PIN,
        .mosi_io_num = W5500_MOSI_PIN,
        .sclk_io_num = W5500_SCLK_PIN,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
    };

    ESP_ERROR_CHECK(spi_bus_initialize(W5500_SPI_HOST, &buscfg, SPI_DMA_CH_AUTO));

    spi_device_interface_config_t devcfg = {
        .mode = 0,
        .clock_speed_hz = 20 * 1000 * 1000,
        .spics_io_num = W5500_CS_PIN,
        .queue_size = 20,
    };

    eth_w5500_config_t w5500_config =
        ETH_W5500_DEFAULT_CONFIG(W5500_SPI_HOST, &devcfg);

    w5500_config.int_gpio_num = W5500_INT_PIN;

    eth_mac_config_t mac_config = ETH_MAC_DEFAULT_CONFIG();
    eth_phy_config_t phy_config = ETH_PHY_DEFAULT_CONFIG();
    phy_config.reset_gpio_num = W5500_RST_PIN;

    esp_eth_mac_t *mac = esp_eth_mac_new_w5500(&w5500_config, &mac_config);
    esp_eth_phy_t *phy = esp_eth_phy_new_w5500(&phy_config);

    esp_eth_config_t eth_config = ETH_DEFAULT_CONFIG(mac, phy);

    esp_eth_handle_t eth_handle = NULL;
    ESP_ERROR_CHECK(esp_eth_driver_install(&eth_config, &eth_handle));

    uint8_t mac_addr[6] = {
        NODE_MAC_0,
        NODE_MAC_1,
        NODE_MAC_2,
        NODE_MAC_3,
        NODE_MAC_4,
        NODE_MAC_5
    };

    ESP_ERROR_CHECK(esp_eth_ioctl(eth_handle, ETH_CMD_S_MAC_ADDR, mac_addr));

    ESP_ERROR_CHECK(esp_netif_attach(
        eth_netif,
        esp_eth_new_netif_glue(eth_handle)));

    esp_netif_ip_info_t ip_info;

    IP4_ADDR(&ip_info.ip,      NODE_IP_1, NODE_IP_2, NODE_IP_3, NODE_IP_4);
    IP4_ADDR(&ip_info.gw,      NODE_GW_1, NODE_GW_2, NODE_GW_3, NODE_GW_4);
    IP4_ADDR(&ip_info.netmask, NODE_NETMASK_1, NODE_NETMASK_2, NODE_NETMASK_3, NODE_NETMASK_4);

    ESP_ERROR_CHECK(esp_netif_dhcpc_stop(eth_netif));
    ESP_ERROR_CHECK(esp_netif_set_ip_info(eth_netif, &ip_info));

    ESP_LOGI(TAG, "Static IP configured: " IPSTR, IP2STR(&ip_info.ip));

    ESP_ERROR_CHECK(esp_event_handler_register(
        ETH_EVENT,
        ESP_EVENT_ANY_ID,
        &eth_event_handler,
        NULL));

    ESP_ERROR_CHECK(esp_event_handler_register(
        IP_EVENT,
        IP_EVENT_ETH_GOT_IP,
        &got_ip_event_handler,
        NULL));

    ESP_ERROR_CHECK(esp_eth_start(eth_handle));
}

// -------------------- Application --------------------

void app_main(void)
{
    printf("\nNERD S3 SENSOR TEMPLATE - W5500 HTTP STATUS\n");

    ESP_ERROR_CHECK(gpio_install_isr_service(0));

    sensor_dummy_init();

    init_w5500_ethernet();
    start_http_server();

    while (1) {
        sensor_dummy_update();

        ESP_LOGI(TAG,
                 "alive node=%s eth=%s sensor=%s value=%.2f %s valid=%s",
                 NODE_NAME,
                 eth_ready ? "true" : "false",
                 sensor_dummy_get_name(),
                 sensor_dummy_get_value(),
                 sensor_dummy_get_unit(),
                 sensor_dummy_is_valid() ? "true" : "false");

        vTaskDelay(pdMS_TO_TICKS(SENSOR_UPDATE_INTERVAL_MS));
    }
}
