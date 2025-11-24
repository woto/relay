#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "sdkconfig.h"
#include "driver/gpio.h"

// Определения контактов (GPIO)
#define RELAY_PIN_1 GPIO_NUM_33
#define RELAY_PIN_2 GPIO_NUM_32
#define RELAY_PIN_3 GPIO_NUM_13
#define RELAY_PIN_4 GPIO_NUM_12
#define RELAY_PIN_5 GPIO_NUM_21
#define RELAY_PIN_6 GPIO_NUM_19
#define RELAY_PIN_7 GPIO_NUM_18
#define RELAY_PIN_8 GPIO_NUM_5
#define LED_PIN     GPIO_NUM_25

// Массив для удобного обращения к контактам
static const gpio_num_t relay_pins[] = {
    RELAY_PIN_1, RELAY_PIN_2, RELAY_PIN_3, RELAY_PIN_4,
    RELAY_PIN_5, RELAY_PIN_6, RELAY_PIN_7, RELAY_PIN_8
};
static const int num_relays = sizeof(relay_pins) / sizeof(gpio_num_t);

// Метка для логгирования
static const char *TAG = "RELAY_DEMO";

// Инициализация GPIO (аналог setup())
void gpio_init() {
    // Настройка контактов реле
    for (int i = 0; i < num_relays; i++) {
        gpio_reset_pin(relay_pins[i]); // Сброс пина, отключает JTAG на GPIO 12/13
        gpio_set_direction(relay_pins[i], GPIO_MODE_OUTPUT);
    }
    // Настройка контакта LED
    gpio_reset_pin(LED_PIN);
    gpio_set_direction(LED_PIN, GPIO_MODE_OUTPUT);

    // Выключение всех реле и LED
    for (int i = 0; i < num_relays; i++) {
        gpio_set_level(relay_pins[i], 0); // LOW
    }
    gpio_set_level(LED_PIN, 0); // LOW
}

// Основная задача (аналог setup() - код выполнится один раз)
void app_main(void) {
    ESP_LOGI(TAG, "Приложение запущено. Инициализация GPIO...");
    
    // Инициализация UART для логирования уже происходит при запуске IDF
    // Аналог Serial.begin(115200)

    // Инициализация GPIO
    gpio_init();
    
    vTaskDelay(pdMS_TO_TICKS(100)); // Задержка 100 мс

    ESP_LOGI(TAG, "Запуск демонстрации...");

    // Включение реле по очереди
    for (int i = 0; i < num_relays; i++) {
        ESP_LOGI(TAG, "Включение реле %d (GPIO%d)", i + 1, relay_pins[i]);
        gpio_set_level(relay_pins[i], 1); // HIGH
        vTaskDelay(pdMS_TO_TICKS(500)); // Задержка 500 мс
    }

    // Выключение реле по очереди
    for (int i = 0; i < num_relays; i++) {
        ESP_LOGI(TAG, "Выключение реле %d (GPIO%d)", i + 1, relay_pins[i]);
        gpio_set_level(relay_pins[i], 0); // LOW
        vTaskDelay(pdMS_TO_TICKS(500)); // Задержка 500 мс
    }

    ESP_LOGI(TAG, "Демонстрация завершена. Устройство переходит в бесконечный цикл.");
    
    // В отличие от Arduino, app_main обычно не содержит бесконечный цикл (loop()). 
    // Если код должен выполняться только один раз, его можно оставить как есть.
    // Для бесконечного цикла, можно добавить `while(1)` или создать новую задачу.
}