// ZAHRA HEYDARI - 402223028

#include <mega32.h>
#include <stdio.h>
#include <delay.h>
#include <string.h>

// Alphanumeric LCD functions
#include <alcd.h>

//function prototype
char get_key();
void check_password();

// Declare your global variables here

//password
char password[] = "*14$";
char entered[5];
char correctpassword = 0;
int index = 0;
unsigned char keycode;



//seven segment (0-F)
unsigned char i=0;
unsigned char digit[16]={0x3f,0x06,0x5b,0x4f,0x66,0x6d,0x7d,0x07,0x7f,0x6f,0x5f,0x7c,0x39,0x5e,0x79,0x71 };

//LCD position
unsigned char pos=0;

//timer
int segtimer=0;
int botton1timer=0;
int botton2timer=0;

//pushbotton
int botton1=0;
int botton2=0;
int count = 0;
int keypad=0;


// External Interrupt 0 service routine
interrupt [EXT_INT0] void ext_int0_isr(void)
{
// Place your code here

}

// External Interrupt 1 service routine
interrupt [EXT_INT1] void ext_int1_isr(void)
{
// Place your code here
}

// External Interrupt 2 service routine

interrupt [EXT_INT2] void ext_int2_isr(void)
{
// Place your code here
keypad=1;
}
// Timer 0 overflow interrupt service routine
interrupt [TIM0_OVF] void timer0_ovf_isr(void)
{
     
    botton1timer ++;
    
    botton2timer ++;
   

    //seven segment 
    segtimer ++; //32ms 
    if (correctpassword == 0)
    {
    PORTA = digit[i];
    if(segtimer>4)
    { 
        segtimer = 0; 
        i++;  
        if (i==16)
        {
            i=0;
        }
    }
    } 
}

