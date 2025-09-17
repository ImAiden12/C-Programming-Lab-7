//Lab 7

#include "address_map.h"
#include <stdio.h>

int sevseg(int sldr);

volatile int* red_LED_ptr = (int*)LEDR_BASE;
volatile int* slider_ptr = (int*)SLIDER_BASE;
volatile int* HEX1_ptr = (int*)HEX1_BASE;
volatile int* HEX2_ptr = (int*)HEX2_BASE;
volatile int* KEY_ptr = (int*)KEY_BASE;

int main()
{
	volatile int delay_count;
	int sevenseg = 0x0;

	while (1)
	{
		*(red_LED_ptr) = *(slider_ptr);

		int num1, num2, num3;
		int bmask = 0xF;
		int slr = *(slider_ptr);

		num1 = slr & bmask;
		num2 = (slr >> 4) & bmask;
		num3 = (slr >> 8) & bmask;

		sevenseg =  (0x3F<<24) | (sevseg(num3) << 16) | (sevseg(num2) << 8) | sevseg(num1);

		*(HEX1_ptr) = sevenseg;
		*(HEX2_ptr) = 0x00003F3F;

		for (delay_count = 100000; delay_count != 0; --delay_count)
		{ }
	}

	return 0;
}

int sevseg(int sldr)
{
	int sevenseg = 0x0;

	switch (sldr)
	{
	default:
		sevenseg = 0x3F;
		break;
	case(0x1):
		sevenseg = 0x06;
		break;
	case(0x2):
		sevenseg = 0x5B;
		break;
	case(0x3):
		sevenseg = 0x4F;
		break;
	case(0x4):
		sevenseg = 0x66;
		break;
	case(0x5):
		sevenseg = 0x6D;
		break;
	case(0x6):
		sevenseg = 0x7D;
		break;
	case(0x7):
		sevenseg = 0x07;
		break;
	case(0x8):
		sevenseg = 0x7F;
		break;
	case(0x9):
		sevenseg = 0x6F;
		break;
	case(0xA):
		sevenseg = 0x77;
		break;
	case(0xB):
		sevenseg = 0x7C;
		break;
	case(0xC):
		sevenseg = 0x39;
		break;
	case(0xD):
		sevenseg = 0x5E;
		break;
	case(0xE):
		sevenseg = 0x79;
		break;
	case(0xF):
		sevenseg = 0x71;
		break;
	}

	return sevenseg;

}