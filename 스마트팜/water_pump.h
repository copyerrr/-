/*
 * water_pump.h
 *
 * Created: 2024-12-26 오후 12:56:28
 *  Author: GALLERYK_DAEJEON_2
 */ 


#ifndef WATER_PUMP_H_
#define WATER_PUMP_H_
extern volatile uint8_t watering_flag;
extern volatile uint16_t watering_time;
extern volatile uint8_t check_soil_flag;

void WATER_PUMP_init(void);
void WATER_PUMP_ON(void);
void WATER_PUMP_OFF(void);
void start_watering(uint16_t time_ms);

#endif /* WATER_PUMP_H_ */