void main(void)
{
// Declare your local variables here

// Input/Output Ports initialization
// Port A initialization
// Function: Bit7=Out Bit6=Out Bit5=Out Bit4=Out Bit3=Out Bit2=Out Bit1=Out Bit0=Out 
DDRA=(1<<DDA7) | (1<<DDA6) | (1<<DDA5) | (1<<DDA4) | (1<<DDA3) | (1<<DDA2) | (1<<DDA1) | (1<<DDA0);
// State: Bit7=0 Bit6=0 Bit5=0 Bit4=0 Bit3=0 Bit2=0 Bit1=0 Bit0=0 
PORTA=(0<<PORTA7) | (0<<PORTA6) | (0<<PORTA5) | (0<<PORTA4) | (0<<PORTA3) | (0<<PORTA2) | (0<<PORTA1) | (0<<PORTA0);

// Port B initialization
// Function: Bit7=Out Bit6=Out Bit5=Out Bit4=Out Bit3=Out Bit2=In Bit1=Out Bit0=Out 
DDRB=(1<<DDB7) | (1<<DDB6) | (1<<DDB5) | (1<<DDB4) | (1<<DDB3) | (0<<DDB2) | (1<<DDB1) | (1<<DDB0);
// State: Bit7=0 Bit6=0 Bit5=0 Bit4=0 Bit3=0 Bit2=P Bit1=0 Bit0=0 
PORTB=(0<<PORTB7) | (0<<PORTB6) | (0<<PORTB5) | (0<<PORTB4) | (0<<PORTB3) | (1<<PORTB2) | (0<<PORTB1) | (0<<PORTB0);

// Port C initialization
// Function: Bit7=In Bit6=In Bit5=In Bit4=In Bit3=Out Bit2=Out Bit1=Out Bit0=Out 
DDRC=(0<<DDC7) | (0<<DDC6) | (0<<DDC5) | (0<<DDC4) | (0<<DDC3) | (0<<DDC2) | (0<<DDC1) | (0<<DDC0);
// State: Bit7=T Bit6=T Bit5=T Bit4=T Bit3=0 Bit2=0 Bit1=0 Bit0=0 
PORTC=(0<<PORTC7) | (0<<PORTC6) | (0<<PORTC5) | (0<<PORTC4) | (0<<PORTC3) | (0<<PORTC2) | (0<<PORTC1) | (0<<PORTC0);

// Port D initialization
// Function: Bit7=In Bit6=In Bit5=In Bit4=In Bit3=In Bit2=In Bit1=In Bit0=In 
DDRD=(0<<DDD7) | (0<<DDD6) | (0<<DDD5) | (0<<DDD4) | (0<<DDD3) | (0<<DDD2) | (0<<DDD1) | (0<<DDD0);
// State: Bit7=P Bit6=P Bit5=P Bit4=P Bit3=P Bit2=P Bit1=P Bit0=P 
PORTD=(1<<PORTD7) | (1<<PORTD6) | (1<<PORTD5) | (1<<PORTD4) | (1<<PORTD3) | (1<<PORTD2) | (1<<PORTD1) | (1<<PORTD0);

// Timer/Counter 0 initialization
// Clock source: System Clock
// Clock value: 7.813 kHz
// Mode: Normal top=0xFF
// OC0 output: Disconnected
// Timer Period: 32.768 ms
TCCR0=(0<<WGM00) | (0<<COM01) | (0<<COM00) | (0<<WGM01) | (1<<CS02) | (0<<CS01) | (1<<CS00);
TCNT0=0x00;
OCR0=0x00;

// Timer/Counter 1 initialization
// Clock source: System Clock
// Clock value: 7.813 kHz
// Mode: Normal top=0xFFFF
// OC1A output: Disconnected
// OC1B output: Disconnected
// Noise Canceler: Off
// Input Capture on Falling Edge
// Timer Period: 8.3886 s
// Timer1 Overflow Interrupt: Off
// Input Capture Interrupt: Off
// Compare A Match Interrupt: Off
// Compare B Match Interrupt: Off
TCCR1A=(0<<COM1A1) | (0<<COM1A0) | (0<<COM1B1) | (0<<COM1B0) | (0<<WGM11) | (0<<WGM10);
TCCR1B=(0<<ICNC1) | (0<<ICES1) | (0<<WGM13) | (0<<WGM12) | (1<<CS12) | (0<<CS11) | (1<<CS10);
TCNT1H=0x00;
TCNT1L=0x00;
ICR1H=0x00;
ICR1L=0x00;
OCR1AH=0x00;
OCR1AL=0x00;
OCR1BH=0x00;
OCR1BL=0x00;

// Timer/Counter 2 initialization
// Clock source: System Clock
// Clock value: Timer2 Stopped
// Mode: Normal top=0xFF
// OC2 output: Disconnected
ASSR=0<<AS2;
TCCR2=(0<<PWM2) | (0<<COM21) | (0<<COM20) | (0<<CTC2) | (0<<CS22) | (0<<CS21) | (0<<CS20);
TCNT2=0x00;
OCR2=0x00;

// Timer(s)/Counter(s) Interrupt(s) initialization
TIMSK=(0<<OCIE2) | (0<<TOIE2) | (0<<TICIE1) | (0<<OCIE1A) | (0<<OCIE1B) | (0<<TOIE1) | (0<<OCIE0) | (1<<TOIE0);

// External Interrupt(s) initialization
// INT0: On
// INT0 Mode: Falling Edge
// INT1: On
// INT1 Mode: Falling Edge
// INT2: On
// INT2 Mode: Falling Edge
GICR|=(1<<INT1) | (1<<INT0) | (1<<INT2);
MCUCR=(1<<ISC11) | (0<<ISC10) | (1<<ISC01) | (0<<ISC00);
MCUCSR=(0<<ISC2);
GIFR=(1<<INTF1) | (1<<INTF0) | (1<<INTF2);

// USART initialization
// USART disabled
UCSRB=(0<<RXCIE) | (0<<TXCIE) | (0<<UDRIE) | (0<<RXEN) | (0<<TXEN) | (0<<UCSZ2) | (0<<RXB8) | (0<<TXB8);

// Analog Comparator initialization
// Analog Comparator: Off
// The Analog Comparator's positive input is
// connected to the AIN0 pin
// The Analog Comparator's negative input is
// connected to the AIN1 pin
ACSR=(1<<ACD) | (0<<ACBG) | (0<<ACO) | (0<<ACI) | (0<<ACIE) | (0<<ACIC) | (0<<ACIS1) | (0<<ACIS0);
SFIOR=(0<<ACME);

// ADC initialization
// ADC disabled
ADCSRA=(0<<ADEN) | (0<<ADSC) | (0<<ADATE) | (0<<ADIF) | (0<<ADIE) | (0<<ADPS2) | (0<<ADPS1) | (0<<ADPS0);

// SPI initialization
// SPI disabled
SPCR=(0<<SPIE) | (0<<SPE) | (0<<DORD) | (0<<MSTR) | (0<<CPOL) | (0<<CPHA) | (0<<SPR1) | (0<<SPR0);

// TWI initialization
// TWI disabled
TWCR=(0<<TWEA) | (0<<TWSTA) | (0<<TWSTO) | (0<<TWEN) | (0<<TWIE);

// Alphanumeric LCD initialization
// Connections are specified in the
// Project|Configure|C Compiler|Libraries|Alphanumeric LCD menu:
// RS - PORTB Bit 0
// RD - PORTB Bit 1
// EN - PORTB Bit 3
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
      // LCD
      if ( correctpassword == 0)
      {
      check_password();
      } 
      else
      {
       //correct password 
        
            
             
      //first push botton -  ÕÑÝÇ ÝÔÑÏå ÔÏä
      if (botton1 == 0)
      { 
        if ( PIND.2 == 0)
        { 
            botton1timer = 0; 
            botton1=1;
            pos ++;
            if ( pos == 4){
                pos = 1;
            }
            
            //first position
        if ( botton1==1 && pos == 1)
        {  
            //lcd_clear();
            lcd_gotoxy(0,0);
            lcd_puts("1.LED     <=    ");
            lcd_gotoxy(0,1);
            lcd_puts("2.BUZZER        ");
        }
        //second position
        if ( botton1==1 && pos == 2)
        {   
            //lcd_clear();
            lcd_gotoxy(0,0);
            lcd_puts("1.LED           ");
            lcd_gotoxy(0,1);
            lcd_puts("2.BUZZER   <=   ");
        }
        //third position 
        if ( botton1==1 && pos == 3)
        {      
            //lcd_clear();
            lcd_gotoxy(0,0);
            lcd_puts("3.RELAY   <=    \n                ");   
        }    
            
        }
      }
      else{
        if (botton1timer > 30){
            botton1 = 0;
            }
      } 
      
      
      //second push botton - ÝÔÑÏå æ ÈÑÏÇÔÊå ÔÏä
      if ( botton2 == 0)
      {  
        if (PIND.3 == 0)
        { 
            botton2timer = 0;
            botton2 = 1;
        }
        else
        {
            if(botton2timer > 30)
            {
                if (PIND.3 == 0)
                { 
                    botton2timer = 0;
                }
                else
                {
                    botton2=0;
                    //amal 
                    count++;  
                    //lcd_clear();
                    // select LED
                    if ((count%2 == 1)&& botton2==1 && pos == 1)
                    {
                        //lcd_clear();
                        lcd_gotoxy(0,0);
                        lcd_puts("LED                             ");
                        PINC.0 = 1;
                        PORTA= 0x06;
                    } 
                    
                    // select BUZZER
                    if ((count%2 == 1)&& botton2==1 && pos == 2)
                    {
                        //lcd_clear();
                        lcd_gotoxy(0,0);
                        lcd_puts("BUZZER                           ");
                        PINC.1 = 1;
                        PORTA= 0x5b ;
                        delay_ms(1000);
                        PINC.1 = 0;
                    } 
                    
                    // select RELAY
                    if ((count%2 == 1)&& botton2==1 && pos == 3)
                    {
                        //lcd_clear();
                        lcd_gotoxy(0,0);
                        lcd_puts("RELAY                             ");
                        PINC.2 = 1;
                        PORTA= 0x4f ;
                    } 
                     
                    if ((count%2 == 0) && pos == 1)
        {  
            //lcd_clear();
            lcd_gotoxy(0,0);
            lcd_puts("1.LED     <=    ");
            lcd_gotoxy(0,1);
            lcd_puts("2.BUZZER        ");
        }
        //second position
        if ((count%2 == 0)  && pos == 2)
        {   
            //lcd_clear();
            lcd_gotoxy(0,0);
            lcd_puts("1.LED           ");
            lcd_gotoxy(0,1);
            lcd_puts("2.BUZZER   <=   ");
        }
        //third position 
        if ((count%2 == 0)  && pos == 3)
        {      
            //lcd_clear();
            lcd_gotoxy(0,0);
            lcd_puts("3.RELAY   <=    \n                ");   
        }    
                    
                } 
            }
        }
      }
                    
                    
      
      
      
      
      }
      
      
      }
      
}



// get key function
char get_key()
{
    unsigned char key_map[16] = { '7','8','9','$' , '4','5','6','B' , '1','2','3','C' , '*','0','#','D' };

    keycode = (PINC >> 4) & 0x0F;
    return key_map[keycode];
    
    
}

// check password
void check_password()
{
    lcd_clear();
    lcd_puts("Enter Password:\n");
    index = 0;
    while (index < 4)
    {   
        if(keypad)
        {  
        char key = get_key();
        keypad=0;
        if (key)
        {
            entered[index++] = key;
            lcd_puts("*");
        }
        }
    }
    
    entered[4] = '\0';
    
    if (strcmp (entered,password) == 0)
    {
        correctpassword = 1;
        lcd_clear();
        lcd_puts("Correct!"); 
        
        //delay_ms(10);
    }
    else
    {
        lcd_clear();
        lcd_puts("Wrong Password!\nentered:");
        lcd_puts(entered);
        delay_ms(1000);
    }
       
}
