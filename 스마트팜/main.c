/*
 * GccApplication2.c
 *
 * Created: 2024-12-26 오후 12:37:23
 * Author : GALLERYK_DAEJEON_2
 */ 

#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include "ADC.h"
#include "water_pump.h"
#include "DHT11.h"
#include "CLCD.h"

#define channel_Adc 0x00
#define TEMP_VERY_HIGH 30   // 매우 높은 온도 (30도)
#define TEMP_HIGH 28        // 온도 상한값 (28도)
#define TEMP_LOW 18         // 온도 하한값 (18도)
#define TEMP_VERY_LOW 15    // 매우 낮은 온도 (15도)
#define HUM_HIGH 80         // 습도 상한값 (80%)
#define HUM_LOW 40          // 습도 하한값 (40%)
#define SOIL_VERY_DRY	1000
#define SOIL_DRY		700
#define SOIL_MOIST		400  

#define GROW_LIGHT_PIN	PD0
#define PELTIER_PIN		PB5    // 펠티어 소자 제어 핀
#define FAN_PIN			PB6    // 환기팬 제어 핀
#define HEAT_PAD_PIN	PB3    // 발열패드 제어 핀
#define PUMP_PIN		PB4    // 워터펌프 릴레이
//냉난방 상태 정의
#define HEAT_MODE 1
#define COOL_MODE 2
#define OFF_MODE 0

#define LED_RED    PE4     // 빨간색 LED (난방 모드)
#define LED_BLUE   PE5     // 파란색 LED (냉방 모드)
#define LED_GREEN  PE6     // 초록색 LED (정상 온도)
#define LED_YELLOW PE7     // 노란색 LED (환기팬 동작)

volatile uint8_t temp_control_mode = OFF_MODE;//이부분 이용해서 LCD나 LED 나타낼거임
DHT11_DATA dht11_data;  // DHT11 센서 데이터 저장용
volatile uint8_t watering_flag = 0;
volatile uint8_t watering_power = 0;
volatile uint16_t watering_time = 0;
volatile uint16_t soil_check_counter = 0;  // 토양 습도 체크용 카운터
volatile uint8_t check_soil_flag = 0;      // 토양 습도 체크 플래그
volatile uint32_t second_counter = 0;  // 초 단위 카운터
volatile uint8_t light_state = 1;      // 생장등 상태 (1: 켜짐, 0: 꺼짐)

void timer1_init();
void timer2_init(); 
void timer3_init();
void cooling_system_init();
void update_LED_status();
void LED_init();
void grow_light_init();

int main(void)
{

	uint8_t soil_moisture_value;
	DDRA=0x00;
	DDRC=0xff;
	DDRF=0xf0;
	ADC_init(channel_Adc); //토양습도센서는 
	DHT11_init();
	WATER_PUMP_init();//워터펌프는 PB4에서 출력
	LED_init();
	timer1_init();
	timer2_init();
	timer3_init();
	cooling_system_init();
	grow_light_init();
	sei();
	
	//초기 상태로 생장등 켜기
	PORTD |= (1 << GROW_LIGHT_PIN);
	
	CLCD_Initialize();
	CLCD_cmd(GOTO_LINE1_ADDR);
	CLCD_putstr("SHum=");
	CLCD_cmd(GOTO_LINE2_ADDR);
	CLCD_putstr("ATemp=");
	CLCD_cmd(GOTO_LINE3_ADDR);
	CLCD_putstr("AHum=");
    while (1) 
    {
		// 토양 습도 표시
		soil_moisture_value = ADC_read();
		CLCD_cmd(GOTO_LINE1_ADDR+6);
		CLCD_data_num(soil_moisture_value);
		
		// DHT11 온도 표시
		if(DHT11_read(&dht11_data)) {
			CLCD_cmd(GOTO_LINE2_ADDR + 6);
			CLCD_data_num(dht11_data.temperature*100);
			CLCD_cmd(GOTO_LINE2_ADDR+8);
			CLCD_putstr("C ");
			
			CLCD_cmd(GOTO_LINE3_ADDR + 6);
			CLCD_data_num(dht11_data.humidity*100);
			CLCD_cmd(GOTO_LINE3_ADDR+8);
			CLCD_putstr("% ");
			CLCD_cmd(GOTO_LINE4_ADDR);
			CLCD_putstr("Mode:");
			CLCD_cmd(GOTO_LINE4_ADDR + 5);
			switch(temp_control_mode) {
			case HEAT_MODE:
				CLCD_putstr("HEAT ");
				break;
	        case COOL_MODE:
				CLCD_putstr("COOL ");
				break;
	        case OFF_MODE:
				CLCD_putstr("OFF  ");
				break;
			}			
		}
 
		if(!watering_flag && check_soil_flag) {
			if(soil_moisture_value >= SOIL_VERY_DRY) {
				start_watering(3000);    // 3초간 급수
				check_soil_flag=0;
			}
			else if(soil_moisture_value >= SOIL_DRY) {
				start_watering(3000);    // 3초간 급수
				check_soil_flag=0;
				
			}
			else if(soil_moisture_value >= SOIL_MOIST) {
				start_watering(3000);    // 3초간 급수
				check_soil_flag=0;
			}
		}
		 _delay_ms(2000);  // 2초 대기 dht 쓰려면 반드시필요
    }
}
void cooling_system_init(void) {
	// 릴레이 핀들을 출력으로 설정
	DDRB |= (1 << PELTIER_PIN) | (1 << FAN_PIN) | (1 << HEAT_PAD_PIN);
	// 초기에는 모두 OFF (HIGH)
	PORTB |= ((1 << PELTIER_PIN) | (1 << FAN_PIN) | (1 << HEAT_PAD_PIN));
}

