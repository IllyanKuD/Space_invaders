/*
             LUFA Library
     Copyright (C) Dean Camera, 2021.

  dean [at] fourwalledcubicle [dot] com
           www.lufa-lib.org
*/

#include "Descriptors.h"

/** HID class report descriptor for the Joystick interface. */

const USB_Descriptor_HIDReport_Datatype_t PROGMEM JoystickReport[] =
{
    0x05, 0x01,          /* Usage Page (Generic Desktop) */
    0x09, 0x04,          /* Usage (Joystick) */
    0xA1, 0x01,          /* Collection (Application) */

    /* --- Axes X et Y --- */
    0x09, 0x01,          /*   Usage (Pointer) */
    0xA1, 0x00,          /*   Collection (Physical) */
    0x09, 0x30,          /*     Usage (X) */
    0x09, 0x31,          /*     Usage (Y) */
    0x15, 0x9C,          /*     Logical Minimum (-100) */
    0x25, 0x64,          /*     Logical Maximum (100) */
    0x35, 0xFF,          /*     Physical Minimum (-1) */
    0x45, 0x01,          /*     Physical Maximum (1) */
    0x75, 0x08,          /*     Report Size (8 bits) */
    0x95, 0x02,          /*     Report Count (2 axes) */
    0x81, 0x02,          /*     Input (Data, Variable, Absolute) */
    0xC0,                /*   End Collection */

    /* --- Les 5 Boutons --- */
    0x05, 0x09,          /*   Usage Page (Button) */
    0x19, 0x01,          /*   Usage Minimum (Bouton 1) */
    0x29, 0x05,          /*   Usage Maximum (Bouton 5) */
    0x15, 0x00,          /*   Logical Minimum (0 = Relâché) */
    0x25, 0x01,          /*   Logical Maximum (1 = Pressé) */
    0x75, 0x01,          /*   Report Size (1 bit) */
    0x95, 0x05,          /*   Report Count (5 boutons) */
    0x81, 0x02,          /*   Input (Data, Variable, Absolute) */

    /* --- Padding (Remplissage) --- */
    0x75, 0x03,          /*   Report Size (3 bits) */
    0x95, 0x01,          /*   Report Count (1 octet de padding) */
    0x81, 0x03,          /*   Input (Constant) pour finir l'octet des boutons */

    0xC0                 /* End Collection */
};
/** Device descriptor structure. */
const USB_Descriptor_Device_t PROGMEM DeviceDescriptor =
{
    .Header                 = {.Size = sizeof(USB_Descriptor_Device_t), .Type = DTYPE_Device},

    .USBSpecification       = VERSION_BCD(1,1,0),
    .Class                  = USB_CSCP_NoDeviceClass,
    .SubClass               = USB_CSCP_NoDeviceSubclass,
    .Protocol               = USB_CSCP_NoDeviceProtocol,

    .Endpoint0Size          = FIXED_CONTROL_ENDPOINT_SIZE,

    .VendorID               = 0x03EB,
    .ProductID              = 0x2044, // Différent de la démo (2043)
    .ReleaseNumber          = VERSION_BCD(0,0,1),

    .ManufacturerStrIndex   = STRING_ID_Manufacturer,
    .ProductStrIndex        = STRING_ID_Product,
    .SerialNumStrIndex      = NO_DESCRIPTOR,

    .NumberOfConfigurations = FIXED_NUM_CONFIGURATIONS
};

