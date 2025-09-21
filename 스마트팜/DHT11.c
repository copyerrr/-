#include <avr/io.h>
#define F_CPU 16000000UL
#include <util/delay.h>
#include "dht11.h"

void DHT11_init(void) {
	DDRD &= ~(1 << DHT11_PIN);    // PD6를 입력으로 설정
	PORTD |= (1 << DHT11_PIN);    // 풀업 저항 활성화
	_delay_ms(2000);              // 센서 안정화 대기
}

static uint8_t DHT11_read_byte(void) {
	uint8_t data = 0;
	for(int j = 0; j < 8; j++) {
		while(!(PIND & (1 << DHT11_PIN))); // LOW 상태 대기
		_delay_us(50);                     // 비트 판별 지연
		
		if(PIND & (1 << DHT11_PIN))       // HIGH면 1
		data |= (1 << (7-j));
		
		while(PIND & (1 << DHT11_PIN));   // HIGH 상태 대기
	}
	return data;
}

uint8_t DHT11_read(DHT11_DATA* data) {
	uint8_t bytes[5];
	
	// 시작 신호 전송
	DDRD |= (1 << DHT11_PIN);     // 출력으로 변경
	PORTD &= ~(1 << DHT11_PIN);   // LOW 신호 전송
	_delay_ms(20);                // 20ms 대기
	PORTD |= (1 << DHT11_PIN);    // HIGH 신호 전송
	_delay_us(30);                // 30us 대기
	DDRD &= ~(1 << DHT11_PIN);    // 입력으로 변경
	
	// 센서 응답 대기
	_delay_us(40);
	if(PIND & (1 << DHT11_PIN)) return 0;
	_delay_us(80);
	if(!(PIND & (1 << DHT11_PIN))) return 0;
	_delay_us(80);
	
	// 5바이트 데이터 읽기
	for(int i = 0; i < 5; i++) {
		bytes[i] = DHT11_read_byte();
	}
	
	// 체크섬 검사
	if(bytes[4] == ((bytes[0] + bytes[1] + bytes[2] + bytes[3]) & 0xFF)) {
		data->humidity = bytes[0];
		data->temperature = bytes[2];
		return 1;
	}
	
	return 0;
}