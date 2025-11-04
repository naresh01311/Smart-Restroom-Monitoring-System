// PIC16F887 Configuration Bit Settings

// 'C' source line config statements

// CONFIG1
#pragma config FOSC = HS        // Oscillator Selection bits (HS oscillator: High-speed crystal/resonator on RA6/OSC2/CLKOUT and RA7/OSC1/CLKIN)
#pragma config WDTE = OFF       // Watchdog Timer Enable bit (WDT disabled and can be enabled by SWDTEN bit of the WDTCON register)
#pragma config PWRTE = OFF      // Power-up Timer Enable bit (PWRT disabled)
#pragma config MCLRE = ON       // RE3/MCLR pin function select bit (RE3/MCLR pin function is MCLR)
#pragma config CP = OFF         // Code Protection bit (Program memory code protection is disabled)
#pragma config CPD = OFF        // Data Code Protection bit (Data memory code protection is disabled)
#pragma config BOREN = ON       // Brown Out Reset Selection bits (BOR enabled)
#pragma config IESO = ON        // Internal External Switchover bit (Internal/External Switchover mode is enabled)
#pragma config FCMEN = ON      // Fail-Safe Clock Monitor Enabled bit (Fail-Safe Clock Monitor is enabled)
#pragma config LVP = OFF        // Low Voltage Programming Enable bit (RB3 pin has digital I/O, HV on MCLR must be used for programming)

// CONFIG2
#pragma config BOR4V = BOR40V   // Brown-out Reset Selection bit (Brown-out Reset set to 4.0V)
#pragma config WRT = OFF        // Flash Program Memory Self Write Enable bits (Write protection off)

// #pragma config statements should precede project file includes.
// Use project enums instead of #define for ON and OFF.


#include <xc.h>
#include <string.h>
#define _XTAL_FREQ 20000000
#define RS RD6  // Define pin connections for LCD control signals
#define RW RE2
#define EN RD7
#define LCD PORTB // Define data port for LCD communication 
#define p 1
#define a1 2
#define s1 3
#define s2 4
int r=0;
void delay(unsigned int d) { // Simple delay function
    while (d--);
}

void pulse() 
{ 
    EN = 1;
    delay(1000);
    EN = 0;
    delay(1000);
}



void type() 
{
    RS = 0;     // Select command register
    RW = 0;     // Set write operation
    LCD = 0x38;
    
    pulse();
}

void UART_Init(void) 
{
    TRISC6 = 0; // TX pin set as output
    TRISC7 = 1; // RX pin set as input
    SPBRG = 31; // Baud rate 9600 for 20MHz
    BRGH = 0;   // High-speed baud rate
    SYNC = 0;   // Asynchronous
    SPEN = 1;   // Enable serial port
    TXEN = 1;   // Enable transmission
    CREN = 1;   // Enable continuous reception
}

void UART_Write(char data) 
{
    
    while(!TXIF); // Wait for buffer to be empty
    TXREG = data;
}

void UART_Write_Text(char *text) 
{
    for(int i = 0; i < strlen(text); i++) 
    {
        UART_Write(text[i]);
    }
}



void clear() 
{
    RS = 0;     // Select command register
    RW = 0;     // Set write operation
    LCD = 0x01;
    
    pulse();
}


void on() 
{
    RS = 0;     // Select command register
    RW = 0;     // Set write operation
    LCD = 0x0E; 
    pulse();
}

void one()
{
    RS = 0;     // Select command register
    RW = 0;     // Set write operation
    LCD = 0x1C; 
    pulse();
}

void dec()
{ 
    RS = 0;     // Select command register
    RW = 0;     // Set write operation
    LCD = 0X06; // Send set DDRAM address command
    pulse();
}

void address()
{ 
    RS = 0;     // Select command register
    RW = 0;     // Set write operation
    LCD = 0X80; // Send set DDRAM address command
    pulse();
}

void address1()
{ 
    RS = 0;     // Select command register
    RW = 0;     // Set write operation
    LCD = 0XC1; // Send set DDRAM address command
    pulse();
}
void data(char data)
{ 

    RS = 1;     // Select data register
    RW = 0;    // Set write operation       
    LCD = data;  // Send the character 'B'
    pulse();
     
    
}


