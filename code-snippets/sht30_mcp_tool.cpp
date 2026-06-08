```cpp
// 本文件记录本人在 boards/bread-compact-wifi/compact_wifi_board.cc 中新增的 SHT30 + MCP 工具相关代码。
// 原项目完整源码请参考 xiaozhi-esp32。
// 本片段仅用于展示二次开发思路。

#include <driver/i2c_master.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <esp_log.h>
#include <string>

bool ReadSht30(float& temperature, float& humidity) {
    constexpr uint8_t SHT30_ADDR = 0x45;

    esp_err_t ret = i2c_master_probe(display_i2c_bus_, SHT30_ADDR, 1000);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "SHT30 probe failed at 0x45: %s", esp_err_to_name(ret));
        return false;
    }

    i2c_master_dev_handle_t sht30_handle = nullptr;

    i2c_device_config_t dev_cfg = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = SHT30_ADDR,
        .scl_speed_hz = 100 * 1000,
    };

    ret = i2c_master_bus_add_device(display_i2c_bus_, &dev_cfg, &sht30_handle);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "SHT30 add device failed: %s", esp_err_to_name(ret));
        return false;
    }

    uint8_t cmd[2] = {0x2C, 0x06};

    ret = i2c_master_transmit(sht30_handle, cmd, sizeof(cmd), 1000);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "SHT30 send measure command failed: %s", esp_err_to_name(ret));
        return false;
    }

    vTaskDelay(pdMS_TO_TICKS(20));

    uint8_t data[6] = {0};

    ret = i2c_master_receive(sht30_handle, data, sizeof(data), 1000);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "SHT30 read data failed: %s", esp_err_to_name(ret));
        return false;
    }

    uint16_t raw_temp = (data[0] << 8) | data[1];
    uint16_t raw_humi = (data[3] << 8) | data[4];

    temperature = -45.0f + 175.0f * raw_temp / 65535.0f;
    humidity = 100.0f * raw_humi / 65535.0f;

    ESP_LOGI(TAG, "SHT30 temperature: %.2f C, humidity: %.2f %%", temperature, humidity);

    return true;
}

void TestSht30Once() {
    ESP_LOGI(TAG, "SHT30 test start");

    vTaskDelay(pdMS_TO_TICKS(1000));

    float temperature = 0.0f;
    float humidity = 0.0f;

    if (!ReadSht30(temperature, humidity)) {
        ESP_LOGE(TAG, "SHT30 test failed");
        return;
    }

    ESP_LOGI(TAG, "SHT30 test OK: %.2f C, %.2f %%", temperature, humidity);
}

void InitializeTools() {
    static LampController lamp(LAMP_GPIO);

    TestSht30Once();

    auto& mcp_server = McpServer::GetInstance();

    mcp_server.AddTool(
        "self.sht30.get_env",
        "Get current temperature and humidity from SHT30 sensor. Returns temperature in Celsius and humidity percentage.",
        PropertyList(),
        [this](const PropertyList& properties) -> ReturnValue {
            float temperature = 0.0f;
            float humidity = 0.0f;

            if (!ReadSht30(temperature, humidity)) {
                return "{\"success\": false, \"error\": \"failed to read SHT30 sensor\"}";
            }

            char result[128];
            snprintf(result, sizeof(result),
                     "{\"success\": true, \"temperature\": %.2f, \"humidity\": %.2f}",
                     temperature, humidity);

            return std::string(result);
        }
    );
}
```
