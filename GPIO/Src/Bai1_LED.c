#include <stdint.h>
#include "stm32f401re.h"
#include "stm32f401re_gpio.h"
#include "stm32f401re_rcc.h"

// Macro theo Schematic Nucleo
#define LED_GPIO_PORT           GPIOA
#define LED_GPIO_PIN            GPIO_Pin_5
#define BUTTON_GPIO_PORT        GPIOC
#define BUTTON_GPIO_PIN         GPIO_Pin_13

void AppInitCommon(void);
void Delay(uint32_t nCount);

int main(void) {
    AppInitCommon();

    while (1) {
        // Kiểm tra nút nhấn PC13 (mức 0)
        if (GPIO_ReadInputDataBit(BUTTON_GPIO_PORT, BUTTON_GPIO_PIN) == 0) {
            Delay(500000); // Chống rung

            // Đảo LED PA5
            GPIO_ToggleBits(LED_GPIO_PORT, LED_GPIO_PIN);

            // Chờ nhả nút
            while (GPIO_ReadInputDataBit(BUTTON_GPIO_PORT, BUTTON_GPIO_PIN) == 0);
        }
    }
}

void AppInitCommon(void) {
    GPIO_InitTypeDef GPIO_InitStructure;

    // Cấp xung Clock
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA | RCC_AHB1Periph_GPIOC, ENABLE);

    // Cấu hình LED PA5
    GPIO_InitStructure.GPIO_Pin = LED_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_Init(LED_GPIO_PORT, &GPIO_InitStructure);

    // Cấu hình Nút nhấn PC13
    GPIO_InitStructure.GPIO_Pin = BUTTON_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
    GPIO_Init(BUTTON_GPIO_PORT, &GPIO_InitStructure);
}

void Delay(uint32_t nCount) {
    while (nCount--) {}
}
