/*
             LUFA Library
     Copyright (C) Dean Camera, 2021.

  dean [at] fourwalledcubicle [dot] com
           www.lufa-lib.org
*/

/** \file
 *
 *  Header file for Descriptors.c.
 */

#ifndef _DESCRIPTORS_H_
#define _DESCRIPTORS_H_

    /* Includes: */
        #include <avr/pgmspace.h>
        #include <LUFA/Drivers/USB/USB.h>

    /* Type Defines: */
        /** Type define for the device configuration descriptor structure. */
        typedef struct
        {
            USB_Descriptor_Configuration_Header_t Config;

            // Interface 0 : Joystick HID
            USB_Descriptor_Interface_t            HID_Interface;
            USB_HID_Descriptor_HID_t              HID_JoystickHID;
            USB_Descriptor_Endpoint_t             HID_ReportINEndpoint;

            // Interface 1 : LED (Vendor Specific)
            USB_Descriptor_Interface_t            LED_Interface;
            USB_Descriptor_Endpoint_t             LED_OUTEndpoint;
        } USB_Descriptor_Configuration_t;

    /* Enums: */
        /** Enum for the device interface descriptor IDs within the device. */
        enum InterfaceDescriptors_t {
            INTERFACE_ID_Joystick = 0, /**< Joystick interface index */
            INTERFACE_ID_LED      = 1, /**< LED interface index */
        };

        /** Enum for the device string descriptor IDs within the device. */
        enum StringDescriptors_t
        {
            STRING_ID_Language     = 0, /**< Supported Languages string descriptor ID */
            STRING_ID_Manufacturer = 1, /**< Manufacturer string ID */
            STRING_ID_Product      = 2, /**< Product string ID */
        };

    /* Macros: */
        /** Endpoint address of the Joystick HID reporting IN endpoint. */
        #define JOYSTICK_EPADDR         (ENDPOINT_DIR_IN  | 1)

        /** Endpoint address of the LED Vendor reporting OUT endpoint. */
        #define LED_EPADDR              (ENDPOINT_DIR_OUT | 2)

        /** Size in bytes of the Joystick HID reporting IN endpoint. */
        #define JOYSTICK_EPSIZE         8

        /** Size in bytes of the LED Vendor reporting OUT endpoint. */
        #define LED_EPSIZE              8

    /* Function Prototypes: */
        uint16_t CALLBACK_USB_GetDescriptor(const uint16_t wValue,
                                            const uint16_t wIndex,
                                            const void** const DescriptorAddress)
                                            ATTR_WARN_UNUSED_RESULT ATTR_NON_NULL_PTR_ARG(3);

#endif
