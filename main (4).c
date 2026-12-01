
#define F_CPU 16000000UL

#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>

// Inicializacion UART
void UART_init(void)
{
    uint16_t ubrr = 103;

    UCSR0A = 0;

    UBRR0H = (uint8_t)(ubrr >> 8);
    UBRR0L = (uint8_t)(ubrr);

    // Habilitar transmision, recepcion e interrupcion de recepcion
    UCSR0B = (1 << RXEN0) |
             (1 << TXEN0) |
             (1 << RXCIE0);

    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

// Transmitir un dato
void UART_Transmit(uint8_t data)
{
    while (!(UCSR0A & (1 << UDRE0)))
    {
    }

    UDR0 = data;
}

// Interrupcion de recepcion UART
ISR(USART_RX_vect)
{
    uint8_t dato = UDR0;

    if (dato == '\r')
    {
        UART_Transmit('\r');
        UART_Transmit('\n');
    }
    else if (dato != '\n')
    {
        UART_Transmit(dato);
    }
}

// Programa principal
int main(void)
{
    UART_init();

    // Habilitar interrupciones globales
    sei();

    while (1)
    {
        // El microcontrolador espera las interrupciones
    }

    return 0;
}// eco con interrucciones


