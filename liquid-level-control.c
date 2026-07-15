/*******************************************************
This program was created by the
CodeWizardAVR V3.12 Advanced
Automatic Program Generator
? Copyright 1998-2014 Pavel Haiduc, HP InfoTech s.r.l.
http://www.hpinfotech.com

Project : Assembly Project
Version : 
Date    : 7/4/2026
Author  : AmirAbbas Eshghi
Company : 
Comments: 


Chip type               : ATmega328P
Program type            : Application
AVR Core Clock frequency: 8.000000 MHz
Memory model            : Small
External RAM size       : 0
Data Stack size         : 512
*******************************************************/

#include <mega328p.h>

// Alphanumeric LCD functions
#include <alcd.h>
#include <delay.h>
#include <stdio.h>

// Declare your global variables here
int volume_percent = 0;
volatile int fill_timer = 0;
bit is_filling = 0;
bit alarm_on = 0;
volatile bit manual_discharge = 0;
volatile unsigned int flow_pulses = 0;
volatile unsigned int flow_rate = 0;
volatile unsigned long total_volume = 0; // Bonus flowmeter

// Timer1 Compare A Match Interrupt
interrupt [TIM1_COMPA] void timer1_compa_isr(void)
{
    if (fill_timer > 0) fill_timer--;
    flow_rate = flow_pulses;
    flow_pulses = 0;
}

// External Interrupt 0 service routine
interrupt [EXT_INT0] void ext_int0_isr(void)
{
    manual_discharge = !manual_discharge; // Toggle manual discharge
}

// External Interrupt 1 service routine
interrupt [EXT_INT1] void ext_int1_isr(void)
{
    flow_pulses++;
    total_volume++;
}

