#pragma once

#ifndef MSC_Share_h
#define MSC_Share_h

#include "configs.h"

#if defined(MSC_SHARE)

#include <Arduino.h>  // ESP_ARDUINO_VERSION_MAJOR
#include "SDInterface.h"

extern SDInterface sd_obj;

// Espressif USBMSC class:
//  - core 3.x: bundled USB library (USB.h/USBMSC.h), same API as upstream PR #1332
//  - core 2.0.17: USBMSC lives in cores/esp32 (CONFIG_TINYUSB_MSC_ENABLED=y in sdkconfig),
//    API identical — no extra libraries required.
// Requires: board option "USB Mode = USB-OTG (TinyUSB)" and "USB CDC On Boot = Enabled".
#include "USBMSC.h"
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  #include "USB.h"  // USB.begin() when CDC is not started at boot
#endif

// USB host <-> device block transfer callbacks.
// Signatures match USBMSC (msc_read_cb / msc_write_cb / msc_start_stop_cb).
int32_t msc_on_read(uint32_t lba, uint32_t offset, void* buffer, uint32_t bufsize);
int32_t msc_on_write(uint32_t lba, uint32_t offset, uint8_t* buffer, uint32_t bufsize);
bool msc_on_startstop(uint8_t power_condition, bool start, bool load_eject);

class MSC_Share {

  public:

    bool msc_active = false;   // host currently sees the SD card as a USB drive
    bool msc_started = false;  // MSC stack is up (active or paused)

    void RunSetup();           // hand the SD card to the USB host
    void msc_start();          // resume sharing after a pause
    void msc_pause();          // hide the drive from the host
    void ShareEnd();           // stop sharing, give the SD card back to Marauder

};

extern MSC_Share MSC_Share_obj;

#endif  // MSC_SHARE

#endif  // MSC_Share_h
