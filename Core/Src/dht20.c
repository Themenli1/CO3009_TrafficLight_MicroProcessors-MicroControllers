#include "dht20.h"
#include "main.h"

extern I2C_HandleTypeDef hi2c1;

void dht20_init(void) {
    /* TODO: Check DHT20 status register (0x71) and initialize if needed */
}

uint8_t dht20_read(float *temperature, float *humidity) {
    uint8_t cmd[3] = {0xAC, 0x33, 0x00};
    uint8_t data[7] = {0};

    /* TODO: Split trigger & read into scheduled states (wait >= 80 ms without HAL_Delay) */
    if (HAL_I2C_Master_Transmit(&hi2c1, DHT20_I2C_ADDR, cmd, 3, 50) != HAL_OK) {
        return 0;
    }

    if (HAL_I2C_Master_Receive(&hi2c1, DHT20_I2C_ADDR, data, 7, 50) != HAL_OK) {
        return 0;
    }

    if ((data[0] & 0x80) != 0) {
        return 0; /* Sensor busy */
    }

    uint32_t raw_hum  = ((uint32_t)data[1] << 12) | ((uint32_t)data[2] << 4) | (data[3] >> 4);
    uint32_t raw_temp = (((uint32_t)data[3] & 0x0F) << 16) | ((uint32_t)data[4] << 8) | data[5];

    if (humidity)    *humidity    = ((float)raw_hum  * 100.0f) / 1048576.0f;
    if (temperature) *temperature = ((float)raw_temp * 200.0f) / 1048576.0f - 50.0f;

    return 1;
}
