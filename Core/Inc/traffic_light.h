#ifndef INC_TRAFFIC_LIGHT_H_
#define INC_TRAFFIC_LIGHT_H_

#include <stdint.h>

typedef enum {
    TL_OFF = 0,
    TL_RED,
    TL_AMBER,
    TL_GREEN
} TrafficColor_t;

void traffic_set(uint8_t road, TrafficColor_t color);

#endif /* INC_TRAFFIC_LIGHT_H_ */
