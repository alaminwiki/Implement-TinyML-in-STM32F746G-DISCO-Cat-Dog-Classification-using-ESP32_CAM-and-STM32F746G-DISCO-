#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "driver/uart.h"
#include "esp_camera.h"

// AI-Thinker ESP32-CAM Pin Configuration
#define PWDN_GPIO_NUM     32
#define RESET_GPIO_NUM    -1
#define XCLK_GPIO_NUM      0
#define SIOD_GPIO_NUM     26
#define SIOC_GPIO_NUM     27
#define Y9_GPIO_NUM       35
#define Y8_GPIO_NUM       34
#define Y7_GPIO_NUM       39
#define Y6_GPIO_NUM       36
#define Y5_GPIO_NUM       21
#define Y4_GPIO_NUM       19
#define Y3_GPIO_NUM       18
#define Y2_GPIO_NUM        5
#define VSYNC_GPIO_NUM    25
#define HREF_GPIO_NUM     23
#define PCLK_GPIO_NUM     22

// --- Define Flash LED Pin ---
#define FLASH_LED_PIN      4

// UART Configuration
#define UART_PORT_NUM      UART_NUM_0
#define BUF_SIZE           1024

void app_main(void) {
    // Configure UART (Replaces Serial.begin)
    uart_config_t uart_config = {
        .baud_rate = 115200,
        .data_bits = UART_DATA_8_BITS,
        .parity    = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_APB,
    };
    uart_driver_install(UART_PORT_NUM, BUF_SIZE * 2, 0, 0, NULL, 0);
    uart_param_config(UART_PORT_NUM, &uart_config);
    uart_set_pin(UART_PORT_NUM, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);

    // Configure Flash LED (Replaces pinMode and digitalWrite)
    gpio_reset_pin(FLASH_LED_PIN);
    gpio_set_direction(FLASH_LED_PIN, GPIO_MODE_OUTPUT);
    gpio_set_level(FLASH_LED_PIN, 0); // Ensure it starts OFF

    camera_config_t config;
    config.ledc_channel = LEDC_CHANNEL_0;
    config.ledc_timer   = LEDC_TIMER_0;
    config.pin_d0       = Y2_GPIO_NUM;
    config.pin_d1       = Y3_GPIO_NUM;
    config.pin_d2       = Y4_GPIO_NUM;
    config.pin_d3       = Y5_GPIO_NUM;
    config.pin_d4       = Y6_GPIO_NUM;
    config.pin_d5       = Y7_GPIO_NUM;
    config.pin_d6       = Y8_GPIO_NUM;
    config.pin_d7       = Y9_GPIO_NUM;
    config.pin_xclk     = XCLK_GPIO_NUM;
    config.pin_pclk     = PCLK_GPIO_NUM;
    config.pin_vsync    = VSYNC_GPIO_NUM;
    config.pin_href     = HREF_GPIO_NUM;
    config.pin_sccb_sda = SIOD_GPIO_NUM;
    config.pin_sccb_scl = SIOC_GPIO_NUM;
    config.pin_pwdn     = PWDN_GPIO_NUM;
    config.pin_reset    = RESET_GPIO_NUM;
    config.xclk_freq_hz = 20000000;
    config.pixel_format = PIXFORMAT_JPEG;
    
    config.frame_size   = FRAMESIZE_QVGA; // 320x240
    config.jpeg_quality = 12; 
    config.fb_count     = 1;

    if (esp_camera_init(&config) != ESP_OK) {
        return;
    }

    uint8_t cmd;
    
    // Equivalent to loop()
    while (1) {
        // Read 1 byte from UART (Replaces Serial.available and Serial.read)
        int len = uart_read_bytes(UART_PORT_NUM, &cmd, 1, 20 / portTICK_PERIOD_MS);
        
        if (len > 0) {
            // Wait for the 'C' trigger from the STM32
            if (cmd == 'C') {
                
                // 1. Turn ON Flash
                // gpio_set_level(FLASH_LED_PIN, 1);
                
                // 2. Wait for the sensor's auto-exposure to adjust to the bright light
                vTaskDelay(250 / portTICK_PERIOD_MS); 
                
                // 3. Flush the stale unlit frame out of the DMA buffer
                camera_fb_t *fb_stale = esp_camera_fb_get();
                if (fb_stale) {
                    esp_camera_fb_return(fb_stale);
                }

                // 4. Grab the real, perfectly lit frame
                camera_fb_t *fb = esp_camera_fb_get();
                
                // 5. Turn OFF Flash immediately to save power
                // gpio_set_level(FLASH_LED_PIN, 0);

                if (!fb) continue;

                // Send the Sync Header for the STM32 to lock onto (Replaces Serial.write)
                uint8_t header[2] = {0xAA, 0x55};
                uart_write_bytes(UART_PORT_NUM, (const char*)header, 2);

                // Send the Payload Length (4 bytes)
                uint32_t payload_len = fb->len;
                uart_write_bytes(UART_PORT_NUM, (const char*)&payload_len, 4);
                
                // Send the actual JPEG data array
                uart_write_bytes(UART_PORT_NUM, (const char*)fb->buf, fb->len);

                // Return the buffer back to the camera driver
                esp_camera_fb_return(fb);
            }
        }
    }
}