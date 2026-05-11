
#include <avr/io.h>
#include <util/delay.h>

// Initialisation de l'UART à 9600 bauds
void uart_init() {
    unsigned int ubrr = F_CPU / 16 / 9600 - 1;
    UBRR0H = (unsigned char)(ubrr >> 8);
    UBRR0L = (unsigned char)ubrr;
    UCSR0B = (1 << RXEN0) | (1 << TXEN0); // Activer RX et TX
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00); // 8 bits de données
}

void uart_putchar(uint8_t data) {
    while (!(UCSR0A & (1 << UDRE0)));
    UDR0 = data;
}

uint8_t uart_getchar_nb(uint8_t *data) {
    if (UCSR0A & (1 << RXC0)) {
        *data = UDR0;
        return 1; // Donnée reçue
    }
    return 0; // Rien reçu
}

// Initialisation de l'ADC pour le Joystick
void adc_init() {
    ADMUX = (1 << REFS0); // Référence AVCC (5V)
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0); // Enable ADC, Prescaler 128
}

uint16_t adc_read(uint8_t ch) {
    ch &= 0b00000111;
    ADMUX = (ADMUX & 0xF8) | ch;
    ADCSRA |= (1 << ADSC); // Démarrer la conversion
    while (ADCSRA & (1 << ADSC)); // Attendre la fin
    return (ADC);
}

// Initialisation des Entrées/Sorties
void io_init() {
    DDRB |= (1 << DDB5); // PB5 en sortie (LED)

    // Boutons sur D2 à D6 (PD2 à PD6) en entrée avec Pull-Up
    DDRD &= ~((1 << DDD2) | (1 << DDD3) | (1 << DDD4) | (1 << DDD5) | (1 << DDD6));
    PORTD |= (1 << PORTD2) | (1 << PORTD3) | (1 << PORTD4) | (1 << PORTD5) | (1 << PORTD6);
}

int main(void) {
    uart_init();
    adc_init();
    io_init();

    uint8_t rx_data;

    while (1) {
        // --- 1. LECTURE DES ENTRÉES ---
        // Lecture ADC (0 à 1023). On décale de 5 bits pour avoir une valeur de 0 à 31 (5 bits utiles)
        uint8_t x_val = (adc_read(0) >> 5) & 0x1F;
        uint8_t y_val = (adc_read(1) >> 5) & 0x1F;

        // Lecture des boutons. Inversion car PULL-UP (LOW = pressé)
        uint8_t boutons = ~(PIND >> 2) & 0x1F;

        // --- 2. ENVOI DES TRAMES AU 16U2 ---
        uart_putchar(0xFF); // Octet de synchronisation
        uart_putchar((0 << 6) | boutons); // ID Boutons = 00
        uart_putchar((1 << 6) | x_val);   // ID Axe X = 01
        uart_putchar((2 << 6) | y_val);   // ID Axe Y = 10

        // --- 3. LECTURE DES ORDRES POUR LA LED ---
        if (uart_getchar_nb(&rx_data)) {
            if (rx_data == '1' || rx_data == 49) {
                PORTB |= (1 << PORTB5); // Allumer
            } else if (rx_data == '0' || rx_data == 48) {
                PORTB &= ~(1 << PORTB5); // Éteindre
            }
        }

        _delay_ms(10); // Petite pause pour ne pas saturer l'UART
    }
    return 0;
}
