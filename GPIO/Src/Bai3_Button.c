/*
 * Bai3_Button.c
 *
 *  Created on: Feb 2, 2026
 *      Author: levan
 */

#include <stdint.h>
#include "stm32f401re.h"
#include "stm32f401re_rcc.h"
#include "stm32f401re_gpio.h"

/* ================= MACRO ĐỊNH NGHĨA ================= */
#define LED_RED_PORT     GPIOB
#define LED_RED_PIN      GPIO_Pin_13

#define BUTTON_B2_PORT   GPIOB
#define BUTTON_B2_PIN    GPIO_Pin_3

/* ================= HÀM KHAI BÁO ================= */
void AppInit(void);
void Delay(uint32_t nCount);

/* ================= MAIN ================= */
int main(void) {
    AppInit();

    // Tắt LED ban đầu
    GPIO_ResetBits(LED_RED_PORT, LED_RED_PIN);

    while (1) {
        // Kiểm tra nút B2 (PB3)
        if (GPIO_ReadInputDataBit(BUTTON_B2_PORT, BUTTON_B2_PIN) == 0) {
            Delay(100000); // Chống rung

            if (GPIO_ReadInputDataBit(BUTTON_B2_PORT, BUTTON_B2_PIN) == 0) {
                // Đảo trạng thái LED Red
                GPIO_ToggleBits(LED_RED_PORT, LED_RED_PIN);

                // Chờ nhả nút
                while (GPIO_ReadInputDataBit(BUTTON_B2_PORT, BUTTON_B2_PIN) == 0);
            }
        }
    }
}

/* ================= HÀM KHỞI TẠO ================= */
void AppInit(void) {
    GPIO_InitTypeDef GPIO_InitStructure;

    // Cấp clock cho GPIOB
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);

    // Cấu hình LED Red PB13
    GPIO_InitStructure.GPIO_Pin   = LED_RED_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_NOPULL;
    GPIO_Init(LED_RED_PORT, &GPIO_InitStructure);

    // Cấu hình nút B2 PB3
    GPIO_InitStructure.GPIO_Pin  = BUTTON_B2_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
    GPIO_Init(BUTTON_B2_PORT, &GPIO_InitStructure);
}

/* ================= HÀM DELAY ================= */
void Delay(uint32_t nCount) {
    while (nCount--) {}
}

