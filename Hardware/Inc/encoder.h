
#ifndef RCT6_TRACINGCAR_ENCODER_H
#define RCT6_TRACINGCAR_ENCODER_H
#include <stdint.h>

void Encoder_Init(void);
void Encoder_Update(void);

int16_t Encoder_GetDeltaCount(uint8_t n);
int32_t Encoder_GetTotalCount(uint8_t n);
float Encoder_GetSpeed(uint8_t n);
#endif //RCT6_TRACINGCAR_ENCODER_H
