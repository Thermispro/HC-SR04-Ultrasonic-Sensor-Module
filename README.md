# HC-SR04-Ultrasonic-Sensor-Module
A program for Arduino UNOs with the Atmel Atmega328p to communicate and work with the HC-SR04 Ultrasonic Sensor Module.

There are 4 pins present on the HC-SR04 module, namely VCC, Trig(Trigger), Echo and GND.

The Sensor is operated by first raising the TRIG pin high for 10 microseconds.
After the TRIG pin is low again, The sensor sends Ultrasonic waves through its Transmitter, and raises the ECHO pin high.
The sensor brings the ECHO pin low when the initially sent waves are received.

The Distance to obstacle is calculated by measuring the time interval when the ECHO pin was high.

Distance = Speed*Time;
Speed of an Ultrasound wave = 340 m/s.

distance = ((340*time)/2);
The Distance must be halved as the wave travels to obstacle and back.

The Initial 10 microsecond pulse is sent by using the 8 bit Timer0 with the Compare Match Interrupt.
TCCR0A is configured to toggle the OC0A pin (PD6), to toggle whenever the Timer-Counter value (TCNT0) is the same as the value stored in the OCR0A register.
At 16 Mhz clock without Prescaling,
One timer tick will take 1/(16*10^6) seconds or 0.0000000625 seconds.
160 timer ticks will take 0.00001 seconds or 10 Microseconds.

The sendPulse() function will -
1) Force Output Compare Match by writing 1 to the FOC0A bit and hence toggling the PD6 pin to high.
2) Initialise TCT0 or counter register to 0.
3) Start TIMER0 without prescaling.

When 10 Microseconds have passed, the TIMER0_COMPA_vect interrupt function will run and toggle the PD6 pinn back to low and stop the TIMER0 Counter.

The EICRA register is configured to run an interrupt function whenever any logical state change (High to low or Low to High) is detected on the PD2 pin.
When the sensor raises the ECHO pin high, 
the INT0_vect interrupt function will run -
1) Check whether the function was triggered by pin Rising edge or Falling edge with the help of EchoFlag.
2) If on Rising Edge, Initialises the 16 bit TIMER1 and Starts the Counter at 1024 Prescaling.
3) If on Falling edge, Stops the Counter, Calculates Time interval, distance and switches LED on or off.

At 16 Mhz clock with 1024 prescaling,
One timer tick will take (1/(16*10^6))*1024 seconds or 0.000064 seconds.
Total Time interval = Number of ticks * time taken per tick.

The 8 bit TIMER2 is used as a delay between each ECHO measurement and Pulse Generation.
The Pause() function initialises Counter and begins Counter at 1024 Prescaling.
As TIMER2 counts in a 8 bit register, It will overflow after it reaches 255.
256 ticks will take 0.000064*256 seconds or 0.016384 seconds.
The TIMER2_OVF_vect interrupt function will be performed when the 8 bit counter overflows.

The Counter is made to overflow 4 times between each measurement iteration. 
This Provides 0.016384*4 seconds or 0.065536 (Approximately 65 milliseconds) of delay.
