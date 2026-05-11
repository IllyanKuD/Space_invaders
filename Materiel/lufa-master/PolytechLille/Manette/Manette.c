
/*
             LUFA Library
     Copyright (C) Dean Camera, 2021.
*/

#include "Manette.h"

/** Buffer to hold the previously generated HID report */
static uint8_t PrevJoystickHIDReportBuffer[sizeof(USB_JoystickReport_Data_t)];

/** LUFA HID Class driver interface configuration */
USB_ClassInfo_HID_Device_t Joystick_HID_Interface =
    {
        .Config =
            {
                .InterfaceNumber              = INTERFACE_ID_Joystick,
                .ReportINEndpoint             =
                    {
                        .Address              = JOYSTICK_EPADDR,
                        .Size                 = JOYSTICK_EPSIZE,
                        .Banks                = 1,
                    },
                .PrevReportINBuffer           = PrevJoystickHIDReportBuffer,
                .PrevReportINBufferSize       = sizeof(PrevJoystickHIDReportBuffer),
            },
    };

// Variables globales pour stocker l'état reçu de l'ATmega328p
volatile uint8_t global_x = 15;    // Centre par défaut
volatile uint8_t global_y = 15;    // Centre par défaut
volatile uint8_t global_btn = 0;   // Aucun bouton pressé

// Machine d'état pour la lecture série
uint8_t sync_state = 0;

int main(void)
{
    SetupHardware();
    GlobalInterruptEnable();

    for (;;)
    {
        // 1. LECTURE DE LA LIAISON SÉRIE (ATmega328p -> ATmega16u2)
        while (Serial_IsCharReceived())
        {
            uint8_t c = Serial_ReceiveByte();

            if (c == 0xFF) {
                sync_state = 1; // Début de trame détecté
            }
            else if (sync_state == 1 && (c >> 6) == 0) { // ID Boutons (00)
                global_btn = c & 0x1F;
                sync_state = 2;
            }
            else if (sync_state == 2 && (c >> 6) == 1) { // ID Axe X (01)
                global_x = c & 0x1F;
                sync_state = 3;
            }
            else if (sync_state == 3 && (c >> 6) == 2) { // ID Axe Y (10)
                global_y = c & 0x1F;
                sync_state = 0; // Trame complète
            }
            else {
                sync_state = 0; // Erreur, on réinitialise
            }
        }

        // 2. LECTURE DU POINT D'ACCÈS LED (PC -> ATmega16u2 -> ATmega328p)
        Endpoint_SelectEndpoint(LED_EPADDR);
        if (Endpoint_IsOUTReceived())
        {
            if (Endpoint_IsReadWriteAllowed())
            {
                uint8_t led_command = Endpoint_Read_8();
                Serial_SendByte(led_command); // On renvoie la commande (48 ou 49) au 328p
            }
            Endpoint_ClearOUT(); // On libère l'Endpoint
        }

        // 3. TÂCHES USB STANDARDS
        HID_Device_USBTask(&Joystick_HID_Interface);
        USB_USBTask();
    }
}

void SetupHardware(void)
{
    /* Disable watchdog if enabled by bootloader/fuses */
    MCUSR &= ~(1 << WDRF);
    wdt_disable();

    /* Disable clock division */
    clock_prescale_set(clock_div_1);

    /* Hardware Initialization */
    Serial_Init(9600, false);
    USB_Init();
}

void EVENT_USB_Device_Connect(void) { }
void EVENT_USB_Device_Disconnect(void) { }

void EVENT_USB_Device_ConfigurationChanged(void)
{
    bool ConfigSuccess = true;

    ConfigSuccess &= HID_Device_ConfigureEndpoints(&Joystick_HID_Interface);

    // Initialisation du nouveau point d'accès pour la LED
    ConfigSuccess &= Endpoint_ConfigureEndpoint(LED_EPADDR, EP_TYPE_INTERRUPT, LED_EPSIZE, 1);

    USB_Device_EnableSOFEvents();
}

void EVENT_USB_Device_ControlRequest(void)
{
    HID_Device_ProcessControlRequest(&Joystick_HID_Interface);
}

void EVENT_USB_Device_StartOfFrame(void)
{
    HID_Device_MillisecondElapsed(&Joystick_HID_Interface);
}

bool CALLBACK_HID_Device_CreateHIDReport(USB_ClassInfo_HID_Device_t* const HIDInterfaceInfo,
                                         uint8_t* const ReportID,
                                         const uint8_t ReportType,
                                         void* ReportData,
                                         uint16_t* const ReportSize)
{
    USB_JoystickReport_Data_t* JoystickReport = (USB_JoystickReport_Data_t*)ReportData;

    // Mapping des valeurs X et Y (0 à 31) vers la plage du joystick LUFA (-100 à 100)
    int8_t mapped_x = ((int8_t)global_x - 15) * 6;
    int8_t mapped_y = (15 - (int8_t)global_y) * 6;

    JoystickReport->X = mapped_x;
    JoystickReport->Y = mapped_y;
    JoystickReport->Button = global_btn;

    *ReportSize = sizeof(USB_JoystickReport_Data_t);
    return false;
}

void CALLBACK_HID_Device_ProcessHIDReport(USB_ClassInfo_HID_Device_t* const HIDInterfaceInfo,
                                          const uint8_t ReportID,
                                          const uint8_t ReportType,
                                          const void* ReportData,
                                          const uint16_t ReportSize)
{
    // Pas de données IN complexes à traiter pour le joystick
}
