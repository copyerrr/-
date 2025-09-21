/*
 * clcd.c
 *
 * Created: 2024-10-06 오후 9:04:50
 *  Author: young
 */ 

#include <avr/io.h>

#define F_CPU 16000000L
#define __DELAY_BACKWARD_COMPATIBLE__	// _delay_ms()의 인수로 변수를 사용하는 경우 선언 필요
#include <util/delay.h>
#include "clcd.h"

void CLCD_cmd(char cmd)
{
	char port_temp;
	PORTC = 0x00;						// E = 0, R/W = 0, RS = 0
	//_delay_us(1);						// RS Setup time 40ns 이상
	PORTC = 0x04;						// Enable, E = 1, R/W = 0, RS = 0
	
	port_temp = PORTF & 0x0F;			// PORTF의 기존 출력 하위 4비트 저장
	PORTF = (cmd & 0xf0) | port_temp;	// cmd 의 상위 4비트만 선택하고
	// 저장된 하위 4비트 동시 출력
	_delay_us(1);						// Data Setup Time 80ns 이상
	// Enable 230ns 이상, 전체 Cycle 400ns 이상
	PORTC = 0x00;						// Disable(E = 0), R/W = 0, RS = 0
	//_delay_us(1);						// Data hold Time 10ns 이상
	
	PORTC = 0x04;						// Enable(E = 1), R/W = 0, RS = 0
	port_temp = PORTF & 0x0F;			// PORTF의 기존 출력 하위 4비트 저장
	PORTF = ((cmd << 4) & 0xf0) | port_temp;	// cmd 하위 4비트만 선택하여 상위로 시프트 후
	// 저장된 하위 4비트 동시 출력
	_delay_us(1);						// Data Setup Time 80ns 이상
	// Enable 230ns 이상
	PORTC = 0x00;						// Disable(E = 0), R/W = 0, RS = 0
	_delay_us(50);						// Data hold Time 10ns 이상
	// 전체 Cycle 500ns 이상
	// 명령 실행시간 45usec 이상
}


void CLCD_data(char data)
{
	PORTC = 0x01;					// E = 0, R/W = 0, RS = 1
	//_delay_us(1);					// RS Setup time 40ns 이상
	PORTC = 0x05;					// E = 1, R/W = 0, RS = 1
	
	PORTF = (data & 0xf0);			// 상위 4비트만 선택 출력
	_delay_us(1);					// Data Setup Time 80ns 이상
	// Enable 230ns 이상, 전체 Cycle 400ns 이상
	PORTC = 0x01;					// E = 0, R/W = 0, RS = 1
	//_delay_us(2);					// Data hold Time 10ns 이상
	
	PORTC = 0x05;					// E = 1, R/W = 0, RS = 1
	PORTF = (data << 4) &0xf0;		// 하위 4비트를 상위로 shift 후 출력
	_delay_us(1);					// Data Setup Time 80ns 이상
	// Enable 230ns 이상
	PORTC = 0x01;					// E = 0, R/W = 0, RS = 1
	_delay_us(50);					// Data hold Time 10ns 이상
	// 전체 Cycle 500ns 이상
	// 명령 실행시간 45usec 이상
}

void CLCD_data_num(int num)			// num : 0~9999 사이의 4자리 숫자
{
	char num_str[5];
	num_str[0] = (num / 1000) % 10 + 0x30;	// 0x30 = '0'
	num_str[1] = (num / 100) % 10 + 0x30;
	num_str[2] = (num / 10) % 10 + 0x30;
	num_str[3] = num % 10 + 0x30;
	num_str[4] = '\0';						// '\0' = 0 = NULL
	 
	CLCD_putstr(num_str);
}

void CLCD_cmd_8bit(char cmd)
{
	PORTC = 0x00;					// E = 0, R/W = 0, RS = 0
	//_delay_us(1);					// RS Setup time 40ns 이상
	PORTC = 0x04;					// Enable(E = 1), R/W = 0, RS = 0
	
	PORTF = cmd;					// 8비트 command 출력
	_delay_us(1);					// Data Setup Time 80ns 이상
	// Enable 230ns 이상
	PORTC = 0x00;					// Disable(E = 0), R/W = 0, RS = 0
	_delay_us(50);					// Data hold Time 10ns 이상
	// 전체 Cycle 500ns 이상
	// 명령 실행시간 45usec 이상
}

void CLCD_putstr(char* str)
{
	while(*str != '\0')				// 문자열 끝이 아닌지 확인
	{
		CLCD_data(*str++);			// 1문자 디스플레이 하고 다음 문자 주소 지정
	}
}

void CLCD_clear(void)
{
	CLCD_cmd(DISP_CLEAR);
	_delay_ms(3);
}

void CLCD_Initialize(void)
{
	//// 여기부터 CLCD Initialize /////
	_delay_ms(30);					// 전원 On 후 15ms 이상 안정화 대기
	
	PORTC = 0x00;					// E = 0, R/W = 0, RS = 0
	//	_delay_us(1);					// RS Setup time 40ns 이상
	
	PORTC = 0x04;					// Enable(E = 1), R/W = 0, RS = 0
	PORTF = 0x30;					// 8-bit 타입 선택 (0011 XXXX)
	_delay_us(1);					// Data Setup Time 80ns 이상
	// Enable 230ns 이상
	PORTC = 0x00;					// Disable(E = 0), R/W = 0, RS = 0
	_delay_ms(10);					// 4.1ms 이상 대기
	
	PORTC = 0x04;					// Enable(E = 1), R/W = 0, RS = 0
	PORTF = 0x30;					// 8-bit 타입 선택
	_delay_us(1);					// Data Setup Time 80ns 이상
	// Enable 230ns 이상
	PORTC = 0x00;					// Disable(E = 0), R/W = 0, RS = 0
	_delay_ms(1);					// 100us 이상 대기
	
	PORTC = 0x04;					// Enable(E = 1), R/W = 0, RS = 0
	PORTF = 0x30;					// 8-bit 타입 선택
	_delay_us(1);					// Data Setup Time 80ns 이상
	// Enable 230ns 이상
	PORTC = 0x00;					// Disable(E = 0), R/W = 0, RS = 0
	_delay_us(50);					// Data hold Time 10ns 이상
	// 명령 실행시간 45usec 이상
	// 충분히 50us 이상이어야 함
	
	CLCD_cmd_8bit(BIT4);			// function set : 4-bit 모드 선택 (8-bit 모드에서)
	// 여기부터 4비트 모드
	CLCD_cmd(BIT4_LINE2_58DOT);		// function set : 4비트, 2 Line, 5*8 Dot 모드
	CLCD_cmd(DISP_CONTROL);			// Display Off
	CLCD_cmd(DISP_CLEAR);			// Display Clear
	_delay_ms(3);					// Display Clear 후 최소 1.53ms 대기
	//// 디스플레이 꺼진 상태로 CLCD Initialize 완료 /////

	CLCD_cmd(DISPON_CUROFF_BLKOFF);	// Display ON, Blink ON
	//// 디스플레이 켜고 CLCD Initialize 완료 /////////
}
