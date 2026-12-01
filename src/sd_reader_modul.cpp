#include "sd_reader_modul.h"

static esp_vfs_fat_sdmmc_mount_config_t mount_config = {};
static sdmmc_card_t *card;
const char mount_point[] = ESP32_S3_MOUNT;
static sdmmc_host_t host = SDSPI_HOST_DEFAULT();
volatile uint8_t led_state = 0;

extern "C" uint8_t SD_Reader_Init(){

    esp_err_t result;

    esp_log_level_set("gpio", ESP_LOG_ERROR);

    mount_config.format_if_mount_failed = true; // 마운트시 에러뜨면 그냥 포멧 시켜버리기 (ex_ 카드 망가졌을때)
    mount_config.max_files  = 5;
    mount_config.allocation_unit_size = 64 * 1024;  // 32GB도 되면서 64GB ~ 128GB까지 됨

    // sd 카드 속도 지정
    host.max_freq_khz = 20000;  // default : 20MHz / range : 400kHz ~ 20MHz
    host.unaligned_multi_block_rw_max_chunk_size = 8;
    host.slot = SPI2_HOST;

    spi_bus_config_t bus_config = {};
    bus_config.miso_io_num = ESP32_S3_MISO;
    bus_config.mosi_io_num = ESP32_S3_MOSI;
    bus_config.sclk_io_num = ESP32_S3_SCK;
    bus_config.quadwp_io_num = -1;
    bus_config.quadhd_io_num = -1;
    bus_config.max_transfer_sz = 4000;

    result = spi_bus_initialize(static_cast<spi_host_device_t>(host.slot), &bus_config, SDSPI_DEFAULT_DMA);

    if(result != ESP_OK){
        printf("[SD Reader] SPI BUS init Fail....\r\n");
        return SPI_BUS_INIT_FAIL;
    }else{
        printf("[SD Reader] SPI BUS init Success!!\r\n");
        return SPI_BUS_INIT_SUCCESS;
    }
}

extern "C" uint8_t SD_Reader_Connect_Reset(){

    esp_err_t result;

    sdspi_device_config_t slot_config = SDSPI_DEVICE_CONFIG_DEFAULT();
    slot_config.gpio_cs = ESP32_S3_CS;
    slot_config.host_id = static_cast<spi_host_device_t>(host.slot);

    // esp 로그 없애기 <- 타임아웃 그런 에러
    esp_log_level_set("vfs_fat_sdmmc", ESP_LOG_NONE);

    // 마운트
    result = esp_vfs_fat_sdspi_mount(mount_point, &host, &slot_config, &mount_config, &card);

    // 밑에 동작하면 다시 로그 보임
    esp_log_level_set("vfs_fat_sdmmc", ESP_LOG_WARN);

    if (result != ESP_OK){
 
        printf("[SD Reader] Mount Fail...\r\n");
 
        led_state = LED_FAST;

        return SD_CARD_MOUNT_FAIL;
    }else{
        led_state = LED_SLOW;
    }

    esp_tick_delay(500);

    // 포멧
    esp_err_t format_result = esp_vfs_fat_sdcard_format(mount_point, card);
    
    if (format_result != ESP_OK){
        
        printf("[SD Reader] Reset Fail....\r\n");
        
        result = esp_vfs_fat_sdcard_unmount(mount_point, card);
        card = nullptr;
        led_state = LED_FAST;

        return SD_CARD_RESET_FAIL;
    }

    printf("[SD Reader] Reset Success!!!!!\r\n");

    led_state = LED_ON;

    return SD_CARD_SUCCESS;
}

extern "C" bool SD_Card_insert_ckeck(){

    if (card == nullptr){
        led_state = LED_SLOW;
        
        return false;
    }

    if (sdmmc_get_status(card) == ESP_OK){
        return true;
    }

    esp_err_t result = esp_vfs_fat_sdcard_unmount(mount_point, card);
    card = nullptr;

    led_state = LED_SLOW;
    return false;   // 없음

}

extern "C" void SD_State_LED_Blink(){

    uint32_t delay_ms = 0;

    switch (led_state){
        
        case LED_SLOW:
            
            delay_ms = 1000;

            gpio_set_level(GPIO_NUM_21, 0); // ON

            esp_tick_delay(delay_ms);

            gpio_set_level(GPIO_NUM_21, 1); // OFF

            esp_tick_delay(delay_ms);

            break;
            
        case LED_FAST:
            delay_ms = 100;

            gpio_set_level(GPIO_NUM_21, 0); // ON

            esp_tick_delay(delay_ms);

            gpio_set_level(GPIO_NUM_21, 1); // OFF

            esp_tick_delay(delay_ms);
            break;

        case LED_ON:

            delay_ms = 500;

            gpio_set_level(GPIO_NUM_21, 0); // ON
            esp_tick_delay(delay_ms);

            break;
    }
}

