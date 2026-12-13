#include "configs.h"

#if defined(MSC_SHARE)

#include "MSC_Share.h"
#include "esp_task_wdt.h"

USBMSC MSC;

// Called by the USB host when it wants to WRITE sectors
int32_t msc_on_write(uint32_t lba, uint32_t offset, uint8_t *buffer, uint32_t bufsize) {
  uint32_t secSize = SD.sectorSize();
  if (!secSize || (bufsize % secSize)) return -1;

  // SDFS exposes single-sector raw writes only: loop sector by sector
  for (uint32_t x = 0; x < bufsize / secSize; x++) {
    uint8_t blkbuffer[secSize];
    memcpy(blkbuffer, buffer + secSize * x, secSize);
    if (!SD.writeRAW(blkbuffer, lba + x)) return -1;
    esp_task_wdt_reset();  // no-op unless the calling task is subscribed
  }

  return bufsize;
}

// Called by the USB host when it wants to READ sectors
int32_t msc_on_read(uint32_t lba, uint32_t offset, void *buffer, uint32_t bufsize) {
  uint32_t secSize = SD.sectorSize();
  if (!secSize || (bufsize % secSize)) return -1;

  for (uint32_t x = 0; x < bufsize / secSize; x++) {
    if (!SD.readRAW((uint8_t *)buffer + (x * secSize), lba + x)) return -1;
    esp_task_wdt_reset();
  }

  return bufsize;
}

// Host ejected / stopped the drive
bool msc_on_startstop(uint8_t power_condition, bool start, bool load_eject) {
  if (load_eject && !start) {
    MSC_Share_obj.msc_pause();
  }
  return true;
}

// Hands the SD card to the USB host (starts the MSC device)
void MSC_Share::RunSetup() {
  if (!sd_obj.supported) {
    Serial.println(F("MSC Share: SD card not available"));
    return;
  }

  MSC.vendorID("ESP32 Marauder");
  MSC.productID(HARDWARE_NAME);
  MSC.productRevision(MARAUDER_VERSION);
  MSC.onRead(msc_on_read);
  MSC.onWrite(msc_on_write);
  MSC.onStartStop(msc_on_startstop);
  MSC.mediaPresent(true);
  MSC.begin(SD.numSectors(), SD.sectorSize());

#if !ARDUINO_USB_CDC_ON_BOOT && ESP_ARDUINO_VERSION_MAJOR >= 3
  // USB device not started at boot: begin MSC first, then start USB
  USB.begin();
#endif

  msc_active = true;
  msc_started = true;
  Serial.println(F("USB SD Share started: SD card is visible to the PC as a drive"));
}

// Resume sharing after a pause
void MSC_Share::msc_start() {
  if (msc_started && !msc_active) {
    msc_active = true;
    MSC.mediaPresent(true);
  }
}

// Hide the drive from the host (MSC stays configured)
void MSC_Share::msc_pause() {
  if (msc_started && msc_active) {
    MSC.mediaPresent(false);
    msc_active = false;
  }
}

// Stop sharing and give the SD card back to Marauder
void MSC_Share::ShareEnd() {
  MSC.mediaPresent(false);
  MSC.end();
  msc_active = false;
  msc_started = false;
  Serial.println(F("USB SD Share stopped"));
  // The host may have rewritten the card: remount so Marauder sees fresh data
  sd_obj.reinitSD();
}

#endif  // MSC_SHARE