/** Configuration descriptor structure. */
const USB_Descriptor_Configuration_t PROGMEM ConfigurationDescriptor =
{
    .Config =
        {
            .Header                 = {.Size = sizeof(USB_Descriptor_Configuration_Header_t), .Type = DTYPE_Configuration},

            .TotalConfigurationSize = sizeof(USB_Descriptor_Configuration_t),
            .TotalInterfaces        = 2, // INTERFACE 0 (Manette) + INTERFACE 1 (LED)

            .ConfigurationNumber    = 1,
            .ConfigurationStrIndex  = NO_DESCRIPTOR,

            .ConfigAttributes       = (USB_CONFIG_ATTR_RESERVED | USB_CONFIG_ATTR_SELFPOWERED),

            .MaxPowerConsumption    = USB_CONFIG_POWER_MA(100)
        },

    /* --- INTERFACE 0 : JOYSTICK (HID) --- */
    .HID_Interface =
        {
            .Header                 = {.Size = sizeof(USB_Descriptor_Interface_t), .Type = DTYPE_Interface},

            .InterfaceNumber        = INTERFACE_ID_Joystick,
            .AlternateSetting       = 0x00,

            .TotalEndpoints         = 1,

            .Class                  = HID_CSCP_HIDClass,
            .SubClass               = HID_CSCP_NonBootSubclass,
            .Protocol               = HID_CSCP_NonBootProtocol,

            .InterfaceStrIndex      = NO_DESCRIPTOR
        },

    .HID_JoystickHID =
        {
            .Header                 = {.Size = sizeof(USB_HID_Descriptor_HID_t), .Type = HID_DTYPE_HID},

            .HIDSpec                = VERSION_BCD(1,1,1),
            .CountryCode            = 0x00,
            .TotalReportDescriptors = 1,
            .HIDReportType          = HID_DTYPE_Report,
            .HIDReportLength        = sizeof(JoystickReport)
        },

    .HID_ReportINEndpoint =
        {
            .Header                 = {.Size = sizeof(USB_Descriptor_Endpoint_t), .Type = DTYPE_Endpoint},

            .EndpointAddress        = JOYSTICK_EPADDR,
            .Attributes             = (EP_TYPE_INTERRUPT | ENDPOINT_ATTR_NO_SYNC | ENDPOINT_USAGE_DATA),
            .EndpointSize           = JOYSTICK_EPSIZE,
            .PollingIntervalMS      = 0x05
        },

    /* --- INTERFACE 1 : GESTION LED (VENDOR SPECIFIC) --- */
    .LED_Interface =
        {
            .Header                 = {.Size = sizeof(USB_Descriptor_Interface_t), .Type = DTYPE_Interface},

            .InterfaceNumber        = INTERFACE_ID_LED,
            .AlternateSetting       = 0x00,

            .TotalEndpoints         = 1,

            .Class                  = USB_CSCP_VendorSpecificClass, // Classe pour la LED
            .SubClass               = 0x00,
            .Protocol               = 0x00,

            .InterfaceStrIndex      = NO_DESCRIPTOR
        },

    .LED_OUTEndpoint =
        {
            .Header                 = {.Size = sizeof(USB_Descriptor_Endpoint_t), .Type = DTYPE_Endpoint},

            .EndpointAddress        = LED_EPADDR,
            .Attributes             = (EP_TYPE_INTERRUPT | ENDPOINT_ATTR_NO_SYNC | ENDPOINT_USAGE_DATA),
            .EndpointSize           = LED_EPSIZE,
            .PollingIntervalMS      = 0x05
        }
};

/** Language descriptor string. */
const USB_Descriptor_String_t PROGMEM LanguageString = USB_STRING_DESCRIPTOR_ARRAY(LANGUAGE_ID_ENG);

/** Manufacturer descriptor string. */
const USB_Descriptor_String_t PROGMEM ManufacturerString = USB_STRING_DESCRIPTOR(L"Polytech Lille");

/** Product descriptor string. */
const USB_Descriptor_String_t PROGMEM ProductString = USB_STRING_DESCRIPTOR(L"TPI Manette USB");

/** Callback function for descriptors. */
uint16_t CALLBACK_USB_GetDescriptor(const uint16_t wValue,
                                    const uint16_t wIndex,
                                    const void** const DescriptorAddress)
{
    const uint8_t  DescriptorType   = (wValue >> 8);
    const uint8_t  DescriptorNumber = (wValue & 0xFF);

    const void* Address = NULL;
    uint16_t    Size    = NO_DESCRIPTOR;

    switch (DescriptorType)
    {
        case DTYPE_Device:
            Address = &DeviceDescriptor;
            Size    = sizeof(USB_Descriptor_Device_t);
            break;
        case DTYPE_Configuration:
            Address = &ConfigurationDescriptor;
            Size    = sizeof(USB_Descriptor_Configuration_t);
            break;
        case DTYPE_String:
            switch (DescriptorNumber)
            {
                case STRING_ID_Language:
                    Address = &LanguageString;
                    Size    = pgm_read_byte(&LanguageString.Header.Size);
                    break;
                case STRING_ID_Manufacturer:
                    Address = &ManufacturerString;
                    Size    = pgm_read_byte(&ManufacturerString.Header.Size);
                    break;
                case STRING_ID_Product:
                    Address = &ProductString;
                    Size    = pgm_read_byte(&ProductString.Header.Size);
                    break;
            }
            break;
        case HID_DTYPE_HID:
            Address = &ConfigurationDescriptor.HID_JoystickHID;
            Size    = sizeof(USB_HID_Descriptor_HID_t);
            break;
        case HID_DTYPE_Report:
            Address = &JoystickReport;
            Size    = sizeof(JoystickReport);
            break;
    }

    *DescriptorAddress = Address;
    return Size;
}