void main(void)
{
// Declare your local variables here
    char lcd_buffer[32];
    long echo_time = 0;
    float distance_cm = 0;
    int diff = 0;
    unsigned int timeout_counter = 0;
    
    // Valve and Alarm aliases
    #define VALVE_IN PORTC.0
    #define VALVE_OUT PORTC.1
    #define ALARM_LED PORTC.2
    #define ALARM_BUZZER PORTC.3
    #define TRIG PORTC.4
    #define ECHO PINC.5

// Crystal Oscillator division factor: 1
#pragma optsize-
CLKPR=(1<<CLKPCE);
CLKPR=(0<<CLKPCE) | (0<<CLKPS3) | (0<<CLKPS2) | (0<<CLKPS1) | (0<<CLKPS0);
#ifdef _OPTIMIZE_SIZE_
#pragma optsize+
#endif

// Input/Output Ports initialization
// Port B initialization
// Function: Bit7=In Bit6=In Bit5=In Bit4=In Bit3=In Bit2=In Bit1=In Bit0=Out 
DDRB=(0<<DDB7) | (0<<DDB6) | (0<<DDB5) | (0<<DDB4) | (0<<DDB3) | (0<<DDB2) | (0<<DDB1) | (1<<DDB0);
// State: Bit7=T Bit6=T Bit5=T Bit4=T Bit3=T Bit2=T Bit1=T Bit0=0 
PORTB=(0<<PORTB7) | (0<<PORTB6) | (0<<PORTB5) | (0<<PORTB4) | (0<<PORTB3) | (0<<PORTB2) | (0<<PORTB1) | (0<<PORTB0);

// Port C initialization
// Function: Bit6=In Bit5=In Bit4=Out Bit3=Out Bit2=Out Bit1=Out Bit0=Out 
DDRC=(0<<DDC6) | (0<<DDC5) | (1<<DDC4) | (1<<DDC3) | (1<<DDC2) | (1<<DDC1) | (1<<DDC0);
// State: Bit6=T Bit5=T Bit4=0 Bit3=0 Bit2=0 Bit1=0 Bit0=0 
PORTC=(0<<PORTC6) | (0<<PORTC5) | (0<<PORTC4) | (0<<PORTC3) | (0<<PORTC2) | (0<<PORTC1) | (0<<PORTC0);

// Port D initialization
// Function: Bit7=In Bit6=In Bit5=In Bit4=In Bit3=In Bit2=In Bit1=In Bit0=In 
DDRD=(0<<DDD7) | (0<<DDD6) | (0<<DDD5) | (0<<DDD4) | (0<<DDD3) | (0<<DDD2) | (0<<DDD1) | (0<<DDD0);
// State: Bit7=T Bit6=T Bit5=T Bit4=T Bit3=P Bit2=P Bit1=T Bit0=T 
PORTD=(0<<PORTD7) | (0<<PORTD6) | (0<<PORTD5) | (0<<PORTD4) | (1<<PORTD3) | (1<<PORTD2) | (0<<PORTD1) | (0<<PORTD0);

// Timer/Counter 1 initialization
// Clock source: System Clock
// Clock value: 31.250 kHz
// Mode: CTC top=OCR1A
// OC1A output: Disconnected
// OC1B output: Disconnected
// Noise Canceler: Off
// Input Capture on Falling Edge
// Timer Period: 0.032 ms
// Timer1 Overflow Interrupt: Off
// Input Capture Interrupt: Off
// Compare A Match Interrupt: Off
// Compare B Match Interrupt: Off
TCCR1A=(0<<COM1A1) | (0<<COM1A0) | (0<<COM1B1) | (0<<COM1B0) | (0<<WGM11) | (0<<WGM10);
TCCR1B=(0<<ICNC1) | (0<<ICES1) | (0<<WGM13) | (1<<WGM12) | (1<<CS12) | (0<<CS11) | (0<<CS10);
TCNT1H=0x00;
TCNT1L=0x00;
ICR1H=0x00;
ICR1L=0x00;
OCR1AH=0x7A; // 31249 for 1Hz interrupt
OCR1AL=0x11;
OCR1BH=0x00;
OCR1BL=0x00;

// Timer/Counter 1 Interrupt(s) initialization
TIMSK1=(0<<ICIE1) | (0<<OCIE1B) | (1<<OCIE1A) | (0<<TOIE1); // Enable Compare A Match Int

// External Interrupt(s) initialization
// INT0: On
// INT0 Mode: Falling Edge
// INT1: On
// INT1 Mode: Rising Edge
// Interrupt on any change on pins PCINT0-7: Off
// Interrupt on any change on pins PCINT8-14: Off
// Interrupt on any change on pins PCINT16-23: Off
EICRA=(1<<ISC11) | (1<<ISC10) | (1<<ISC01) | (0<<ISC00);
EIMSK=(1<<INT1) | (1<<INT0);
EIFR=(1<<INTF1) | (1<<INTF0);
PCICR=(0<<PCIE2) | (0<<PCIE1) | (0<<PCIE0);

// Alphanumeric LCD initialization
// Connections are specified in the
// Project|Configure|C Compiler|Libraries|Alphanumeric LCD menu:
// RS - PORTB Bit 0
// RD - PORTB Bit 1
// EN - PORTB Bit 2
// D4 - PORTB Bit 4
// D5 - PORTB Bit 5
// D6 - PORTB Bit 6
// D7 - PORTB Bit 7
// Characters/line: 16
lcd_init(16);

// Global enable interrupts
#asm("sei")

while (1)
      {
      // 1. Measure distance using Ultrasonic Sensor (Trigger PC4, Echo PC5)
      TRIG = 1;
      delay_us(15);
      TRIG = 0;
      
      echo_time = 0;
      timeout_counter = 0;
      while(ECHO == 0) { // Wait for echo to start with timeout
          delay_us(10);
          timeout_counter++;
          if(timeout_counter > 5000) break; // 50ms timeout if sensor fails
      }
      while(ECHO == 1) {
          delay_us(10); // Using 10us steps to avoid long loop blocking
          echo_time += 10;
          if (echo_time > 120000) break; // Timeout if > 20 meters
      }
      
      // Calculate distance (speed of sound = 34000 cm/s) -> divide by 58 for cm
      distance_cm = (float)echo_time / 58.0;
      
      // Calculate volume percent (2000 cm = 0%, 0 cm = 100%)
      volume_percent = 100 - (int)(distance_cm / 2.0);
      if (volume_percent < 0) volume_percent = 0;
      if (volume_percent > 100) volume_percent = 100;
      
      // 2. Control Logic
      if (manual_discharge) {
          VALVE_IN = 0;
          VALVE_OUT = 1;
          ALARM_LED = 0;
          ALARM_BUZZER = 0;
          is_filling = 0;
          alarm_on = 0;
      } else {
          // If level dropped below 70 and we are not filling and no alarm
          if (volume_percent < 70 && !is_filling && !alarm_on) {
              diff = 70 - volume_percent;
              fill_timer = diff / 10;
              if (diff % 10 != 0) fill_timer++; // Round up for partial seconds
              
              is_filling = 1;
              VALVE_IN = 1;
              VALVE_OUT = 0;
          }
          
          if (is_filling) {
              if (fill_timer == 0) {
                  // Timer expired
                  is_filling = 0;
                  if (volume_percent < 70) {
                      alarm_on = 1; // Failed to reach 70 in calculated time
                  } else if (volume_percent >= 70) {
                      VALVE_IN = 0;
                      if (volume_percent > 70) VALVE_OUT = 1; // Overshot compensation
                  }
              } else {
                  // While filling, check if overshot early
                  if (volume_percent >= 70) {
                      is_filling = 0;
                      VALVE_IN = 0;
                      if (volume_percent > 70) VALVE_OUT = 1;
                  }
              }
          }
          
          if (alarm_on) {
              if (volume_percent >= 70) {
                  alarm_on = 0; // Reached target, turn off alarm
                  VALVE_IN = 0;
                  ALARM_LED = 0;
                  ALARM_BUZZER = 0;
              } else {
                  VALVE_IN = 1; // Keep trying to fill
                  VALVE_OUT = 0;
                  ALARM_LED = 1;
                  ALARM_BUZZER = 1;
              }
          }
          
          if (!is_filling && !alarm_on) {
              if (volume_percent > 70) {
                  VALVE_OUT = 1;
                  VALVE_IN = 0;
              } else if (volume_percent == 70) {
                  VALVE_OUT = 0;
                  VALVE_IN = 0;
              }
          }
      }
      
      // 3. Update LCD
      lcd_gotoxy(0, 0);
      sprintf(lcd_buffer, "Vol:%3d%% F:%d L/s", volume_percent, flow_rate);
      lcd_puts(lcd_buffer);
      
      lcd_gotoxy(0, 1);
      if (manual_discharge) {
          lcd_puts("Mode: Manual Out");
      } else if (alarm_on) {
          lcd_puts("ALARM! LOW LEVEL");
      } else if (is_filling) {
          sprintf(lcd_buffer, "Filling... %2ds ", fill_timer);
          lcd_puts(lcd_buffer);
      } else {
          sprintf(lcd_buffer, "Mode: Normal    ");
          lcd_puts(lcd_buffer);
      }
      
      delay_ms(100); // Small delay for loop stability
      }
}