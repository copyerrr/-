/*
 * ADC.c
 *
 * Created: 2024-12-26 오후 12:40:41
 *  Author: GALLERYK_DAEJEON_2
 */ 
#include <avr/io.h>
#include "ADC.h"

/*void ADC_init() {
	// Vref는 AVcc로 설정
	// ADC0 (핀 40)을 입력으로 설정	
	// ADC prescaler를 64로 설정 (16MHz에서 적당한 속도)
	ADMUX = (1 << REFS0); // AVcc를 기준 전압으로 설정
	ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1); // ADC 활성화 및 분주기 설정
}

// ADC 읽기 함수
uint16_t ADC_read(uint8_t channel) {
	ADMUX = (ADMUX & 0xF0) | (channel & 0x0F); // 채널 설정 (예: 채널 0)
	ADCSRA |= (1 << ADSC); // 변환 시작
	while (ADCSRA & (1 << ADSC)); // 변환이 완료될 때까지 기다림
	return ADC;
}*/

void ADC_init(unsigned char channel)
{
	ADMUX|=(1<<REFS0);
	ADMUX=((ADMUX&0xE0)|channel);
	ADCSRA|=0x07;
	ADCSRA|=(1<<ADEN);
	ADCSRA|=(1<<ADFR);
	ADCSRA|=(1<<ADSC);
}

int ADC_read(void)
{
	unsigned char ADC_low,ADC_high;
	unsigned int value;
	
	while(!(ADCSRA&(1<<ADIF)));
	ADC_low=ADCL;
	ADC_high=ADCH;
	value=(ADC_high<<8)|ADC_low;
	
	return value;
}