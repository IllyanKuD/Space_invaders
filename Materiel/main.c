
#include <avr/io.h>
#include <util/delay.h>
// Inclusion retirée car on n'a plus besoin de abs() avec la nouvelle méthode

// --- UART ---
void uart_init(unsigned int baud) {
    unsigned int ubrr = F_CPU/16/baud-1;
    UBRR0H = (unsigned char)(ubrr>>8);
    UBRR0L = (unsigned char)ubrr;
    UCSR0B = (1<<RXEN0)|(1<<TXEN0);
    UCSR0C = (1<<UCSZ01)|(1<<UCSZ00);
}

void uart_putchar(uint8_t data) {
    while (!(UCSR0A & (1<<UDRE0)));
    UDR0 = data;
}

uint8_t uart_getchar(void) {
    if (UCSR0A & (1<<RXC0)) return UDR0;
    return 0;
}

// --- ADC (Joystick) ---
void adc_init() {
    // Référence de tension AVCC (5V), ADC sur 10 bits (ADLAR=0 par défaut)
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
    return ADC; // Retourne la valeur brute sur 10 bits
}

void init_io() {
    DDRB |= (1<<DDB5); // LED PB5 en sortie
    DDRD &= ~0x7C;     // Boutons D2-D6 en entrée
    PORTD |= 0x7C;     // Pull-ups activés
}

int main(void) {
    uart_init(9600);
    adc_init();
    init_io();

    // Variables pour stocker l'état précédent (initialisées à 255 pour forcer le 1er envoi)
    uint8_t last_x_5bit = 255;
    uint8_t last_y_5bit = 255;
    uint8_t last_boutons = 255;

    while (1) {
        // 1. Lecture Joystick (10 bits) -> conversion en 5 bits (0 à 31)
        // La correction est ici : on décale de 5 vers la droite (10 - 5 = 5 bits restants)
        uint8_t x_5bit = adc_read(0) >> 5;
        uint8_t y_5bit = adc_read(1) >> 5;

        // 2. Lecture Boutons (inversés car pull-up, puis décalés pour avoir 0 à 31)
        // Le décalage de 2 ici est correct car on lit les broches D2 à D6.
        uint8_t boutons = (~PIND & 0x7C) >> 2;

        // 3. Envoi SI ET SEULEMENT SI l'état a changé (conformément au sujet)
        if (x_5bit != last_x_5bit || y_5bit != last_y_5bit || boutons != last_boutons) {

            // Application stricte du protocole : [ID_Bit7 ID_Bit6] [Bit5=1] [Valeur 4-0]
            uint8_t msg_btn = (0 << 6) | (1 << 5) | (boutons & 0x1F); // ID 00
            uint8_t msg_x   = (1 << 6) | (1 << 5) | (x_5bit & 0x1F);  // ID 01
            uint8_t msg_y   = (2 << 6) | (1 << 5) | (y_5bit & 0x1F);  // ID 10

            // Envoi de la trame
            uart_putchar(0xFF);    // L'octet de synchronisation demandé
            uart_putchar(msg_btn);
            uart_putchar(msg_x);
            uart_putchar(msg_y);

            // Mise à jour des états
            last_x_5bit = x_5bit;
            last_y_5bit = y_5bit;
            last_boutons = boutons;
        }

        // 4. Gestion LED via la liaison série (depuis le PC/16u2)
        uint8_t c = uart_getchar();
        if (c == 49) PORTB |= (1<<PORTB5);       // Code ASCII '1'
        else if (c == 48) PORTB &= ~(1<<PORTB5); // Code ASCII '0'

        _delay_ms(10); // Courte pause pour la stabilité
    }
    return 0;
}
