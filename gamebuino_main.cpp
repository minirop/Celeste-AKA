#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "soc/soc_caps.h"
#include "esp_log.h"
#include "esp_chip_info.h"
#include "esp_flash.h"
#include "esp_psram.h"
#include "common.h"

// Librairies matérielles
#include "lib/expander.h"
#include "lib/LCD.h"
#include "lib/graphics_basic.h"
#include "lib/audio.h"
#include "lib/audio_basic.h"

#include "game.h"

static void delay(uint32_t u32_ms)
{
    vTaskDelay(u32_ms / portTICK_PERIOD_MS);
}

extern "C" void app_main(void)
{
    printf("\n***\nGamebuino 3 starting ...\n");

    // Initialisation matériel
    lcd_init_pwm();
    lcd_update_pwm(64); // luminosité 50 %
    adc_init();
    expander_init();
    LCD_init();

    // Initialisation audio
    audio_init();
    audio_set_volume(128); // volume 50 %

    Game game;
    game.init();

    while (true)
    {
        game.update();
        game.draw();
        delay(25);
    }
}
