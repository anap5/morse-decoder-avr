// I/O Registers definitions
#include <mega164.h>
#include <string.h> //fol. strlen()

#define LED_asteptare PORTB.0   //pinul 0 al portului B este configurat pentru a controla 
            //LED-ul care semnalizeaza starea de asteptare a unui nou input

// Declare your global variables here
volatile unsigned int Q = 0; //starea procesului secvential
volatile char c = 0;   //variabila in care se salveaza simbolul introdus '.' sau '-'

char buffer_stocare_0[6];  //avem maxim 5 simboluri + '\0'
unsigned char index_0 = 0;

char buffer_stocare_1[200];  //putem stoca pânã la 200 de caractere
unsigned char index_1 = 0;

 
volatile char flag_litera = 0;   //devine activ când a trecut 1 secunda
volatile int k_litera = 0;

volatile char flag_cuvant = 0;   //devine activ când au trecut 3 secunde
volatile int k_cuvant = 0; 

int k_SOS = 0;

int i = 0;
int l = 0;

//utilizarea unui hash simplu:
char tabel_hash[532]; 

int index_morse(char* p){    //p pointer la prima adresa din buffer_stocare_0
  int m = 0;  
  int index = 0;
  int n = strlen(p);  //= nr de caractere pana la intalnirea lui '\0'
                                    //p pointeaza la un sir de caractere terminat in '\0'
  for (i = 0; i< n; i++){   
    if(*(p+i) == '.'){
       
       m = m << 1; //se pune 0 pe prima pozitie
    
    } else { 
       
        m = (m << 1) | 1;
    }
        
  }  
  
  //numerele sunt stocate in zecimal chiar daca le-am scris in binar
  index = n*100 + m;
    return index;
}

char decodare(char *p){
    int index = index_morse(p);
    
    if(tabel_hash[index]){
        
        return tabel_hash[index];
    
    } 
}



// External Interrupt 0 service routine
interrupt [EXT_INT0] void ext_int0_isr(void)
{
// Place your code here
    c = '.';

    flag_litera = 0;
    flag_cuvant = 0;     
    
    k_litera = 0;
    k_cuvant = 0;
    
    LED_asteptare = 1;   //stinge becul in asteptare
      
}

// External Interrupt 1 service routine
interrupt [EXT_INT1] void ext_int1_isr(void)
{
// Place your code here
    c = '-';   

    flag_litera = 0;
    flag_cuvant = 0;      
    
    k_litera = 0;
    k_cuvant = 0;
    
    LED_asteptare = 1;   
 
}

// Timer 0 overflow interrupt service routine
interrupt [TIM0_OVF] void timer0_ovf_isr(void)
{
// Reinitialize Timer 0 value
TCNT0=0x3C;

// Place your code here
k_litera = (k_litera + 1) % 50;  //(20*50)ms = 1 sec.

if(k_litera == 0){
      flag_litera = 1;   //a trecut 1 secundã
}

k_cuvant  = (k_cuvant  + 1) % 150;  //(20*150)ms = 3 sec.

if(k_cuvant == 0){
      flag_cuvant = 1;   //au trecut 3 secunde
}

k_SOS = (k_SOS + 1) % 25;  
}

