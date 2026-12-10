# TEF6686 ESP32 — MOD 26

**Language / Мова / Taal:** [🇺🇦 Українська](#-українська-опис-модифікації-mod-26) • [🇬🇧 English](#-english-full-documentation-mod-26) • [🇳🇱 Nederlands](#-nederlands-volledige-documentatie-mod-26)

Модифікована прошивка для радіоприймачів на базі **ESP32** і тюнера **NXP TEF6686** з дисплеєм **ILI9341 (320×240)**, вбудованим довідником у `NOR Flash` та набором польових приладів і утиліт.

---

## Основні можливості MOD 26

**Language / Мова / Taal:** [🇺🇦 Українська](#-українська-опис-модифікації-mod-26) • [🇬🇧 English](#-english-full-documentation-mod-26) • [🇳🇱 Nederlands](#-nederlands-volledige-documentatie-mod-26)

### 1. Вбудований довідник (`FreeRTOS NOR Flash`)

**Language / Мова / Taal:** [🇺🇦 Українська](#-українська-опис-модифікації-mod-26) • [🇬🇧 English](#-english-full-documentation-mod-26) • [🇳🇱 Nederlands](#-nederlands-volledige-documentatie-mod-26)
* Відкривається з меню **`Аудіо -> NOR FLASH`** або утриманням нижньої кнопки **`BAND`**.
* **Мови інтерфейсу та довідника:** повний переклад усього 41-сторінкового довідника, «Майстерні» та утиліт доступний для **Української**, **English** та **Nederlands** (при виборі інших мов основного меню ці розділи автоматично відображаються англійською).
* Вбудований довідник по діапазонах і налаштуваннях: сітки частот FM/УКХ, СВ/ДВ/КВ, розшифровка індикаторів `STEREO`, `RDS`, `AUTO BW`, `iMS`, `EQ` та опис усіх пунктів меню.
* Повна навігація як із сенсорного екрана, так і без нього — за допомогою **валкодера** та апаратних кнопок **`BW` / `MODE` / `BAND`**.

### 2. Прилади та утиліти (`СТОР. 1/2` та `СТОР. 2/2`)

**Language / Мова / Taal:** [🇺🇦 Українська](#-українська-опис-модифікації-mod-26) • [🇬🇧 English](#-english-full-documentation-mod-26) • [🇳🇱 Nederlands](#-nederlands-volledige-documentatie-mod-26)
Відкривається натисканням валкодера зі сторінки змісту довідника (`26. ЗМІСТ`):
* **СТОР. 1/2 (Прилади та ефір):**
  * **Час роботи АКБ** — облік часу поточної сесії, минулої сесії та рекорду автономної роботи.
  * **Балуни 1:1 / 1:9** — схеми намотування та узгодження антен для КХ/УКХ.
  * **DX-Калькулятор / SINPO** — розрахунок довжини хвилі, півхвильового диполя та шкала оцінки прийому `SINPO`.
  * **FM-Сканер (Радар 87.5–108.0 МГц)** — панорамний аналізатор ефіру з курсором вибору станції та переходом на частоту.
  * **Пам'ять 96 FM** — енергонезалежна пам'ять (`NVS`) до 96 станцій (до 8 сторінок по 12 комірок): **саморозширювана по мірі заповнення** — одразу видно не всі 8 сторінок, а спочатку 1-ша, а наступні додаються автоматично при збереженні частот.
* **СТОР. 2/2 (Система та розширення):**
  * **RAM / RAM Monitor** — системний монітор вільної оперативної пам'яті (`FreeHeap` / `MinFreeHeap`) та лічильник очисток буферів при виході в ефір.
  * **Резерв 11 / Резерв 12** — вільні слоти для користувацьких розширень.

### 3. Адаптивний енергозберігаючий режим (`ЕКО`)

**Language / Мова / Taal:** [🇺🇦 Українська](#-українська-опис-модифікації-mod-26) • [🇬🇧 English](#-english-full-documentation-mod-26) • [🇳🇱 Nederlands](#-nederlands-volledige-documentatie-mod-26)
* Автоматично перемикає частоту процесора ESP32 між **240 МГц** (під час активного керування та переналаштування) і **80 МГц** (у режимі спокійного прослуховування), знижуючи споживання енергії від акумулятора.

### 4. Програмне налаштування валкодера (`Аудіо -> ВАЛКОДЕР`)

**Language / Мова / Taal:** [🇺🇦 Українська](#-українська-опис-модифікації-mod-26) • [🇬🇧 English](#-english-full-documentation-mod-26) • [🇳🇱 Nederlands](#-nederlands-volledige-documentatie-mod-26)
* Дозволяє програмно адаптувати прошивку під особливості вже встановленого в приймачі енкодера (8 готових пресетів: `МЕХ ПРЯМ/РЕВ ЧУТ:1..3` та `ОПТ ПРЯМ/РЕВ ЧУТ:2..4`):
  * **Якщо валкодер зношений («розбитий»), пропускає кроки або спрацьовує лише при різкому повороті:** оберіть пресет із максимальною чутливістю **`МЕХ ПРЯМ ЧУТ:1`** (або **`МЕХ РЕВ ЧУТ:1`**), щоб фіксувався кожен імпульс.
  * **Якщо енкодер «деренчить» і перестрибує через кілька частот:** збільште поріг до **`ЧУТ:3`** для згладжування хибних спрацьовувань.
  * **Якщо напрямок обертання переплутано:** перемкніть пресет із **`ПРЯМ`** на **`РЕВ`** (наприклад, **`МЕХ РЕВ ЧУТ:2`**).

---

## Керування кнопками (версії без тачскріна)

**Language / Мова / Taal:** [🇺🇦 Українська](#-українська-опис-модифікації-mod-26) • [🇬🇧 English](#-english-full-documentation-mod-26) • [🇳🇱 Nederlands](#-nederlands-volledige-documentatie-mod-26)

* **Валкодер (обертання):** переналаштування частоти / навігація по списках і картках розділу «Прилади та утиліти».
* **Валкодер (натискання):** вибір пункту меню / вхід в обраний прилад / перехід на частоту з `Мої FM` або `FM-Сканера`.
* **`BW` (верхня):** перемикання смуги пропускання / гортання сторінок у довіднику.
* **`MODE` (середня):** коротке натискання — режими екрана або повернення до списку приладів / вихід в ефір; утримання (1 с) — вхід у меню налаштувань.
* **`BAND` (нижня):** перемикання діапазонів (`FM / LW / MW / SW`) / утримання — швидкий вхід у довідник `NOR FLASH`.

---

## Як прошити приймач

**Language / Мова / Taal:** [🇺🇦 Українська](#-українська-опис-модифікації-mod-26) • [🇬🇧 English](#-english-full-documentation-mod-26) • [🇳🇱 Nederlands](#-nederlands-volledige-documentatie-mod-26)

### Варіант 1. Готовий бінарний файл (`.bin`)

**Language / Мова / Taal:** [🇺🇦 Українська](#-українська-опис-модифікації-mod-26) • [🇬🇧 English](#-english-full-documentation-mod-26) • [🇳🇱 Nederlands](#-nederlands-volledige-documentatie-mod-26)
Якщо в розділі **Releases** додано скомпільований файл `TEF6686_ESP32.ino.bin`:
1. Підключіть приймач до ПК через USB.
2. Прошийте `.bin`-файл за адресою **`0x10000`** за допомогою **ESPHome Flasher**, **Web ESPTool** або утиліти **`esptool.py`**:
   ```bash
   esptool.py --chip esp32 --baud 921600 write_flash 0x10000 TEF6686_ESP32.ino.bin
   ```
3. Після першої прошивки за потреби виконайте скидання налаштувань за замовчуванням: вимкніть приймач, затисніть одночасно кнопки **`BW` + `Валкодер`** і увімкніть живлення.

### Варіант 2. Збірка з вихідного коду в Arduino IDE

**Language / Мова / Taal:** [🇺🇦 Українська](#-українська-опис-модифікації-mod-26) • [🇬🇧 English](#-english-full-documentation-mod-26) • [🇳🇱 Nederlands](#-nederlands-volledige-documentatie-mod-26)
1. Відкрийте файл `TEF6686_ESP32.ino` в **Arduino IDE** (зі встановленим пакетом плат **ESP32** та бібліотекою **TFT_eSPI**).
2. Оберіть плату **ESP32 Dev Module**, схему розділів **Huge APP (3MB No OTA / 1MB SPIFFS)** та COM-порт приймача.
3. Натисніть **«Завантажити» (`→`)** (або **«Скетч -> Експорт скомпільованого бінарного файлу»** для отримання `.bin`).

---

## Основа проєкту та ліцензія

**Language / Мова / Taal:** [🇺🇦 Українська](#-українська-опис-модифікації-mod-26) • [🇬🇧 English](#-english-full-documentation-mod-26) • [🇳🇱 Nederlands](#-nederlands-volledige-documentatie-mod-26)

Прошивка розроблена на базі відкритого ядра **[PE5PVB / TEF6686_ESP32](https://github.com)** і поширюється на умовах ліцензії **GNU General Public License v3.0 (GPL-3.0)**.
* **Енергозберігаючий сон та керування живленням:** у режимі автовимкнення (сну) повністю знеструмлюється Wi-Fi (WiFi.mode(WIFI_OFF)), вимикаються звук, тюнер і ШІМ підсвітки дисплея, а процесор ESP32 переходить у справжній апаратний **Deep Sleep** (sp_deep_sleep_start(), апаратне блокування витоків по пінах gpio_hold_en, повторне ввімкнення — вимикачем живлення). Знижує споживання при короткому очікуванні (1–3 год), проте через відсутність апаратного ключа живлення на платі периферія (тюнер і стабілізатор 3.3 В) продовжує споживати струм спокою — для нічного та тривалого зберігання обов'язково вимикайте живлення механічним вимикачем.

---
---

## 🇬🇧 English: Full Documentation (MOD 26)

**ABC DX Edition (MOD 26)** is an extended, field-ready custom firmware modification built on top of the **PE5PVB v2.20** core for **TEF6686 + ESP32** (ILI9341 320x240) receivers. Designed specifically for real-world rural DXing, weak-signal reception, and autonomous field operation without an internet connection.

* **Handbook & Tools Languages:** Full translation of the entire **41-page built-in handbook**, **Workshop (Tools & Utilities)**, and custom menus is available in **Ukrainian (Українська)**, **English**, and **Dutch (Nederlands)**. Other menu languages automatically fall back to English for these sections.
* **Built-in 41-Page Offline Handbook (NOR FLASH):**
  * **Page 1:** Essential antenna & static/lightning input protection rules.
  * **Pages 2-10:** Curated FM, Shortwave (Day/Night & 13-60m bands), Medium Wave, Long Wave, Maritime/Air SOS, and Time Beacon (RWM) frequency tables — tap or click with the encoder to tune instantly.
  * **Pages 11-13:** Input protection schematic (100k-1M bleed resistor + 2x 1N4148 antiparallel diodes), live automatic dipole/wire antenna calculator for the current frequency, and coax/longwire installation guide.
  * **Pages 14-29:** Radio wave propagation physics, Morse telegraph basics, complete physical button & encoder guide, detailed menu settings breakdown, City vs. Rural DX profile cheat sheet, table of contents, and author notes.
  * **Pages 30-38:** 9-page visual cheat sheet comparing every receiver setting for **City (high interference)** vs. **Rural DX (weak distant signals)**.
  * **Page 39:** Built-in software **Encoder Type & Sensitivity Calibration** (MECH/OPT, DIR/REV, sensitivity 1-4) for worn or bouncy rotary encoders.
  * **Pages 40-41:** About screen & quick jump to the **Workshop**.
* **Workshop (Tools & Utilities — 2 Pages):**
  * **Battery Runtime Timer:** Tracks active session time, previous session duration, and all-time battery record in NVS flash.
  * **Baluns 1:1 & 1:9 Wiring Guide:** Visual winding diagrams and core turn counts for FM dipoles and SW longwires.
  * **DX Calculator & SINPO Scale:** Live wavelength/dipole calculator and interactive 5-parameter signal reporting reference.
  * **FM Spectrum Radar (87.5-108.0 MHz):** Fast visual band scanner with signal bar graph and instant tuning.
  * **My FM Stations (Up to 96 NVS Slots):** Auto-expanding personal memory pages (up to 8 pages x 12 slots, stored permanently in NVS) with Morse code audio readout when saving a frequency.
  * **Sea Battle 10x10 Game:** Full-screen naval strategy game with sound effects (ship's bell, Morse SOS, victory fanfare).
  * **Morse Code Trainer (A-Z,  -9), Calendar 2027-2028, Multiplication Table (2-9), and Live RAM Monitor.**
* **Smart Power & Low-Noise DX Architecture:**
  * **Adaptive 240 / 80 MHz ECO CPU Dispatcher:** Automatically drops ESP32 clock speed to 80 MHz during idle listening to reduce digital bus noise and save battery, jumping back to 240 MHz instantaneously on any button press, rotary turn, or scan.
  * **True Hardware Deep Sleep (< 0.2 mA):** Holds LCD backlight and LED pins LOW and puts display/I2C lines into high impedance on sleep/auto-off.
  * **Menu PIN Lock ( 000) & Direct Frequency Keypad:** Prevents accidental menu changes in your pocket; top buttons on the PIN screen launch **Auto Memory (WAVE/AM)** and **Direct Frequency Entry (WAVE/RF)** without needing a password.

### Recommended Settings: City vs. Rural DX (MOD 26)

| Parameter | City (Strong Signals / QRM) | Rural DX (Weak Distant Signals) |
| :--- | :--- | :--- |
| **Squelch** | Auto | OFF (prevents cutting faint DX) |
| **iMS + EQ** | ON (suppresses multipath) | OFF (cleanest weak-signal audio) |
| **FM AGC** | 84-92 dBuV | 92 dBuV (maximum sensitivity) |
| **AM RF Gain (Attenuator)** |  -6 dB |   dB (never attenuate weak AM/SW) |
| **SPI Display Speed** | Auto or 40 MHz | 27 MHz (minimum LCD hash on DX) |
| **Softmute (FM / AM)** | OFF / ON | OFF / OFF |
| **Stereo / HighCut Threshold** | 20 dBuV / 20 dBuV | 40 dBuV / 40 dBuV (hiss-free mono) |
| **Scan Sensitivity (FM / AM)** | 10 / 4 | 20-25 / 20 |
| **Use AF (Alt. Frequencies)** | ON or OFF | OFF (stops jumping off DX frequency) |
| **RDS Error Tolerance** | Low | High (decodes weak distant RDS) |

### Flashing Instructions (.bin Releases)
1. **Update over existing PE5PVB firmware ( x10000):** Flash `TEF6686_ESP32_MOD26_UPDATE_0x10000.bin` at address ** x10000** using *ESP32 Flash Download Tool* or *esptool* (keeps your existing touch calibration and settings).
2. **Full clean flash ( x0000):** Flash `TEF6686_ESP32_MOD26_FULL_0x0000.bin` at address ** x0000** on a blank ESP32 or for complete recovery.
---

## 🇳🇱 Nederlands: Volledige Documentatie (MOD 26)

**ABC DX Edition (MOD 26)** is een uitgebreide aangepaste firmware-modificatie gebaseerd op de **PE5PVB v2.20** kern voor **TEF6686 + ESP32** (ILI9341 320x240) ontvangers. Speciaal ontwikkeld voor verre DX-ontvangst buiten de stad, zwakke signalen en zelfstandig gebruik in het veld zonder internetverbinding.

* **Talen van Gids & Werkplaats:** Volledige vertaling van de gehele **ingebouwde gids van 41 pagina's**, de **Werkplaats (Tools & Hulpmiddelen)** en alle aangepaste menu's is beschikbaar in het **Oekraïens (Українська)**, **Engels (English)** en **Nederlands**. Bij andere menutaalkeuzes schakelen deze secties automatisch over naar het Engels.
* **Ingebouwde Offline Gids van 41 Pagina's (NOR FLASH):**
  * **Pagina 1:** Belangrijke regels voor antenne-, statische- en bliksembeveiliging van de gevoelige TEF6686-ingang.
  * **Pagina's 2-10:** Overzichtelijke frequentietabellen voor FM, Korte Golf (dag/nacht & 13-60m banden), Middengolf, Lange Golf, Maritieme/Luchtvaart SOS-frequenties en tijdbakens (RWM) — tik of druk met de encoder om direct af te stemmen.
  * **Pagina's 11-13:** Ingangsbeveiligingsschema (100k-1M weerstand + 2x 1N4148 diodes), automatische live antennecalculator voor de huidige frequentie en tips voor coax- en langdraadmontage.
  * **Pagina's 14-29:** Fysica van radiogolven, basisprincipes van Morse-telegrafie, volledige handleiding voor fysieke knoppen en encoder, uitleg bij alle menu-instellingen, profielvergelijking Stad vs. Buiten DX, inhoudsopgave en opmerkingen van de auteur.
  * **Pagina's 30-38:** Visuele spiekbrief van 9 pagina's met alle instellingen voor **Stad (veel storing)** versus **Buiten de stad (zwakke verre DX-signalen)**.
  * **Pagina 39:** Ingebouwde softwarematige **Encoder Kalibratie** (MECH/OPT, DIR/REV, gevoeligheid 1-4) voor versleten of springende draaiknoppen.
  * **Pagina's 40-41:** Over de firmware & directe toegang tot de **Werkplaats**.
* **Werkplaats (Tools & Hulpmiddelen — 2 Pagina's):**
  * **Accuduur Timer:** Houdt de huidige sessietijd, vorige sessie en het hoogste accurecord bij in het NVS-geheugen.
  * **Baluns 1:1 & 1:9 Schema's:** Duidelijke wikkelschema's en aantallen windingen voor FM-dipolen en KG-langdraadantennes.
  * **DX-Calculator & SINPO-schaal:** Live golflengte-/dipoolcalculator en overzicht van de 5-cijferige SINPO-signaalrapportage.
  * **FM-Spectrumradar (87.5-108.0 MHz):** Snelle visuele bandscanner met signaalgrafiek en directe afstemming.
  * **Mijn FM-Zenders (Tot 96 NVS-slots):** Zelfuitbreidende geheugenpagina's (tot 8 pagina's x 12 slots, blijvend opgeslagen in NVS) met Morse-geluidsweergave bij het opslaan van een frequentie.
  * **Zeeslag 10x10 Spel:** Volledig scherm zeeslagspel tegen de radio met geluidseffecten (scheepsbel, Morse SOS, overwinningsfanfare).
  * **Morse-trainer (A-Z,  -9), Kalender 2027-2028, Tafels van Vermenigvuldiging (2-9) en Live RAM-Monitor.**
* **Slim Energiebeheer & Storingsarme DX-architectuur:**
  * **Adaptieve 240 / 80 MHz ECO CPU-regelaar:** Verlaagt de kloksnelheid van de ESP32 automatisch naar 80 MHz tijdens rustig luisteren (minder digitale storing en langere accuduur) en schakelt direct terug naar 240 MHz bij bediening of scannen.
  * **Echte Hardware Deep Sleep (< 0.2 mA):** Vergrendelt backlight- en LED-pinnen op LOW en zet display-/I2C-lijnen in hoge impedantie bij uitschakelen.
  * **Menu PIN-vergrendeling ( 000) & Directe Frequentie-invoer:** Voorkomt ongewenste wijzigingen in het menu; de bovenste knoppen op het PIN-scherm openen direct **Autogeheugen (GOLF/AM)** en **Directe Frequentie-invoer (GOLF/RF)** zonder wachtwoord.

### Aanbevolen Instellingen: Stad vs. Buiten DX (MOD 26)

| Instelling | Stad (Sterke Zenders / Storing) | Buiten de Stad (Zwakke Verre DX) |
| :--- | :--- | :--- |
| **Squelch (Ruisonderdrukking)** | Auto | UIT (kapt zwakke DX niet af) |
| **iMS + EQ** | AAN (dempt reflecties) | UIT (puurste zwak-signaal audio) |
| **FM AGC** | 84-92 dBuV | 92 dBuV (maximale gevoeligheid) |
| **AM RF Gain (Verzwakker)** |  -6 dB |   dB (nooit verzwakken bij DX) |
| **SPI-snelheid Scherm** | Auto of 40 MHz | 27 MHz (minste schermstoring) |
| **Softmute (FM / AM)** | UIT / AAN | UIT / UIT |
| **Stereo / HighCut Drempel** | 20 dBuV / 20 dBuV | 40 dBuV / 40 dBuV (ruisvrij mono) |
| **Zoekgevoeligheid (FM / AM)** | 10 / 4 | 20-25 / 20 |
| **Gebruik AF (Alt. Freq.)** | AAN of UIT | UIT (voorkomt verspringen van DX) |
| **RDS-fouttolerantie** | Laag | Hoog (leest zwakke verre RDS) |

### Installatie & Flashen (.bin Bestanden)
1. **Update bovenop bestaande PE5PVB-firmware ( x10000):** Flash `TEF6686_ESP32_MOD26_UPDATE_0x10000.bin` op adres ** x10000** met *ESP32 Flash Download Tool* of *esptool* (behoudt uw huidige touchscreen-kalibratie en instellingen).
2. **Volledige schone installatie ( x0000):** Flash `TEF6686_ESP32_MOD26_FULL_0x0000.bin` op adres ** x0000** op een lege ESP32 of voor volledig herstel.