#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>

// --- UART ---
void uart_init(unsigned int baud) {
    unsigned int ubrr = F_CPU/16/baud-1;
    UBRR0H = (unsigned char)(ubrr>>8);
    UBRR0L = (unsigned char)ubrr;
    UCSR0B = (1<<RXEN0)|(1<<TXEN0);
    UCSR0C = (1<<UCSZ01)|(1<<UCSZ00);
}

void uart_putchar(char data) {
    while (!(UCSR0A & (1<<UDRE0)));
    UDR0 = data;
}

char uart_getchar(void) {
    if (UCSR0A & (1<<RXC0)) return UDR0;
    return 0;
}

// --- ADC (Joystick) ---
void adc_init() {
    // Référence de tension AVCC (5V)
    ADMUX = (1<<REFS0);
    // Activer l'ADC et régler le prescaler à 128 (16MHz/128 = 125KHz)
    ADCSRA = (1<<ADEN)|(1<<ADPS2)|(1<<ADPS1)|(1<<ADPS0);
}

uint16_t adc_read(uint8_t channel) {
    // Sélectionner le canal (0 pour A0, 1 pour A1)
    ADMUX = (ADMUX & 0xF0) | (channel & 0x0F);
    // Lancer la conversion
    ADCSRA |= (1<<ADSC);
    // Attendre la fin
    while(ADCSRA & (1<<ADSC));
    return ADC;
}

void init_io() {
    DDRB |= (1<<DDB5); // LED
    DDRD &= ~0x7C;     // Boutons D2-D6 en entrée
    PORTD |= 0x7C;    // Pull-ups activés
}

int main(void) {
    uart_init(9600);
    adc_init();
    init_io();

    uint16_t last_x = 0, last_y = 0;
    unsigned char last_boutons = 0;

    while (1) {
        // 1. Lecture Joystick
        uint16_t x = adc_read(0); // A0
        uint16_t y = adc_read(1); // A1

        // 2. Lecture Boutons (inversés : 1 si pressé)
        unsigned char boutons = (~PIND & 0x7C) >> 2;

        // 3. Envoi si changement significatif (seuil de 10 pour le joystick)
        if (abs(x - last_x) > 10 || abs(y - last_y) > 10 || boutons != last_boutons) {

            uart_putchar('X');
            uart_putchar((x >> 2) + 32); // On compresse en 8 bits pour le test
            uart_putchar('Y');
            uart_putchar((y >> 2) + 32);
            uart_putchar('B');
            uart_putchar(boutons + '0');
            uart_putchar('\n');

            last_x = x;
            last_y = y;
            last_boutons = boutons;
        }

        // Gestion LED
        char c = uart_getchar();
        if (c == '1') PORTB |= (1<<PORTB5);
        else if (c == '0') PORTB &= ~(1<<PORTB5);

        _delay_ms(50);
    }
    return 0;
}
