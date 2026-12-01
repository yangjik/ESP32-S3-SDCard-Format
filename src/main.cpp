#include "main.h"


void esp_tick_delay(uint32_t ms){

    TickType_t ms_tick = pdMS_TO_TICKS(ms); // ms -> tick 으로 변경

    vTaskDelay(ms_tick);
}

void LED_TASK(void *pvParameters){
    while (1){
        SD_State_LED_Blink();
    }
}

void SD_Reset_TASK(void *pvParameters){
    
    uint32_t delay_ms = 500;
    bool reset_state = false;

    while (1){        
        if (reset_state == false){
            uint8_t result = SD_Reader_Connect_Reset();

            if (result == SD_CARD_SUCCESS){
                reset_state = true;
            }
        }
        else{
            // sd카드 확인 제거되었는지
            bool insert_result = SD_Card_insert_ckeck();

            if(insert_result == false){
                reset_state = false;
            }
        }

        esp_tick_delay(delay_ms);
    }
    
}

extern "C" void app_main()
{

    printf("[Test User Led] start!!\n");
    gpio_reset_pin(GPIO_NUM_21);
    // on
    gpio_set_direction(GPIO_NUM_21, GPIO_MODE_OUTPUT);

    uint8_t result = SD_Reader_Init();

    // (함수포인터, 테스크이름, 스택크기_byte, 함수 파라미터, 우선순위_숫자클수록 우선권, 테스크핸들러)
    xTaskCreate(LED_TASK, "LED_Task", 2048, nullptr, 4, nullptr);
    xTaskCreate(SD_Reset_TASK, "SD_Reset_TASK", 4096, nullptr, 5, nullptr);

}