
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <libusb-1.0/libusb.h>

#define MY_VENDOR_ID  0x03EB
#define MY_PRODUCT_ID 0x2044

libusb_device_handle *handle = NULL;
uint8_t endpoint_out_addr = 0;
int claimed_interface_number = -1;

void find_and_open_joystick() {
    libusb_device **devs;
    ssize_t cnt = libusb_get_device_list(NULL, &devs);
    if (cnt < 0) exit(1);

    for (ssize_t i = 0; i < cnt; i++) {
        struct libusb_device_descriptor desc;
        libusb_get_device_descriptor(devs[i], &desc);

        if (desc.idVendor == MY_VENDOR_ID && desc.idProduct == MY_PRODUCT_ID) {
            libusb_open(devs[i], &handle);
            break;
        }
    }
    libusb_free_device_list(devs, 1);
}

void get_config_and_claim() {
    struct libusb_config_descriptor *config;
    libusb_device *dev = libusb_get_device(handle);

    libusb_get_active_config_descriptor(dev, &config);

    for (int i = 0; i < config->bNumInterfaces; i++) {
        const struct libusb_interface_descriptor *inter = config->interface[i].altsetting;

        if (inter->bInterfaceClass == LIBUSB_CLASS_VENDOR_SPEC) {
            int num = inter->bInterfaceNumber;
            if (libusb_claim_interface(handle, num) == 0) {
                claimed_interface_number = num;
                for (int e = 0; e < inter->bNumEndpoints; e++) {
                    uint8_t addr = inter->endpoint[e].bEndpointAddress;
                    if ((addr & LIBUSB_ENDPOINT_DIR_MASK) == LIBUSB_ENDPOINT_OUT) {
                        endpoint_out_addr = addr;
                        break;
                    }
                }
            }
        }
    }
    libusb_free_config_descriptor(config);
}

void release_and_close() {
    if (handle) {
        if (claimed_interface_number != -1) {
            libusb_release_interface(handle, claimed_interface_number);
        }
        libusb_close(handle);
    }
}

// Nouvelle fonction pour envoyer un ordre simple
void send_led_command(unsigned char command) {
    int transferred;
    int err = libusb_interrupt_transfer(handle, endpoint_out_addr, &command, 1, &transferred, 1000);
    if (err) {
        fprintf(stderr, "Erreur d'envoi USB : %s\n", libusb_strerror(err));
    }
}

int main() {
    if (libusb_init(NULL) < 0) return 1;

    find_and_open_joystick();
    if (!handle) {
        printf("Manette introuvable.\n");
        libusb_exit(NULL);
        return 1;
    }

    get_config_and_claim();

    if (endpoint_out_addr != 0) {
        printf("\n--- MODE INTERACTIF LED ---\n");
        printf("Tapez '1' puis Entrée pour ALLUMER la LED.\n");
        printf("Tapez '0' puis Entrée pour ÉTEINDRE la LED.\n");
        printf("Tapez 'q' puis Entrée pour QUITTER.\n\n");

        char input;
        while (1) {
            printf("Commande > ");
            // L'espace avant %c permet d'ignorer les sauts de ligne précédents
            scanf(" %c", &input);

            if (input == 'q') {
                printf("Fermeture du programme...\n");
                break;
            } else if (input == '1') {
                send_led_command(49); // Code ASCII pour '1'
                printf(" -> LED ON\n");
            } else if (input == '0') {
                send_led_command(48); // Code ASCII pour '0'
                printf(" -> LED OFF\n");
            } else {
                printf(" -> Commande inconnue.\n");
            }
        }
    } else {
        printf("Point d'accès OUT introuvable.\n");
    }

    release_and_close();
    libusb_exit(NULL);
    return 0;
}
