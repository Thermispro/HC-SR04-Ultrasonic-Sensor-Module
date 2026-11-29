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
