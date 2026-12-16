# TEF6686 ESP32 — MOD 27 (ABC DX Edition)

[![Downloads](https://img.shields.io/github/downloads/UA-ABC/TEF6686_ESP32-MOD27/total?style=flat-square&color=brightgreen)](https://github.com/UA-ABC/TEF6686_ESP32-MOD27/releases/latest)
[![Release](https://img.shields.io/badge/release-v2.20--MOD27-blue?style=flat-square)](https://github.com/UA-ABC/TEF6686_ESP32-MOD27/releases/latest)

**Language / Мова / Taal:** [🇺🇦 Українська](#-українська-повний-опис-mod-27) • [🇬🇧 English](#-english-full-documentation-mod-27) • [🇳🇱 Nederlands](#-nederlands-volledige-documentatie-mod-27)

---

## 🇺🇦 Українська: Повний опис (MOD 27)

**ABC DX Edition (MOD 27)** — розширена польова модифікація прошивки на базі ядра **PE5PVB v2.20** для радіоприймачів **TEF6686 + ESP32** з дисплеєм **ILI9341 (`320×240`)**, вбудованим 41-сторінковим довідником у `NOR Flash` та набором польових приладів і утиліт. Створена спеціально для далекого прийому (DX) за містом та автономної роботи без інтернету у будь-якій країні світу.

* **Повноекранний програмний валкодер та «Цифрова гучність» (`VFO DIAL` по тапу на `dBµV`):** натискання на цифри рівня сигналу `dBµV` відкриває повноекранну панель (`320×240`) з обертовим колесом, кнопками кроку (`<< -10`, `< -1`, `+1 >`, `+10 >>`), прямим вводом частоти (`ЧАСТОТА / FREQ`) та вибором кроку. Натискання у центр колеса (`VOL`) перемикає його у режим **«Цифрова гучність»** (`0%–100%` — синя шкала, далі підсилення `+1..+10 dB` — червоний індикатор перевантаження та швидке скидання `NORM`).
  * *Підказка щодо гучності:* цифровий регулятор керує внутрішнім підсиленням чипа `TEF6686` послідовно з механічним регулятором на корпусі. Щоб використовувати весь діапазон та підсилення `+1..+10 dB`, викрутіть механічну ручку гучності на максимум, а далі зручно регулюйте рівень звуку з екрана.
* **Повноекранний селектор діапазонів (`320×240`):** натискання на індикатор діапазону або коротке натискання нижньої кнопки корпусу `BAND` відкриває повноекранне меню з 5 великими кнопками (`FM`, `УКВ`, `ДВ`, `СВ`, `КВ`) та графічними піктограмами типів хвиль (стереокільця, диполь, довга хвиля, радіощогла та іоносферне DX-відбиття; довге натискання `BAND` > 1 с як і раніше відкриває розширений RDS).
* **Мови інтерфейсу та довідника:** повний переклад усього 41-сторінкового довідника, «Майстерні» (`Прилади та утиліти`) та меню доступний для **Української**, **English** та **Nederlands** (при виборі інших мов основного меню ці розділи автоматично відображаються англійською).
* **Вбудований 41-сторінковий офлайн-довідник (`NOR Flash`):**
  * **Стор. 1:** Обов'язкові правила захисту антенного входу від статики та грози.
  * **Стор. 2–5 (4 інтерактивні візуально-діагностичні екрани):** дві біолюмінесцентні градієнтні медузи (нічник), інтерактивний RGB-тест дисплея та битих пікселів (тап або верхня кнопка `BW`), повноекранна плазмова лампа з різнокольоровими електричними розрядами (реагує на дотик) та 9-смуговий аналізатор спектра / цвітомузика у реальному часі.
  * **Стор. 6–10:** Універсальні таблиці ділянок КХ (день/вечір/ніч та діапазони 13–60 м), СВ, ДХ, міжнародних частот SOS (`2182 / 3023 кГц`) та маяків точного часу (`RWM`) — натискання миттєво налаштовує приймач на обрану частоту (власні FM-станції у будь-якій країні зберігаються у розділ **«Мої FM» — 96 комірок у NVS**).
  * **Стор. 11–29:** Схема захисту входу (`резистор 100к–1М` + `2 діоди 1N4148`), калькулятор диполя/променя, фізика радіохвиль, абетка Морзе, повний гід по кнопках, енкодеру та налаштуваннях меню.
  * **Стор. 30–38:** 9-сторінкова шпаргалка порівняння профілів **Місто** (сильні перешкоди) та **За містом** (слабкі далекі DX-сигнали).
  * **Стор. 39–41:** Програмне калібрування енкодера (`МЕХ/ОПТ`, `ПРЯМ/РЕВ`, `чутливість 1–4`), інформація про версію та перехід у «Майстерню».
* **Майстерня (`Прилади та утиліти` — 2 сторінки):**
  * **Час роботи АКБ** (утримання `НОВИЙ ТЕСТ` 1.3 с повністю обнуляє статистику та рекорд АКБ зі звуковим підтвердженням), **Балуни `1:1` та `1:9`**, **DX-Калькулятор та шкала `SINPO`**, **FM-Радар (`87.5–108.0 МГц`)**, **Мої FM (`до 96 комірок у NVS` з Морзе-озвученням)**, **Гра «Морський бій» `10×10`**, **Тренажер Морзе**, **Календар `2027–2028`**, **Таблиця множення** та **монітор RAM**.
* **Адаптивний ЕКО-диспетчер CPU `240 / 80 МГц`, апаратний `Deep Sleep` (`< 0.2 мА`) та захист меню PIN-кодом (`0000`).**

### Шпаргалка налаштувань: Місто / За містом (MOD 27)

| Параметр | Місто (Сильні сигнали / QRM) | За містом (Слабкі далекі DX) |
| :--- | :--- | :--- |
| **Шумодав (Squelch)** | **Авто** | **ВИМК** (не обрізає слабкий DX) |
| **iMS + EQ** | **УВІМК** (гасить перевідбиття) | **ВИМК** (найчистіший звук на слабкому сигналі) |
| **FM AGC (АРУ)** | **84–92 dBµV** | **92 dBµV** (максимальна чутливість) |
| **AM RF Gain (Атенюатор)** | **0–6 dB** | **0 dB** (ніколи не послаблювати слабий AM/КХ) |
| **Швидкість SPI дисплея** | **Авто** або **40 МГц** | **27 МГц** (мінімум завад від екрана на DX) |
| **Softmute (FM / AM)** | **ВИМК / УВІМК** | **ВИМК / ВИМК** |
| **Поріг Stereo / HighCut** | **20 dBµV / 20 dBµV** | **40 dBµV / 40 dBµV** (чисте моно без шипіння) |
| **Чутливість сканування (FM / AM)** | **10 / 4** | **20–25 / 20** |
| **Використовувати AF (Альт. частоти)** | **УВІМК або ВИМК** | **ВИМК** (не перестрибує з DX-частоти) |
| **Допуск помилок RDS** | **Низький** | **Високий** (декодує слабкий дальній RDS) |

### Інструкція з прошивки (`.bin` файли у розділі Releases)

**Якщо ви не хочете встановлювати Arduino IDE (прошивка за 1 хвилину з Робочого столу через PowerShell):**
1. Завантажте потрібний .bin файл із розділу **Releases** просто на **Робочий стіл** (Desktop).
2. Підключіть приймач кабелем USB до комп'ютера та відкрийте програму **PowerShell** (натисніть Win + X → **Термінал / PowerShell**).
3. Якщо утиліта `esptool` ще не встановлена, вставте в PowerShell команду `pip install esptool` та натисніть Enter.
4. Скопіюйте потрібну команду нижче (кнопка копіювання справа), вставте у PowerShell і натисніть Enter — перша для повної чистої прошивки ( x0000), друга для оновлення поверх старої ( x10000):

1. **Оновлення поверх існуючої прошивки PE5PVB (`0x10000`):** зашийте `TEF6686_ESP32_MOD27_UPDATE_0x10000.bin` за адресою `0x10000` через *ESP32 Flash Download Tool* або `esptool` (зберігає калібрування тачскріна та налаштування).
2. **Повна чиста прошивка (`0x0000`):** зашийте `TEF6686_ESP32_MOD27_FULL_0x0000.bin` за адресою `0x0000` на чисту плату ESP32 або для повного відновлення (при першому запуску виконайте калібрування кутів екрана).

```powershell
python -m esptool --chip esp32 --baud 921600 write_flash -z 0x0000 "$HOME\Desktop\TEF6686_ESP32_MOD27_FULL_0x0000.bin"
```
```powershell
python -m esptool --chip esp32 --baud 921600 write_flash -z 0x10000 "$HOME\Desktop\TEF6686_ESP32_MOD27_UPDATE_0x10000.bin"
```

### ☕ Підтримка проєкту (Україна та світ)
[![Donatello](https://img.shields.io/badge/Donatello-Support-orange?style=for-the-badge)](https://donatello.to/ua_abc)

---
## 🇬🇧 English: Full Documentation (MOD 27)

**ABC DX Edition (MOD 27)** is an extended, field-ready custom firmware modification built on top of the **PE5PVB v2.20** core for **TEF6686 + ESP32 (`ILI9341 320×240`)** receivers. Designed specifically for real-world rural DXing, weak-signal reception, and autonomous field operation worldwide without an internet connection.

* **Full-Screen Virtual VFO Dial & Digital Volume (`320×240`, tap on `dBµV`):** Tapping the signal level readout (`dBµV`) opens a full-screen rotary dial with fine/coarse step buttons (`<< -10`, `< -1`, `+1 >`, `+10 >>`), direct frequency entry (`FREQ`), and step toggle. Tapping the wheel center (`VOL`) switches into **Digital Volume** (`0%–100%` standard scale, then `+1..+10 dB` boost with overdrive indicator and instant `NORM` reset).
  * *Volume Tip:* Digital Volume adjusts the internal `TEF6686` DSP gain in series with the physical volume potentiometer on the receiver. To unlock the full volume range and `+1..+10 dB` boost on screen, turn the hardware volume wheel to maximum and adjust the listening level digitally.
* **Full-Screen Band Selector (`320×240`):** Tapping the band indicator or short-pressing the bottom physical `BAND` button opens a full-screen menu with 5 large buttons (`FM`, `OIRT`, `LW`, `MW`, `SW`) featuring custom wave-type glyphs (stereo rings, dipole, long wave, broadcast tower, and ionospheric DX skip; long press > 1s still opens Advanced RDS).
* **Handbook & Tools Languages:** Full translation of the entire 41-page built-in handbook, Workshop (`Tools & Utilities`), and custom menus is available in **Ukrainian (`Українська`)**, **English**, and **Dutch (`Nederlands`)**. Other menu languages automatically fall back to English for these sections.
* **Built-in 41-Page Offline Handbook (`NOR Flash`):**
  * **Page 1:** Essential antenna & static/lightning input protection rules.
  * **Pages 2–5 (4 Interactive Visual & Diagnostic Screens):** Two bioluminescent gradient jellyfish (ambient nightlight), interactive RGB pixel/grid LCD tester (tap or top `BW` button), full-screen plasma lamp with colorful electric arcs (touch-reactive), and real-time 9-band audio modulation visualizer.
  * **Pages 6–10:** Universal Shortwave (Day/Night & 13–60m bands), Medium Wave, Long Wave, international SOS (`2182 / 3023 kHz`), and Time Beacon (`RWM`) frequency tables — tap or click with the encoder to tune instantly (save your local FM stations in any country into **"My FM" — 96 NVS slots**).
  * **Pages 11–29:** Input protection schematic (`100k–1M resistor` + `2x 1N4148 diodes`), automatic dipole/wire antenna calculator, radio propagation physics, Morse basics, and complete hardware/menu guide.
  * **Pages 30–38:** 9-page visual cheat sheet comparing every receiver setting for **City** (high interference) vs. **Rural DX** (weak distant signals).
  * **Pages 39–41:** Software Encoder Type & Sensitivity Calibration (`MECH/OPT`, `DIR/REV`, `sensitivity 1–4`), about screen, and quick jump to Workshop.
* **Workshop (`Tools & Utilities` — 2 Pages):**
  * **Battery Runtime Timer** (hold `NEW TEST` for 1.3 s to reset all stats and battery record with audio confirmation), **Baluns `1:1` & `1:9`**, **DX Calculator & `SINPO` Scale**, **FM Spectrum Radar (`87.5–108.0 MHz`)**, **My FM (`up to 96 NVS slots` with Morse audio readout)**, **Sea Battle `10×10`**, **Morse Trainer**, **Calendar `2027–2028`**, **Multiplication Table**, and **RAM Monitor**.
* **Adaptive `240 / 80 MHz` ECO CPU Dispatcher, Hardware `Deep Sleep` (`< 0.2 mA`), and Menu PIN Lock (`0000`).**

### Recommended Settings: City vs. Rural DX (MOD 27)

| Parameter | City (Strong Signals / QRM) | Rural DX (Weak Distant Signals) |
| :--- | :--- | :--- |
| **Squelch** | **Auto** | **OFF** (prevents cutting faint DX) |
| **iMS + EQ** | **ON** (suppresses multipath) | **OFF** (cleanest weak-signal audio) |
| **FM AGC** | **84–92 dBµV** | **92 dBµV** (maximum sensitivity) |
| **AM RF Gain (Attenuator)** | **0–6 dB** | **0 dB** (never attenuate weak AM/SW) |
| **SPI Display Speed** | **Auto** or **40 MHz** | **27 MHz** (minimum LCD hash on DX) |
| **Softmute (FM / AM)** | **OFF / ON** | **OFF / OFF** |
| **Stereo / HighCut Threshold** | **20 dBµV / 20 dBµV** | **40 dBµV / 40 dBµV** (hiss-free mono) |
| **Scan Sensitivity (FM / AM)** | **10 / 4** | **20–25 / 20** |
| **Use AF (Alt. Frequencies)** | **ON or OFF** | **OFF** (stops jumping off DX frequency) |
| **RDS Error Tolerance** | **Low** | **High** (decodes weak distant RDS) |

### Flashing Instructions (`.bin` Releases)

**If you don't have or don't want to install Arduino IDE (1-minute flashing from Desktop via PowerShell):**
1. Download the desired .bin file from **Releases** directly to your **Desktop**.
2. Connect the receiver to your PC via USB and open **PowerShell** (Win + X → **Terminal / PowerShell**).
3. If `esptool` is not installed yet, run `pip install esptool` once.
4. Copy the matching command below (copy icon on the right), paste it into PowerShell, and press Enter — first for clean full flash ( x0000), second for update ( x10000):

1. **Update over existing PE5PVB firmware (`0x10000`):** Flash `TEF6686_ESP32_MOD27_UPDATE_0x10000.bin` at `0x10000` using *ESP32 Flash Download Tool* or `esptool` (keeps touch calibration and settings).
2. **Full clean flash (`0x0000`):** Flash `TEF6686_ESP32_MOD27_FULL_0x0000.bin` at `0x0000` on a blank ESP32 or for complete recovery (calibrates touchscreen corners on first boot).

```powershell
python -m esptool --chip esp32 --baud 921600 write_flash -z 0x0000 "$HOME\Desktop\TEF6686_ESP32_MOD27_FULL_0x0000.bin"
```
```powershell
python -m esptool --chip esp32 --baud 921600 write_flash -z 0x10000 "$HOME\Desktop\TEF6686_ESP32_MOD27_UPDATE_0x10000.bin"
```

### ☕ Support Development
[![Donatello](https://img.shields.io/badge/Donatello-Support-orange?style=for-the-badge)](https://donatello.to/ua_abc)

---
## 🇳🇱 Nederlands: Volledige Documentatie (MOD 27)

**ABC DX Edition (MOD 27)** is een uitgebreide aangepaste firmware modificatie gebaseerd op de **PE5PVB v2.20** kern voor **TEF6686 + ESP32 (`ILI9341 320×240`)** ontvangers. Speciaal ontwikkeld voor verre DX-ontvangst buiten de stad, zwakke signalen en zelfstandig gebruik in het veld wereldwijd zonder internetverbinding.

* **Schermvullende Virtuele Afstemknop & Digitaal Volume (`320×240`, tik op `dBµV`):** Tikken op de signaalsterkte (`dBµV`) opent een schermvullend draaiwiel met stapknoppen (`<< -10`, `< -1`, `+1 >`, `+10 >>`), directe frequentie-invoer (`FREQ`) en stapkeuze. Tikken op het midden van het wiel (`VOL`) schakelt naar **Digitaal Volume** (`0%–100%` standaardschaal, daarna `+1..+10 dB` boost met oversturingsindicator en directe `NORM`-reset).
  * *Volumetip:* Digitaal Volume regelt de interne `TEF6686` DSP-versterking in serie met de mechanische volumeknop op de ontvanger. Draai het fysieke volumewiel helemaal open om het volledige bereik en de `+1..+10 dB` boost op het scherm te gebruiken.
* **Schermvullende Bandselectie (`320×240`):** Tikken op de bandindicator of kort indrukken van de onderste fysieke `BAND`-knop opent een schermvullend menu met 5 grote knoppen (`FM`, `OIRT`, `LG`, `MG`, `KG`) voorzien van golfsymbolen (stereoringen, dipool, lange golf, zendmast en ionosferische DX-reflectie; lang indrukken > 1s opent nog steeds uitgebreide RDS).
* **Talen van Gids & Werkplaats:** Volledige vertaling van de gehele ingebouwde gids van 41 pagina's, de Werkplaats (`Tools & Hulpmiddelen`) en alle aangepaste menu's is beschikbaar in het **Oekraïens (`Українська`)**, **Engels (`English`)** en **Nederlands**. Bij andere menutaalkeuzes schakelen deze secties automatisch over naar het Engels.
* **Ingebouwde Offline Gids van 41 Pagina's (`NOR Flash`):**
  * **Pagina 1:** Belangrijke regels voor antenne-, statische- en bliksembeveiliging van de gevoelige TEF6686-ingang.
  * **Pagina's 2–5 (4 Interactieve Visuele & Diagnoseschermen):** Twee bioluminescente gradiëntkwallen (sfeerverlichting), interactieve RGB-pixel/raster LCD-tester (tik of bovenste `BW`-knop), schermvullende plasmalamp met kleurrijke elektrische ontladingen (reageert op aanraking) en real-time 9-bands audiomodulatie-equalizer.
  * **Pagina's 6–10:** Universele Korte Golf (dag/nacht & 13–60m banden), Middengolf, Lange Golf, internationale SOS-frequenties (`2182 / 3023 kHz`) en tijdbakens (`RWM`) — tik of druk met de encoder om direct af te stemmen (sla uw eigen lokale FM-zenders in elk land op in **"Mijn FM" — 96 NVS-slots**).
  * **Pagina's 11–29:** Ingangsbeveiligingsschema (`100k–1M weerstand` + `2x 1N4148 diodes`), automatische antennecalculator, fysica van radiogolven, Morse-telegrafie en volledige handleiding.
  * **Pagina's 30–38:** Visuele spiekbrief van 9 pagina's met alle instellingen voor **Stad** (veel storing) versus **Buiten de Stad** (zwakke verre DX-signalen).
  * **Pagina's 39–41:** Softwarematige Encoder Kalibratie (`MECH/OPT`, `DIR/REV`, `gevoeligheid 1–4`), info & directe toegang tot de Werkplaats.
* **Werkplaats (`Tools & Hulpmiddelen` — 2 Pagina's):**
  * **Accuduur Timer** (houd `NIEUWE TEST` 1,3 s ingedrukt om alle statistieken en het accurecord te wissen met geluidssignaal), **Baluns `1:1` & `1:9`**, **DX-Calculator & `SINPO`-schaal**, **FM-Spectrumradar (`87.5–108.0 MHz`)**, **Mijn FM (`tot 96 NVS-slots` met Morse-weergave)**, **Zeeslag `10×10`**, **Morse-trainer**, **Kalender `2027–2028`**, **Tafels van Vermenigvuldiging** en **Live RAM-Monitor**.
* **Adaptieve `240 / 80 MHz` ECO CPU-regelaar, Hardware `Deep Sleep` (`< 0.2 mA`) en Menu PIN-vergrendeling (`0000`).**

### Aanbevolen Instellingen: Stad vs. Buiten DX (MOD 27)

| Instelling | Stad (Sterke Zenders / Storing) | Buiten de Stad (Zwakke Verre DX) |
| :--- | :--- | :--- |
| **Squelch (Ruisonderdrukking)** | **Auto** | **UIT** (kapt zwakke DX niet af) |
| **iMS + EQ** | **AAN** (dempt reflecties) | **UIT** (puurste zwak-signaal audio) |
| **FM AGC** | **84–92 dBµV** | **92 dBµV** (maximale gevoeligheid) |
| **AM RF Gain (Verzwakker)** | **0–6 dB** | **0 dB** (nooit verzwakken bij DX) |
| **SPI-snelheid Scherm** | **Auto** of **40 MHz** | **27 MHz** (minste schermstoring) |
| **Softmute (FM / AM)** | **UIT / AAN** | **UIT / UIT** |
| **Stereo / HighCut Drempel** | **20 dBµV / 20 dBµV** | **40 dBµV / 40 dBµV** (ruisvrij mono) |
| **Zoekgevoeligheid (FM / AM)** | **10 / 4** | **20–25 / 20** |
| **Gebruik AF (Alt. Freq.)** | **AAN of UIT** | **UIT** (voorkomt verspringen van DX) |
| **RDS-fouttolerantie** | **Laag** | **Hoog** (leest zwakke verre RDS) |

### Installatie & Flashen (`.bin` Bestanden)

**Als u Arduino IDE niet hebt of niet wilt installeren (flashen in 1 minuut vanaf het Bureaublad via PowerShell):**
1. Download het gewenste .bin-bestand uit **Releases** naar uw **Bureaublad** (Desktop).
2. Sluit de ontvanger via USB aan op de pc en open **PowerShell** (Win + X → **Terminal / PowerShell**).
3. Als `esptool` nog niet is geïnstalleerd, voer dan eenmalig `pip install esptool` uit.
4. Kopieer de juiste opdracht hieronder (kopieerknop rechts), plak deze in PowerShell en druk op Enter — eerste voor volledige installatie ( x0000), tweede voor update ( x10000):

1. **Update bovenop bestaande PE5PVB-firmware (`0x10000`):** Flash `TEF6686_ESP32_MOD27_UPDATE_0x10000.bin` op `0x10000` met *ESP32 Flash Download Tool* of `esptool` (behoudt touchscreen-kalibratie en instellingen).
2. **Volledige schone installatie (`0x0000`):** Flash `TEF6686_ESP32_MOD27_FULL_0x0000.bin` op `0x0000` op een lege ESP32 of voor volledig herstel (kalibreert touchscreen bij eerste keer opstarten).

```powershell
python -m esptool --chip esp32 --baud 921600 write_flash -z 0x0000 "$HOME\Desktop\TEF6686_ESP32_MOD27_FULL_0x0000.bin"
```
```powershell
python -m esptool --chip esp32 --baud 921600 write_flash -z 0x10000 "$HOME\Desktop\TEF6686_ESP32_MOD27_UPDATE_0x10000.bin"
```

### ☕ Ondersteun de Ontwikkeling
[![Donatello](https://img.shields.io/badge/Donatello-Support-orange?style=for-the-badge)](https://donatello.to/ua_abc)