void timer1_init(void) {
	// Timer1 CTC 모드 설정
	TCCR1B |= (1 << WGM12);
	// 프리스케일러 64 설정
	TCCR1B |= (1 << CS11) | (1 << CS10);
	// 1ms 주기로 인터럽트 발생
	OCR1A = 249;  // (16MHz/64)/1000Hz - 1
	// Timer1 비교일치 인터럽트 활성화
	TIMSK |= (1 << OCIE1A);
}
void timer2_init(void) {
	// CTC 모드
	TCCR2 |= (1 << WGM21);
	// 분주비 1024 설정
	TCCR2 |= (1 << CS22) | (1 << CS21) | (1 << CS20);
	// 1초 주기로 인터럽트 발생
	OCR2 = 156;  // (16MHz/1024/100Hz) - 1
	// 타이머2 비교일치 인터럽트 활성화
	TIMSK |= (1 << OCIE2);
}
void timer3_init(void) {
	TCCR3B |= (1 << WGM32);
	TCCR3B |= (1 << CS32) | (1 << CS30);  // 1024 분주
	OCR3A = 15624;  // 1초 주기
	ETIMSK |= (1 << OCIE3A);
}
ISR(TIMER1_COMPA_vect) {
	static uint16_t count = 0;
	
	if(watering_flag) {
		count++;
		if(count >= watering_time) {  // 설정된 급수 시간이 지나면
			WATER_PUMP_OFF();        // 워터펌프 정지
			watering_flag = 0;
			check_soil_flag = 0;         // 급수 플래그 초기화
			count = 0;                // 카운터 초기화
			PORTB |= (1 << PUMP_PIN);
		}
	}
}
ISR(TIMER2_COMP_vect) {
	soil_check_counter++;
	if(soil_check_counter >= 100) {   // 100초마다
		if(!watering_flag) {          // 급수 중이 아닐 때만
			check_soil_flag = 1;       // 토양 습도 체크 플래그 설정
		}
		soil_check_counter = 0;        // 카운터 초기화
	}
}
ISR(TIMER3_COMPA_vect) {
	DHT11_DATA current_data;
	
	// 생장등 제어
	second_counter++;
	if(light_state) {  // 켜져있는 상태
		if(second_counter >= 20) 
		{  // 14시간 경과
			PORTD |= (1 << GROW_LIGHT_PIN);   // 생장등 OFF (HIGH)
			light_state = 0;
			second_counter = 0;
		}
	} 
	else{  // 꺼져있는 상태
		if(second_counter >= 20) 
		{  // 10시간 경과
			PORTD &= ~(1 << GROW_LIGHT_PIN);  // 생장등 ON (LOW)
			light_state = 1;
			second_counter = 0;
		}
	}

    if(current_data.temperature <= TEMP_VERY_LOW  ) 
	{
	       // 매우 낮은 온도: 발열패드 ON, 펠티어 OFF
	     PORTB &= ~(1 << HEAT_PAD_PIN);    // LOW -> 발열패드 ON
	     PORTB |= (1 << PELTIER_PIN);      // HIGH -> 펠티어 OFF
	     temp_control_mode = HEAT_MODE;
     }
     else if(current_data.temperature <= TEMP_LOW) 
	 {
	       // 낮은 온도: 발열패드 ON, 펠티어 OFF
	     PORTB &= ~(1 << HEAT_PAD_PIN);    // LOW -> 발열패드 ON
	     PORTB |= (1 << PELTIER_PIN);      // HIGH -> 펠티어 OFF
	     temp_control_mode = HEAT_MODE;
      }
     else if(current_data.temperature >= TEMP_VERY_HIGH) 
	 {
	       // 매우 높은 온도: 발열패드 OFF, 펠티어 ON
	     PORTB |= (1 << HEAT_PAD_PIN);     // HIGH -> 발열패드 OFF
	     PORTB &= ~(1 << PELTIER_PIN);     // LOW -> 펠티어 ON
	     temp_control_mode = COOL_MODE;
      }
     else if(current_data.temperature >= TEMP_HIGH) 
	 {
	       // 높은 온도: 발열패드 OFF, 펠티어 ON
	     PORTB |= (1 << HEAT_PAD_PIN);     // HIGH -> 발열패드 OFF
	     PORTB &= ~(1 << PELTIER_PIN);     // LOW -> 펠티어 ON
	     temp_control_mode = COOL_MODE;
     }
     else 
	 {
	       // 적정 온도: 모두 OFF
	     PORTB |= (1 << HEAT_PAD_PIN);     // HIGH -> 발열패드 OFF
	     PORTB |= (1 << PELTIER_PIN);      // HIGH -> 펠티어 OFF
	     temp_control_mode = OFF_MODE;
     }
		
		// 습도 제어
	if(current_data.humidity >= HUM_HIGH) {
		PORTB &= ~(1 << FAN_PIN);         // 팬 ON
	}
	else if(current_data.humidity <= HUM_LOW) {
		PORTB |= (1 << FAN_PIN);          // 팬 OFF
	}
		
	update_LED_status();
	dht11_data = current_data;
}

