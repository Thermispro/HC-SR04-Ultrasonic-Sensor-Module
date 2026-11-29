#include <avr/io.h>
#include <avr/interrupt.h>
volatile int Echoflag = 0,delayCount = 0;
volatile float TimeInterval = 0,distance = 0;
void setup();
void sendPulse();
void Pause();
void setup()
{
	TCCR0A = TCCR0A | (1 << COM0A0);
//	TCCR0A = TCCR0A | (1 << WGM01);
	OCR0A = 160;
	TIMSK0 = TIMSK0 | (1 << OCIE0A);
	EICRA = EICRA | (1 << ISC00);
	EIMSK = EIMSK | (1 << INT0);
	TIMSK2 = TIMSK2 | (1 << TOIE2);
	DDRB = DDRB | (1 << PB1); //Pin to drive LED;
	DDRD = DDRD | (1 << PD6); //Trigger Pin;
	DDRD = DDRD & ~(1 << PD2); //Echo Pin;
	sei();
}
void sendPulse()
{
	TCCR0B = TCCR0B | (1 << FOC0A);
	TCNT0 = 0;
	TCCR0B = TCCR0B	| (1 << CS00);
}
ISR(TIMER0_COMPA_vect)
{
	TCCR0B = TCCR0B & ~(1 << CS00);
}
ISR(INT0_vect)
{
	if(!Echoflag)
	{
		TCNT1 = 0;
		TCCR1B = TCCR1B | (1 << CS10);
		TCCR1B = TCCR1B | (1 << CS12);
		Echoflag = 1;
	}
	else
	{
		TCCR1B = 0;
		Echoflag = 0;
		TimeInterval = TCNT1 * 0.000064;
		distance = ((TimeInterval*340)/2);
		if(distance < 0.5)
		{
			PORTB = PORTB | (1 << PB1);
		}
		else
		{
			PORTB = PORTB & ~(1 << PB1);
		}
	}
}
void Pause()
{
	TCNT2 = 0;
	TCCR2B = TCCR2B | (1 << CS22);
	TCCR2B = TCCR2B | (1 << CS21);
	TCCR2B = TCCR2B | (1 << CS20);
}
ISR(TIMER2_OVF_vect)
{
	delayCount++;
}
int main()
{
	setup();
	while(1)
	{
		sendPulse();
		Pause();
		while(delayCount < 4);
		TCCR2B = 0;
	}
	return 0;
}
	
