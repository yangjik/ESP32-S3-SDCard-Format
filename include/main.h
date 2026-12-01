#include <stdio.h>
#include <stdint.h>

// ----- espidf 헤더------
#include "driver/gpio.h"        // GPIO
#include "driver/spi_master.h"  // SPI 
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "sdmmc_cmd.h"

#include "esp_vfs_fat.h"
// ----------------------

// ----- 초기 테스트 코드 -----
#include "esp32_s3_init_test.h"
// --------------------------

// ----- sd card reader reset -----
#include "sd_reader_modul.h"
// --------------------------------

void esp_tick_delay(uint32_t ms);

#define RESULT_SUCCESS 0
#define RESULT_FAIL 1