void main(void)
{
// Declare your local variables here
char val = 0;    //pentru Q = 1
int cnt = 20;    //pentru Q = 3

for (i = 0; i < 532; i++) {
        tabel_hash[i] = 0;
}  
    
    tabel_hash[201] = 'A'; tabel_hash[408] = 'B'; tabel_hash[410] = 'C'; 
    tabel_hash[304] = 'D'; tabel_hash[100] = 'E'; tabel_hash[402] = 'F'; 
    tabel_hash[306] = 'G'; tabel_hash[400] = 'H'; tabel_hash[200] = 'I'; 
    tabel_hash[407] = 'J'; tabel_hash[305] = 'K'; tabel_hash[404] = 'L';
    tabel_hash[203] = 'M'; tabel_hash[202] = 'N'; tabel_hash[307] = 'O'; 
    tabel_hash[406] = 'P'; tabel_hash[413] = 'Q'; tabel_hash[302] = 'R'; 
    tabel_hash[300] = 'S'; tabel_hash[101] = 'T'; tabel_hash[301] = 'U'; 
    tabel_hash[401] = 'V'; tabel_hash[303] = 'W'; tabel_hash[409] = 'X';
    tabel_hash[411] = 'Y'; tabel_hash[412] = 'Z'; tabel_hash[531] = '0'; 
    tabel_hash[515] = '1'; tabel_hash[507] = '2'; tabel_hash[503] = '3'; 
    tabel_hash[501] = '4'; tabel_hash[500] = '5'; tabel_hash[516] = '6'; 
    tabel_hash[524] = '7'; tabel_hash[528] = '8'; tabel_hash[530] = '9';
  

// Clock Oscillator division factor: 1
#pragma optsize-
CLKPR=(1<<CLKPCE);
CLKPR=(0<<CLKPCE) | (0<<CLKPS3) | (0<<CLKPS2) | (0<<CLKPS1) | (0<<CLKPS0);
#ifdef _OPTIMIZE_SIZE_
#pragma optsize+
#endif

// Input/Output Ports initialization
// Port A initialization
// Function: Bit7=In Bit6=In Bit5=In Bit4=In Bit3=In Bit2=In Bit1=In Bit0=In 
DDRA=(0<<DDA7) | (0<<DDA6) | (0<<DDA5) | (0<<DDA4) | (0<<DDA3) | (0<<DDA2) | (0<<DDA1) | (0<<DDA0);
// State: Bit7=T Bit6=T Bit5=T Bit4=T Bit3=T Bit2=T Bit1=T Bit0=T 
PORTA=(0<<PORTA7) | (0<<PORTA6) | (0<<PORTA5) | (0<<PORTA4) | (0<<PORTA3) | (0<<PORTA2) | (0<<PORTA1) | (0<<PORTA0);

// Port B initialization
// Function: Bit7=Out Bit6=Out Bit5=Out Bit4=Out Bit3=Out Bit2=Out Bit1=Out Bit0=Out 
DDRB=(1<<DDB7) | (1<<DDB6) | (1<<DDB5) | (1<<DDB4) | (1<<DDB3) | (1<<DDB2) | (1<<DDB1) | (1<<DDB0);
// State: Bit7=1 Bit6=1 Bit5=1 Bit4=1 Bit3=1 Bit2=1 Bit1=1 Bit0=1 
PORTB=(1<<PORTB7) | (1<<PORTB6) | (1<<PORTB5) | (1<<PORTB4) | (1<<PORTB3) | (1<<PORTB2) | (1<<PORTB1) | (1<<PORTB0);

// Port C initialization
// Function: Bit7=In Bit6=In Bit5=In Bit4=In Bit3=In Bit2=In Bit1=In Bit0=In 
DDRC=(0<<DDC7) | (0<<DDC6) | (0<<DDC5) | (0<<DDC4) | (0<<DDC3) | (0<<DDC2) | (0<<DDC1) | (0<<DDC0);
// State: Bit7=T Bit6=T Bit5=T Bit4=T Bit3=T Bit2=T Bit1=T Bit0=T 
PORTC=(0<<PORTC7) | (0<<PORTC6) | (0<<PORTC5) | (0<<PORTC4) | (0<<PORTC3) | (0<<PORTC2) | (0<<PORTC1) | (0<<PORTC0);

// Port D initialization
// Function: Bit7=In Bit6=In Bit5=In Bit4=In Bit3=In Bit2=In Bit1=In Bit0=In 
DDRD=(0<<DDD7) | (0<<DDD6) | (0<<DDD5) | (0<<DDD4) | (0<<DDD3) | (0<<DDD2) | (0<<DDD1) | (0<<DDD0);
// State: Bit7=P Bit6=P Bit5=P Bit4=P Bit3=P Bit2=P Bit1=P Bit0=P 
PORTD=(1<<PORTD7) | (1<<PORTD6) | (1<<PORTD5) | (1<<PORTD4) | (1<<PORTD3) | (1<<PORTD2) | (1<<PORTD1) | (1<<PORTD0);

// Timer/Counter 0 initialization
// Clock source: System Clock
// Clock value: 9,766 kHz
// Mode: Normal top=0xFF
// OC0A output: Disconnected
// OC0B output: Disconnected
// Timer Period: 20,07 ms
TCCR0A=(0<<COM0A1) | (0<<COM0A0) | (0<<COM0B1) | (0<<COM0B0) | (0<<WGM01) | (0<<WGM00);
TCCR0B=(0<<WGM02) | (1<<CS02) | (0<<CS01) | (1<<CS00);
TCNT0=0x3C;
OCR0A=0x00;
OCR0B=0x00;

// Timer/Counter 1 initialization
// Clock source: System Clock
// Clock value: Timer1 Stopped
// Mode: Normal top=0xFFFF
// OC1A output: Disconnected
// OC1B output: Disconnected
// Noise Canceler: Off
// Input Capture on Falling Edge
// Timer1 Overflow Interrupt: Off
// Input Capture Interrupt: Off
// Compare A Match Interrupt: Off
// Compare B Match Interrupt: Off
TCCR1A=(0<<COM1A1) | (0<<COM1A0) | (0<<COM1B1) | (0<<COM1B0) | (0<<WGM11) | (0<<WGM10);
TCCR1B=(0<<ICNC1) | (0<<ICES1) | (0<<WGM13) | (0<<WGM12) | (0<<CS12) | (0<<CS11) | (0<<CS10);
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
// OC2A output: Disconnected
// OC2B output: Disconnected
ASSR=(0<<EXCLK) | (0<<AS2);
TCCR2A=(0<<COM2A1) | (0<<COM2A0) | (0<<COM2B1) | (0<<COM2B0) | (0<<WGM21) | (0<<WGM20);
TCCR2B=(0<<WGM22) | (0<<CS22) | (0<<CS21) | (0<<CS20);
TCNT2=0x00;
OCR2A=0x00;
OCR2B=0x00;

// Timer/Counter 0 Interrupt(s) initialization
TIMSK0=(0<<OCIE0B) | (0<<OCIE0A) | (1<<TOIE0);

// Timer/Counter 1 Interrupt(s) initialization
TIMSK1=(0<<ICIE1) | (0<<OCIE1B) | (0<<OCIE1A) | (0<<TOIE1);

// Timer/Counter 2 Interrupt(s) initialization
TIMSK2=(0<<OCIE2B) | (0<<OCIE2A) | (0<<TOIE2);

// External Interrupt(s) initialization
// INT0: On
// INT0 Mode: Falling Edge
// INT1: On
// INT1 Mode: Falling Edge
// INT2: Off
// Interrupt on any change on pins PCINT0-7: Off
// Interrupt on any change on pins PCINT8-15: Off
// Interrupt on any change on pins PCINT16-23: Off
// Interrupt on any change on pins PCINT24-31: Off
EICRA=(0<<ISC21) | (0<<ISC20) | (1<<ISC11) | (0<<ISC10) | (1<<ISC01) | (0<<ISC00);
EIMSK=(0<<INT2) | (1<<INT1) | (1<<INT0);
EIFR=(0<<INTF2) | (1<<INTF1) | (1<<INTF0);
PCICR=(0<<PCIE3) | (0<<PCIE2) | (0<<PCIE1) | (0<<PCIE0);

// USART0 initialization
// USART0 disabled
UCSR0B=(0<<RXCIE0) | (0<<TXCIE0) | (0<<UDRIE0) | (0<<RXEN0) | (0<<TXEN0) | (0<<UCSZ02) | (0<<RXB80) | (0<<TXB80);

// USART1 initialization
// USART1 disabled
UCSR1B=(0<<RXCIE1) | (0<<TXCIE1) | (0<<UDRIE1) | (0<<RXEN1) | (0<<TXEN1) | (0<<UCSZ12) | (0<<RXB81) | (0<<TXB81);

// Analog Comparator initialization
// Analog Comparator: Off
// The Analog Comparator's positive input is
// connected to the AIN0 pin
// The Analog Comparator's negative input is
// connected to the AIN1 pin
ACSR=(1<<ACD) | (0<<ACBG) | (0<<ACO) | (0<<ACI) | (0<<ACIE) | (0<<ACIC) | (0<<ACIS1) | (0<<ACIS0);
ADCSRB=(0<<ACME);
// Digital input buffer on AIN0: On
// Digital input buffer on AIN1: On
DIDR1=(0<<AIN0D) | (0<<AIN1D);

// ADC initialization
// ADC disabled
ADCSRA=(0<<ADEN) | (0<<ADSC) | (0<<ADATE) | (0<<ADIF) | (0<<ADIE) | (0<<ADPS2) | (0<<ADPS1) | (0<<ADPS0);

// SPI initialization
// SPI disabled
SPCR=(0<<SPIE) | (0<<SPE) | (0<<DORD) | (0<<MSTR) | (0<<CPOL) | (0<<CPHA) | (0<<SPR1) | (0<<SPR0);

// TWI initialization
// TWI disabled
TWCR=(0<<TWEA) | (0<<TWSTA) | (0<<TWSTO) | (0<<TWEN) | (0<<TWIE);

// Globally enable interrupts
#asm("sei")

while (1)
      {
      // Place your code here
      switch (Q)
             {
             case 0: //Receptionarea intrarii
                 LED_asteptare = 0; //activ; asteptam un nou input  
                 
                 buffer_stocare_0[index_0] = c;
                        index_0++;
                        c = 0;
                                         
                 if(c) Q = 0;
                 
                 if(flag_litera == 1){
                        Q = 1; 
                 }
                 
                    break;

             case 1: //Decodificare 
                 if (index_0 >= 6) buffer_stocare_0[5] = '\0';  //daca index_0 >= 6 atunci la urmatoarea linie 
                                                                    //'\0' s-ar fi scris inafara vectorului                           
                 buffer_stocare_0[index_0] = '\0'; //sfarsitul unui sir de caractere 
                 
                 val = decodare(buffer_stocare_0); //numele vectorului este automat interpretat ca 
                                            //un pointer la primul elemen
                 buffer_stocare_1[index_1] = val; 
                    index_1++;
                    index_0 = 0;  //se rescrie de la 0, nu mai avem nevoie de valoarea converita
                    
                 if(index_1 >= 3){ 
                    if(buffer_stocare_1[index_1-1] == 'S' &&
                        buffer_stocare_1[index_1-2] == 'O' &&
                        buffer_stocare_1[index_1-3] == 'S'){
                  cnt = 20;
                            Q = 3;
                    }
                 } 
                 
                 if(c) Q = 0;
                 
                 if(flag_cuvant == 1){
                        Q = 2;
                 } 
                   
                    break; 
             
             case 2: //Separare cuvinte
                 buffer_stocare_1[index_1] = ' ';
                    index_1++;
                 
                 if(c) Q = 0;
                  
                    break;

             case 3:  //Regim de alerta
                 //10 sec = 0.5 sec * 20
                 while(cnt){   //while(cnt != 0) => 20 iteratii 
    
                    if(k_SOS == 0){
                        
                        PORTB = !PORTB; //aprindem/stingem LED-urile
                        cnt--;    
                       
                    }
                 } 
                 
                 buffer_stocare_1[index_1] = '\0';  
                        index_1++;
                 
                 l = strlen(buffer_stocare_1);
                 i = 0;
                 
                 for (i = 0; i < 3; i++) {
                    buffer_stocare_1[i] = buffer_stocare_1[l - 3 + i];     //buffer_stocare_1[]={'s', 'o', 's', ... }
                    
                 }                                                       
                    
                 for (i = l; i > 2; i--) {
                        buffer_stocare_1[i] = 0;          //buffer_stocare_1[]={'s', 'o', 's', '\0', '\0', ... '\0'} 
                 }  
                 
                 i++;
                 index_1 = i;
                 
                 if(c) Q = 0;
                 
                    break;
             }
      }
}
