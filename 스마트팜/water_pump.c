/*
 * water_pump.c
 *
 * Created: 2024-12-26 오후 12:56:44
 *  Author: GALLERYK_DAEJEON_2
 */ 
#include <avr/io.h>
#include "water_pump.h"

#define PUMP_PIN PB4    // 워터펌프 릴레이 제어 핀

void WATER_PUMP_init(void) {
	DDRB |= (1 << PUMP_PIN);    // 출력으로 설정
	PORTB |= (1 << PUMP_PIN);   // 초기에는 OFF (릴레이 모듈은 LOW 활성화)
}

void WATER_PUMP_ON(void) {
	PORTB &= ~(1 << PUMP_PIN);  // LOW로 설정하여 펌프 ON
}

void WATER_PUMP_OFF(void) {
	PORTB |= (1 << PUMP_PIN);   // HIGH로 설정하여 펌프 OFF
}

void start_watering(uint16_t time_ms) {
	if(!watering_flag) {        // 현재 급수 중이 아닐 때만 시작
		watering_time = time_ms;
		WATER_PUMP_ON();        // 펌프 켜기
		watering_flag = 1;      // 급수 상태 설정
		check_soil_flag = 0;    // 토양 습도 체크 플래그 초기화
	}
}