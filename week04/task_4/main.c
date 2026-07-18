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
    // 0. Khởi tạo hệ thống HAL
    HAL_Init();

    // 1. RÀNG BUỘC KỸ THUẬT: Bật APB2 Clock cho cả Port C (LED) và Port A (Nút nhấn)
    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();

    GPIO_InitTypeDef GPIO_InitStruct = {0};

    // 2. Cấu hình chân PC13 làm Digital Output Push-Pull (Điều khiển LED)
    GPIO_InitStruct.Pin = GPIO_PIN_13;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

    // 3. Cấu hình chân PA0 làm Digital Input Pull-up (Đọc nút nhấn)
    // Vì cấu hình Pull-up, khi CHƯA nhấn nút chân sẽ ở mức 1 (High). KHI NHẤN nút chân sẽ bị kéo xuống mức 0 (Low).
    GPIO_InitStruct.Pin = GPIO_PIN_0;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP; // Bật điện trở kéo lên nguồn 3.3V
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    // Mặc định ban đầu tắt LED (PC13 lên mức 1 đối với mạch Active-Low)
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET);

    // 4. Vòng lặp xử lý logic ứng dụng
    while (1)
    {
        // Kiểm tra xem nút nhấn PA0 có bị kéo xuống mức 0 hay không (Người dùng bắt đầu ấn)
        if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0) == GPIO_PIN_RESET)
        {

            // --- BƯỚC CHỐNG DỘI PHẦN MỀM (DEBOUNCE)
            HAL_Delay(20); // Chờ 20 mili giây để nhiễu cơ khí qua đi

            // Kiểm tra lại một lần nữa xem có đúng là đang nhấn thật không
            if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0) == GPIO_PIN_RESET)
            {

                // Vòng lặp trống này sẽ khóa chương trình tại đây nếu người dùng vẫn đang đè giữ nút nhấn.
                // Chỉ khi người dùng THẢ nút ra (PA0 quay lại mức 1), vòng lặp này mới kết thúc.
                while (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0) == GPIO_PIN_RESET)
                {
                    // Chờ đợi thả tay...
                }

                // Chống dội lúc nhả nút nhấn (đảm bảo nút nhả ra êm dịu)
                HAL_Delay(20);

                // --- ĐẢO TRẠNG THÁI LED ---
                // Lệnh này chỉ thực hiện đúng 1 lần duy nhất sau hành động "Nhấn và Thả"[cite: 3]
                HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13);
            }
        }
    }
}