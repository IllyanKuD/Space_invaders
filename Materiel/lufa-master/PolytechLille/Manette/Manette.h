/*
             LUFA Library
     Copyright (C) Dean Camera, 2021.
*/

#ifndef _MANETTE_H_
#define _MANETTE_H_

    /* Includes: */
    #include <avr/io.h>
    #include <avr/wdt.h>
    #include <avr/power.h>
    #include <avr/interrupt.h>
    #include <string.h>

    #include "Descriptors.h"

    #include <LUFA/Drivers/USB/USB.h>
    #include <LUFA/Drivers/Peripheral/Serial.h>

    /* Type Defines: */
    /** Structure définissant le rapport HID envoyé au PC */
    typedef struct
    {
        int8_t  X;      /**< Position X (8 bits signés) */
        int8_t  Y;      /**< Position Y (8 bits signés) */
        uint8_t Button; /**< Masque des boutons pressés (8 bits) */
    } ATTR_PACKED USB_JoystickReport_Data_t;

    /* Function Prototypes: */
    void SetupHardware(void);
    void EVENT_USB_Device_Connect(void);
    void EVENT_USB_Device_Disconnect(void);
    void EVENT_USB_Device_ConfigurationChanged(void);
    void EVENT_USB_Device_ControlRequest(void);
    void EVENT_USB_Device_StartOfFrame(void);

    bool CALLBACK_HID_Device_CreateHIDReport(USB_ClassInfo_HID_Device_t* const HIDInterfaceInfo,
                                             uint8_t* const ReportID,
                                             const uint8_t ReportType,
                                             void* ReportData,
                                             uint16_t* const ReportSize);

    void CALLBACK_HID_Device_ProcessHIDReport(USB_ClassInfo_HID_Device_t* const HIDInterfaceInfo,
                                              const uint8_t ReportID,
                                              const uint8_t ReportType,
                                              const void* ReportData,
                                              const uint16_t ReportSize);

#endif
