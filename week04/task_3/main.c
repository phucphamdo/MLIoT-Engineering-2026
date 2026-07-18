#include "stm32f1xx_hal.h"

// Bắt buộc phải có để hàm HAL_Delay() hoạt động
void SysTick_Handler(void)
{
    HAL_IncTick();
}

void assert_failed(uint8_t *file, uint32_t line)
{
    while (1)
        ;
}

int main(void)
{
    HAL_Init();

    // Bật APB2 Clock cho Port C trước
    __HAL_RCC_GPIOC_CLK_ENABLE();

    // Cấu hình thanh ghi chế độ cho PC13 làm Output Push-Pull
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = GPIO_PIN_13;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

    //  Vòng lặp điều khiển LED nhấp nháy chu kỳ 1s (500ms Sáng, 500ms Tắt)
    while (1)
    {
        HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13);
        HAL_Delay(500);
    }
}