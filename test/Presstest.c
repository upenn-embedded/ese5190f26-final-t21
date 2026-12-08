
#define F_CPU 16000000UL
#define BAUD 9600
#define UBRR_VALUE (F_CPU / 16 / BAUD - 1)

#include <avr/io.h>
#include <util/delay.h>
#include <stdio.h>

#define RED_LED PD6
#define GREEN_LED PD7

#define PRESSURE_THRESHOLD 500

void UART_Init(void)
{
    UBRR0H = (uint8_t)(UBRR_VALUE >> 8);
    UBRR0L = (uint8_t)UBRR_VALUE;

    UCSR0B = (1 << TXEN0);
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

void UART_SendChar(char data)
{
    while (!(UCSR0A & (1 << UDRE0)));
    UDR0 = data;
}

void UART_SendString(const char *str)
{
    while (*str)
    {
        UART_SendChar(*str++);
    }
}

void ADC_Init(void)
{
    DDRC &= ~(1 << PC0);
    PORTC &= ~(1 << PC0);

    ADMUX = (1 << REFS0);

    ADCSRA = (1 << ADEN) |
             (1 << ADPS2) |
             (1 << ADPS1) |
             (1 << ADPS0);

    DIDR0 |= (1 << ADC0D);
}

uint16_t ADC_Read(void)
{
    ADCSRA |= (1 << ADSC);

    while (ADCSRA & (1 << ADSC));

    return ADC;
}

void LED_Init(void)
{
    DDRD |= (1 << RED_LED) |
            (1 << GREEN_LED);

    PORTD &= ~((1 << RED_LED) |
               (1 << GREEN_LED));
}

int main(void)
{
    uint16_t pressure;
    char buffer[64];

    UART_Init();
    ADC_Init();
    LED_Init();

    UART_SendString("Pressure Sensor Test\r\n");

    while (1)
    {
        pressure = ADC_Read();

        if (pressure >= PRESSURE_THRESHOLD)
        {
            // High pressure: red LED ON
            PORTD |= (1 << RED_LED);
            PORTD &= ~(1 << GREEN_LED);

            snprintf(buffer, sizeof(buffer),
                     "Pressure: %u | RED\r\n",
                     (unsigned int)pressure);
        }
        else
        {
            // Low pressure: green LED ON
            PORTD &= ~(1 << RED_LED);
            PORTD |= (1 << GREEN_LED);

            snprintf(buffer, sizeof(buffer),
                     "Pressure: %u | GREEN\r\n",
                     (unsigned int)pressure);
        }

        UART_SendString(buffer);

        _delay_ms(200);
    }
}
