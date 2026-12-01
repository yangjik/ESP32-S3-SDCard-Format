#include "esp32_s3_init_test.h"

// led 1초마다 blink

TEST_ESP32_S3_CODE::TEST_ESP32_S3_CODE(){

    printf("[Test User Led] start!!\n");
    gpio_reset_pin(GPIO_NUM_21);
    // on
    gpio_set_direction(GPIO_NUM_21, GPIO_MODE_OUTPUT);
    gpio_set_level(GPIO_NUM_21, led_state);
    
}

uint8_t TEST_ESP32_S3_CODE::GPIO21_User_LED_Control_Test(){

    // led_state 1 : 꺼짐 / led_state 0 : 켜짐
    // GPIO_21 == Active low

    uint32_t delay_ms = 5000;
    
    if (led_state == 0){
        led_state = 1;
        gpio_set_level(GPIO_NUM_21, led_state);
        printf("[Test User Led] Off [%d]\n", led_state);
    }
    else{
        led_state = 0;
        gpio_set_level(GPIO_NUM_21, led_state);
        printf("[Test User Led] On [%d]\n", led_state);
    }

    esp_tick_delay(delay_ms);

    return RESULT_SUCCESS;
}