void word(char *str)
{ 
    while(*str)
    {
        data(*str++);
    }
}




int keypad()
{
    PORTC = 0x00;  // Clear PORTB
    TRISC = 0x0F;  // Set lower 4 pins (RB0-RB3) as inputs, upper 4 as outputs
    ANSEL = 0;     // Disable analog on PORTB
    ANSELH = 0;
    while(1)
    {
        
        // Column 1 - RB4 = 1, others are 0
        RC4 = 1; RC5 = 0; RD4 = 0; RD5 = 0;  // Activate column 1
        if (RC0 == 1) { __delay_ms(20); word("1"); return 1; }
        if (RC1 == 1) { __delay_ms(20);  word("4"); return 4; }
        if (RC2 == 1) { __delay_ms(20);  word("7"); return 7; }
        if (RC3 == 1) { __delay_ms(20); word("*"); return 10; }

        // Column 2 - RB5 = 1, others are 0
        RC4 = 0; RC5 = 1; RD4 = 0; RD5 = 0;  // Activate column 2
        if (RC0 == 1) { __delay_ms(20); word("2"); return 2; }
        if (RC1 == 1) { __delay_ms(20);  word("5"); return 5; }
        if (RC2 == 1) { __delay_ms(20);  word("8"); return 8; }
        if (RC3 == 1) { __delay_ms(20);  word("0"); return 0; }
          
        // Column 3 - RB6 = 1, others are 0
        RC4 = 0; RC5 = 0; RD4 = 1; RD5 = 0;  // Activate column 3
        if (RC0 == 1) { __delay_ms(20);  word("3"); return 3; }
        if (RC1 == 1) { __delay_ms(20);  word("6"); return 6; }
        if (RC2 == 1) { __delay_ms(20);  word("9"); return 9; }
        if (RC3 == 1) { __delay_ms(20);  word("#"); return 11; }
    }
}


int pass()
{
    int a, b, c,d;
    clear();
    address();
    word("ENTER THE PASSWORD");
    address1();

    // Wait for user to enter 4 digits
    a = keypad();  // Get first digit
    __delay_ms(200); // Add delay to avoid multiple key presses
    b = keypad();  // Get second digit
    __delay_ms(200); // Add delay to avoid multiple key presses
    c = keypad();  // Get third digit
    __delay_ms(200); // Add delay to avoid multiple key presses
    d = keypad();  // Get fourth digit
    __delay_ms(200); // Add delay to avoid multiple key presses

    // Compare entered password
    if (a == p && b == a1 && c == s1 && d == s2)
    {
       
        clear();
        address();
        word("CORRECT PASSWORD");
        __delay_ms(500);
        return 1;  // Password correct
    }
    else
    {
        clear();
        address();
        word("WRONG PASSWORD");
        __delay_ms(500);
        return 0;  // Password incorrect
    }
}

