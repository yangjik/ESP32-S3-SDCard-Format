#pragma once

#include "main.h"

// ----- ESP32_S3 <-> SD Reader Modul -----
#define ESP32_S3_MOSI   GPIO_NUM_9
#define ESP32_S3_MISO   GPIO_NUM_8
#define ESP32_S3_SCK    GPIO_NUM_7
#define ESP32_S3_CS     GPIO_NUM_6

#define ESP32_S3_MOUNT  "/sdcard"
// ----------------------------------------

#define SPI_BUS_INIT_SUCCESS    0
#define SPI_BUS_INIT_FAIL       1

#define SD_CARD_SUCCESS         0
#define SD_CARD_MOUNT_FAIL      1
#define SD_CARD_RESET_FAIL      3
#define SD_CARD_UNMOUNT_FAIL    5
#define SPI_BUS_FREE_FAIL       7

#define LED_SLOW    0   // 진행 중
#define LED_FAST    1   // Err
#define LED_ON      2   // 포멧 완료
volatile extern uint8_t led_state;

void SPI_Read();
void SPI_Write();
extern "C" uint8_t SD_Reader_Init();    // spi 버스 초기화
extern "C" uint8_t SD_Reader_Connect_Reset();   // 마운트 -> reset -> 마운트해제
extern "C" void SD_State_LED_Blink();   // 스텝별 led
extern "C" bool SD_Card_insert_ckeck();