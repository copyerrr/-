/*
 * clcd.h
 *
 * Created: 2024-10-04 오후 12:55:06
 *  Author: young
 */ 


#ifndef CLCD_H_
#define CLCD_H_

// CLCD Command List
#define BIT8					0x30	// 8비트 모드
#define BIT4					0x20	// 8비트 모드
#define DISP_CONTROL			0x08	// Display Control
#define DISP_ON					0x04	// Display ON
#define CUR_ON					0x02	// Cursor ON
#define BLINK_ON				0x01	// Blink ON
#define BIT4_LINE2_58DOT		0x28	// 4비트, 2 Line, 5*8 Dot 모드
#define DISPON_CUROFF_BLKOFF	0x0C	// Display On
#define DISPON_CUROFF_BLKON		0x0D	// Display On, Cursor OFF, Blink ON
#define DISPON_CURON_BLKOFF		0x0E	// Display On, Cursor ON, Blink OFF
#define DISP_SHIFT_LEFT			0x18	// Display shift left
#define DISP_SHIFT_RIGHT		0x1C	// Display shift right
#define DISP_CLEAR				0x01	// Display Clear

#define SET_DDRAM_ADDR			0x80	// DD RAM Address command
#define SET_CGRAM_ADDR			0x40	// CG RAM Address command
#define CLCD_LINE1_ADDR			0x00	// DDRAM 0x00 - 윗줄 첫째칸
#define	CLCD_LINE2_ADDR			0x40	// DDRAM 0x40 - 아랫줄 첫째칸
#define GOTO_LINE1_ADDR			0x80
#define GOTO_LINE2_ADDR			0xC0
#define GOTO_LINE3_ADDR			0x94    // 세 번째 줄
#define GOTO_LINE4_ADDR			0xD4    // 네 번째 줄

void CLCD_Initialize(void);
void CLCD_cmd(char);
void CLCD_data(char);
void CLCD_cmd_8bit(char);
void CLCD_putstr(char*);
void CLCD_data_num(int num);			// num : 0~9999 사이의 4자리 숫자
void CLCD_clear(void);


#endif /* CLCD_H_ */