void sms(int a)
{
    clear();
                // Show "SENDING..." on LCD
    if(a==0)
                {
         word("SENDING...");
    // AT commands for SIM800L to send SMS
                UART_Write_Text("AT\r");
                __delay_ms(1000);
                UART_Write_Text("AT+CMGF=1\r"); // Set SMS mode to text
                __delay_ms(1000);
                UART_Write_Text("AT+CMGS=\"7598377723\"\r"); // PHONE NUMBER
                __delay_ms(1000);
                UART_Write_Text("CLEANING REQUESTED FROM 1ST FLOOR BATHROOM CLEAN AS SOON AS POSSIBLE\r"); // Message content
                __delay_ms(1000);
                UART_Write(0x1A); // Send Ctrl+Z to send SMS
                __delay_ms(5000);
                clear();
                word("SMS SENDED"); // Show "SMS SENT" on LCD
                __delay_ms(400);
                 clear();   
                 address();
                   word("MSG PASSED TO");     // Display character 'B'
                   address1(); // Set cursor to first line, first column
                   word("CLEANING DEPT...");
                   __delay_ms(1000);
                r++;
                }
                else if(a==1)
                    {
                     word("SENDING...");
         UART_Write_Text("AT\r");
                __delay_ms(1000);
                UART_Write_Text("AT+CMGF=1\r"); // Set SMS mode to text
                __delay_ms(1000);
                UART_Write_Text("AT+CMGS=\"7825898981\"\r"); // PHONE NUMBER
                __delay_ms(1000);
                UART_Write_Text("NOBODY ATENDED THE REQUESTED FROM 1ST FLOOR BATHROOM\r"); // Message content
                __delay_ms(1000);
                UART_Write(0x1A); // Send Ctrl+Z to send SMS
                __delay_ms(5000);
                clear();
                word("SMS SENDED"); // Show "SMS SENT" on LCD
                __delay_ms(400);
                 clear();   
                 address();
                word("MSG PASSED TO");     // Display character 'B'
                address1(); // Set cursor to first line, first column
                word("MANAGEMENT DEPT...");
                __delay_ms(1000);
                r++;
                }
                else if(a==2)
                {
                     word("SENDING...");
    // AT commands for SIM800L to send SMS
                UART_Write_Text("AT\r");
                __delay_ms(1000);
                UART_Write_Text("AT+CMGF=1\r"); // Set SMS mode to text
                __delay_ms(1000);
                UART_Write_Text("AT+CMGS=\"7598377723\"\r"); // PHONE NUMBER
                __delay_ms(1000);
                UART_Write_Text("BATHROOM CLEANED AND RESETED\r"); // Message content
                __delay_ms(1000);
                UART_Write(0x1A); // Send Ctrl+Z to send SMS
                __delay_ms(5000);
                clear();
                word("SMS SENDED"); // Show "SMS SENT" on LCD
                   __delay_ms(1000);
                r++;
                }

}

void spray()
{
    RA3=1;// spray activated
    __delay_ms(5000);
    RA3=0;
    r++;
}

void main(void) {
   
    PORTA=TRISA=0X03;
    PORTB=TRISB=0X00;
     PORTD = 0x00; 
    TRISD = 0x00; 
    PORTE = 0x00; 
    TRISE = 0X03; 
    ANSEL=ANSELH= 0x00;
    int s,z=0,x=1,y=2,u;
    RA0=0;
    UART_Init();
    type();   // Initialize LCD in 8-bit mode, 2 lines, 5x7 font
    on();     // Turn on LCD display and cursor
     address(); // Set cursor to first line, first column
     clear();
        word("SMART BATHROOM");
    int a=0;
    while(1)
    {
    if(RE0)
    {
        __delay_ms(500);
        a++;
        r=0;
        clear();
    }
     
    if(RA1==0)
    {
        clear();
        word("SMELL DETECTED");
        __delay_ms(8000);
        a++;
        r=0;
        clear();
    }
    if(a==1)
        {
            RD0=1; //ROOM SPRAY
            RD1=0;
            RD2=0;
            address(); // Set cursor to first line, first column
        word("SPRAY");     // Display character 'B'
        address1(); // Set cursor to first line, first column
        word("ACTIVATED...");   
        if (r==0)spray();
        } 
    else if(a==2)
        {
            RD1=1; //pass message to cleaning department
            RD0=0;
            RD2=0;
            
        
                
                if (r==0)sms(z);
           
                
           }
    else if(a==3)
        {
            RD2=1; //pass message to management department
            RD1=0;
            RD0=0;
              
                 if (r==0)sms(x);
        }
    else if(a>3){  
        address();
        word("MSG PASSED");
    }
        if(RE1==1)
        {
            clear();
            s=pass();
            
            if(s==1)
                {
                if (r==0)sms(y);
                a=0; //reset
                RD0=0;
                RD1=0;
                RD2=0;
                clear();
                address(); // Set cursor to first line, first column
                
            word("RESET...");
            
                __delay_ms(2000);
                clear();
                 word("SMART BATHROOM");
                }
            else
            {
                clear();
                 word("SMART BATHROOM");
            }
        }
    
    if(RA0==0) //signal from IR sensor
    {
        __delay_ms(2000);   
        u=1;
    }
    
    if(u==1&&RA0==1)
    {
        RA2=1;//activate flush
        __delay_ms(3000);        
        u=0;
        RA2=0;
    }
    }
    return;
}