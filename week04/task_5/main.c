#include "stm32f1xx_hal.h"

// Bộ đếm ngắt bắt buộc để các hàm HAL_Delay() hoạt động
void SysTick_Handler(void)
{
    HAL_IncTick();
}

void assert_failed(uint8_t *file, uint32_t line)
{
    while (1)
        ;
}

// Hàm dùng chung để khóa chương trình chờ người dùng nhả phím (Chống giữ phím)
void wait_for_key_release(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin)
{
    while (HAL_GPIO_ReadPin(GPIOx, GPIO_Pin) == GPIO_PIN_RESET)
    {
        // Chờ buông tay...
    }
    HAL_Delay(20); // Chống dội lúc nhả phím cơ khí
}

int main(void)
{
    // Khởi tạo cấu trúc nền tảng HAL
    HAL_Init();

    // 1. RÀNG BUỘC KỸ THUẬT: Bật APB2 Clock cho Port A và Port C trước khi cấu hình
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();

    GPIO_InitTypeDef GPIO_InitStruct = {0};

    // 2. Cấu hình chân LED độc lập (PC13) làm Digital Output Push-Pull
    GPIO_InitStruct.Pin = GPIO_PIN_13;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

    // 3. Cấu hình 2 chân HÀNG (PA1, PA2) làm Digital Output Push-Pull
    GPIO_InitStruct.Pin = GPIO_PIN_1 | GPIO_PIN_2;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    // 4. Cấu hình 2 chân CỘT (PA3, PA4) làm Digital Input Pull-up
    GPIO_InitStruct.Pin = GPIO_PIN_3 | GPIO_PIN_4;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    // Trạng thái ban đầu: Đưa 2 hàng lên mức 1, tắt LED PC13 (Mức 1 là tắt)
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1 | GPIO_PIN_2, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET);

    while (1)
    {
        // =================================================================
        // THUẬT TOÁN QUÉT HÀNG 1: Kéo Hàng 1 (PA1) xuống 0, giữ Hàng 2 (PA2) bằng 1
        // =================================================================
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, GPIO_PIN_SET);
        HAL_Delay(2); // Chờ điện áp trên ma trận ổn định

        // Đọc Cột 1 (PA3) -> Xác định Phím 1 (Hàng 1, Cột 1)
        if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_3) == GPIO_PIN_RESET)
        {
            HAL_Delay(20); // Chống dội phần mềm
            if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_3) == GPIO_PIN_RESET)
            {
                HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13); // Thực hiện đảo LED phản hồi
                wait_for_key_release(GPIOA, GPIO_PIN_3);
            }
        }

        // Đọc Cột 2 (PA4) -> Xác định Phím 2 (Hàng 1, Cột 2)
        if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_4) == GPIO_PIN_RESET)
        {
            HAL_Delay(20);
            if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_4) == GPIO_PIN_RESET)
            {
                HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET); // Bật hẳn LED
                wait_for_key_release(GPIOA, GPIO_PIN_4);
            }
        }

        // =================================================================
        // THUẬT TOÁN QUÉT HÀNG 2: Giữ Hàng 1 (PA1) bằng 1, kéo Hàng 2 (PA2) xuống 0
        // =================================================================
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, GPIO_PIN_RESET);
        HAL_Delay(2);

        // Đọc Cột 1 (PA3) -> Xác định Phím 3 (Hàng 2, Cột 1)
        if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_3) == GPIO_PIN_RESET)
        {
            HAL_Delay(20);
            if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_3) == GPIO_PIN_RESET)
            {
                HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET); // Tắt hẳn LED
                wait_for_key_release(GPIOA, GPIO_PIN_3);
            }
        }

        // Đọc Cột 2 (PA4) -> Xác định Phím 4 (Hàng 2, Cột 2)
        if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_4) == GPIO_PIN_RESET)
        {
            HAL_Delay(20);
            if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_4) == GPIO_PIN_RESET)
            {
                // Nhấp nháy LED nhanh báo hiệu phím số 4 được kích hoạt
                for (int i = 0; i < 6; i++)
                {
                    HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13);
                    HAL_Delay(80);
                }
                wait_for_key_release(GPIOA, GPIO_PIN_4);
            }
        }
    }
}