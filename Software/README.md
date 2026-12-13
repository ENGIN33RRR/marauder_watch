# ESP32 Marauder + USB MSC — версия v2 (рабочая)

**Дата фиксации:** 2026-12-13
**База:** ESP32Marauder master v1.21.0 + порт «Share SD over USB» (PR #1332, evilpete)
**Таргет:** `CUSTOM_ESP32_S3_MINI_ST7789` — ESP32-S3-MINI-1 (N8, без PSRAM),
дисплей 1.69" 240×280 ST7789 со скруглёнными углами, SD по SPI

**Статус: прошита на устройство и работает.**
Проверено на железе: загрузка, меню, кнопки, MSC (SD видна ПК как USB-диск),
процент заряда в статус-баре, выключение через меню/CLI.

## Распиновка (актуальная)

| Узел | Пины |
|---|---|
| Дисплей ST7789 | SCK=5, MOSI=4, MISO=10, CS=6, DC=7, RST=3, BL→3.3В (резистор 10–22 Ом) |
| Кнопка Вверх | IO35 |
| Кнопка Вниз | IO34 |
| Кнопка ОК | IO48 |
| SD (SPI) | SCK=40, MOSI=38, MISO=39, CS=41 |
| Удержание питания (мягкое вкл) | IO36 (LOW = держать ключ) |
| ADC батареи | IO1 (делитель 100к/100к, 2:1) |
| Индикатор зарядки TP4057 | IO37 (CHRG open-drain: LOW = заряжается) |
| USB | D−=19, D+=20 (нативный, напрямую на разъём) |

⚠️ Пины дисплея задаются в **двух местах**: `configs.h` (блок таргета) и
`User_Setup.h` библиотеки TFT_eSPI (копия этого файла лежит рядом:
`User_Setup.h.TFT_eSPI.txt`). Менять нужно оба.

## Функциональность этой версии

1. **USB MSC** — меню Device → USB SD Share (Start/Pause/Resume/Stop), CLI `msc`,
   жёлтая иконка SD при активном шаринге, команда `rescansd`
2. **Мягкое включение** — долгое зажатие ОК включает питание; через 5 с ESP берёт
   удержание ключа на IO36; выключение: меню → **Power Off** или CLI `shutdown`
3. **Батарея** — процент в статус-баре (ADC IO1, калибровка 3300 мВ=0% / 4150 мВ=100%);
   при зарядке процент синеет (TP4057, IO37)
4. **Исправления**:
   - `usbMscMenu.list = new LinkedList<MenuNode>()` (иначе краш при загрузке)
   - статус-бар: процент заряда не затирается слотом тач-иконки
   - статус-бар: батарея рисуется и для ADC-режима (раньше только I2C-датчики)
   - процент стоит сразу после значка SD (у экрана скруглённые углы)

## Сборка (проверенная конфигурация)

- Ядро **esp32 2.0.17** (родной класс `USBMSC`), Arduino CLI
- FQBN:
  `esp32:esp32:esp32s3:USBMode=default,CDCOnBoot=cdc,MSCOnBoot=default,DFUOnBoot=default,FlashSize=8M,PartitionScheme=min_spiffs,PSRAM=disabled`
- В папке ядра `platform.local.txt`: `compiler.c.elf.extra_flags=-zmuldefs`
- ESPAsyncWebServer строго **3.8.1** (лежит в `build-libs/`)
- TFT_eSPI 2.5.44 (сконфигурирован под экран — см. `User_Setup.h.TFT_eSPI.txt`)
- Остальные библиотеки: NimBLE-Arduino 1.3.8, ArduinoJson, JPEGDecoder, LinkedList,
  Adafruit_NeoPixel, SwitchLib, lv_arduino, ESP32Ping, AsyncTCP, MicroNMEA, EspSoftwareSerial

```
arduino-cli compile --libraries "<путь>/build-libs" \
  --fqbn "esp32:esp32:esp32s3:USBMode=default,CDCOnBoot=cdc,MSCOnBoot=default,DFUOnBoot=default,FlashSize=8M,PartitionScheme=min_spiffs,PSRAM=disabled" \
  src
```

## Эксплуатация

- Прошивка — только через **BOOT** (USB-сброс на этой плате не работает)
- Консоль TinyUSB CDC не шлёт данные без DTR (в мониторе Arduino IDE работает как есть)
- Пока шаринг MSC активен — не писать на SD с обеих сторон одновременно
- Флеш: 79% (1 562 361 б), RAM: 26% (86 972 б)
