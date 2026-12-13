# Marauder Watch

Компактный наручный «часовой» корпус для **ESP32 Marauder** — портативного
Wi-Fi/Bluetooth инструмента для аудита беспроводных сетей на ESP32-S3.

Проект состоит из двух частей:

| Папка | Содержимое |
|---|---|
| `Hardware/` | Схема и плата (DipTrace `.dch` / `.dip`), рендеры |
| `Software/` | Прошивка: ESP32 Marauder v1.21.0 с портом USB MSC и доработками под это устройство |

## Железо

- **ESP32-S3-MINI-1** (N8, без PSRAM)
- Дисплей 1.69" 240×280 IPS ST7789 со скруглёнными углами (подсветка: 3 белых LED параллельно)
- SD-карта по SPI (или SD NAND ZDSD32GLGEAG в корпусе LGA-8)
- Мягкое включение долгим зажатием OK (удержание питания через диод на IO36)
- Зарядка Li-ion через **TP4057** (Rprog 4.02 кОм для аккумулятора 500 мА·ч)
- Контроль батареи: ADC на IO1 (делитель 100к/100к), индикатор зарядки TP4057 на IO37

### Распиновка

| Узел | Пины |
|---|---|
| Дисплей ST7789 | SCK=5, MOSI=4, MISO=10, CS=6, DC=7, RST=3 |
| Кнопка Вверх | IO35 |
| Кнопка Вниз | IO34 |
| Кнопка ОК | IO48 |
| SD (SPI) | SCK=40, MOSI=38, MISO=39, CS=41 |
| Удержание питания | IO36 (LOW = ключ питания удерживается) |
| ADC батареи | IO1 |
| Индикатор зарядки | IO37 (LOW = идёт заряд) |
| USB | D−=19, D+=20 (нативный USB, напрямую на разъём) |

## Прошивка

На базе [ESP32 Marauder](https://github.com/justcallmekoko/ESP32Marauder) v1.21.0
(MIT, © justcallmekoko) с изменениями:

- **USB MSC** — режим «Share SD over USB» (порт PR
  [#1332](https://github.com/justcallmekoko/ESP32Marauder/pull/1332), evilpete):
  меню *Device → USB SD Share*, команды `msc start|stop|pause|resume`, `rescansd`;
  SD-карта видна ПК как USB-накопитель
- **Мягкое включение** долгим зажатием ОК; выключение — меню *Power Off* или CLI `shutdown`
- **Батарея**: процент заряда в статус-баре, синий при зарядке
- Таргет `CUSTOM_ESP32_S3_MINI_ST7789` в `src/configs.h`

### Сборка

Подробности — в `Software/README.md`. Кратко:

- Ядро **esp32 2.0.17**, Arduino CLI
- FQBN: `esp32:esp32:esp32s3:USBMode=default,CDCOnBoot=cdc,MSCOnBoot=default,DFUOnBoot=default,FlashSize=8M,PartitionScheme=min_spiffs,PSRAM=disabled`
- Линкерный флаг `-zmuldefs` (см. `platform.local.txt` в Software/README.md)
- ESPAsyncWebServer строго **3.8.1** (лежит в `Software/build-libs/`)
- Конфиг TFT_eSPI: `Software/User_Setup.h.TFT_eSPI.txt`

⚠️ Используйте Marauder только на сетях, которые принадлежат вам или для которых
у вас есть явное разрешение.

## Лицензия

MIT (см. `LICENSE`). Прошивка содержит код ESP32 Marauder © justcallmekoko (MIT)
и порт PR #1332 © evilpete.
