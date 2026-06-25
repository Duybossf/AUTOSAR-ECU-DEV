
#include "Dio.h"
#include "Dio_Config.h"
#include "Port.h"
#include "Port_Config.h"

// Hàm delay đơn giản (không dùng timer, không chính xác)
void Delay(__IO uint32_t nCount) {
    for(; nCount != 0; nCount--);
}

int main(void) {

    Port_Init(&Port_Config);

    while (1) {
        // Tắt LED (vì PC13 trên board Bluepill thường tích cực mức thấp: 1 = tắt, 0 = sáng)
        Dio_WriteChannel(DIO_CHANNEL_C13, STD_LOW);
        Delay(0x00FFFFFF); // Chờ

        // Bật LED
        Dio_WriteChannel(DIO_CHANNEL_C13, STD_HIGH);
        Delay(0x00FFFFFF); // Chờ
    }
}
