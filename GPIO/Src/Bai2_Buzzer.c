#include <stdint.h>
#include "stm32f401re.h"
#include "stm32f401re_rcc.h"
#include "stm32f401re_gpio.h"

#define BUZZER_PORT     GPIOC
#define BUZZER_PIN      GPIO_Pin_9
#define BUTTON_B5_PORT  GPIOB
#define BUTTON_B5_PIN   GPIO_Pin_4

void AppInit(void);
void Delay(uint32_t nCount);

int main(void) {
    AppInit();

    uint8_t system_active = 0;  // 0: Tắt, 1: Bật chế độ kêu liên tục
    uint32_t counter = 0;       // Biến đếm thay cho Delay để không treo chip

    // Tắt còi ngay khi khởi động
    GPIO_ResetBits(BUZZER_PORT, BUZZER_PIN);

    while (1) {
        // 1. KIỂM TRA NÚT BẤM B5 LIÊN TỤC (Không dùng Delay lớn ở đây)
        if (GPIO_ReadInputDataBit(BUTTON_B5_PORT, BUTTON_B5_PIN) == 0) {
            Delay(100000); // Chống rung nhanh
            if (GPIO_ReadInputDataBit(BUTTON_B5_PORT, BUTTON_B5_PIN) == 0) {

                system_active = !system_active; // Đảo trạng thái hệ thống

                if (system_active == 0) {
                    GPIO_ResetBits(BUZZER_PORT, BUZZER_PIN); // Tắt còi ngay khi chọn OFF
                }

                // Đợi nhả nút B5
                while (GPIO_ReadInputDataBit(BUTTON_B5_PORT, BUTTON_B5_PIN) == 0);
            }
        }

        // 2. TẠO TIẾNG KÊU LIÊN TỤC BẰNG BIẾN ĐẾM (Để nút nhấn luôn nhạy)
        if (system_active == 1) {
            counter++;

            if (counter < 500) { // Khoảng thời gian Bật
                GPIO_SetBits(BUZZER_PORT, BUZZER_PIN);
            }
            else if (counter < 1000) { // Khoảng thời gian Tắt
                GPIO_ResetBits(BUZZER_PORT, BUZZER_PIN);
            }
            else {
                counter = 0; // Reset vòng lặp kêu
            }
        }
    }
}

void AppInit(void) {
    GPIO_InitTypeDef GPIO_InitStructure;
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB | RCC_AHB1Periph_GPIOC, ENABLE);

    // Cấu hình Còi PC9
    GPIO_InitStructure.GPIO_Pin = BUZZER_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_Init(BUZZER_PORT, &GPIO_InitStructure);

    // Cấu hình Nút B5 PB15
    GPIO_InitStructure.GPIO_Pin = BUTTON_B5_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
    GPIO_Init(BUTTON_B5_PORT, &GPIO_InitStructure);
}

void Delay(uint32_t nCount) {
    while (nCount--) {}
}
