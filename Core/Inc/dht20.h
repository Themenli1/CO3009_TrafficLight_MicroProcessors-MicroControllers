#ifndef INC_DHT20_H_
#define INC_DHT20_H_

#include <stdint.h>

#define DHT20_I2C_ADDR (0x38 << 1)

void    dht20_init(void);
uint8_t dht20_read(float *temperature, float *humidity);

#endif /* INC_DHT20_H_ */