void LED_init(void) {
	// LED 핀들을 출력으로 설정
	DDRE |= (1 << LED_RED) | (1 << LED_BLUE) | (1 << LED_GREEN) | (1 << LED_YELLOW);
	// 모든 LED 초기에는 꺼진 상태
	PORTE &= ~((1 << LED_RED) | (1 << LED_BLUE) | (1 << LED_GREEN) | (1 << LED_YELLOW));
}
// LED 상태 업데이트 함수
void update_LED_status(void) {
	// 온도 제어 모드 LED 업데이트
	switch(temp_control_mode) {
		case HEAT_MODE:
		// 빨간색 LED만 켜기
		PORTE |= (1 << LED_RED);
		PORTE &= ~((1 << LED_BLUE) | (1 << LED_GREEN));
		break;
		
		case COOL_MODE:
		// 파란색 LED만 켜기
		PORTE |= (1 << LED_BLUE);
		PORTE &= ~((1 << LED_RED) | (1 << LED_GREEN));
		break;
		
		case OFF_MODE:
		// 초록색 LED만 켜기
		PORTE |= (1 << LED_GREEN);
		PORTE &= ~((1 << LED_RED) | (1 << LED_BLUE));
		break;
	}
	
	// 환기팬 상태 LED 업데이트
	if(PORTB & (1 << FAN_PIN)) {
		PORTE |= (1 << LED_YELLOW);    // 팬이 동작 중이면 노란색 LED 켜기
		} else {
		PORTE &= ~(1 << LED_YELLOW);   // 팬이 멈추면 노란색 LED 끄기
	}
}
void grow_light_init(void) {
	DDRD |= (1 << GROW_LIGHT_PIN);   // 출력으로 설정
	PORTD |= (1 << GROW_LIGHT_PIN);  // 초기에는 OFF (HIGH)
}