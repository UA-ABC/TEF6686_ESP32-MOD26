# TEF6686 ESP32 — MOD 27 (ABC DX Edition)

[![Downloads](https://img.shields.io/github/downloads/UA-ABC/TEF6686_ESP32-MOD27/total?style=flat-square&color=brightgreen)](https://github.com/UA-ABC/TEF6686_ESP32-MOD27/releases)
[![Release](https://img.shields.io/badge/release-v2.20--MOD27-blue?style=flat-square)](https://github.com/UA-ABC/TEF6686_ESP32-MOD27/releases)

**Language / Мова / Taal:** [🇺🇦 Українська](#-українська-повний-опис-mod-26) • [🇬🇧 English](#-english-full-documentation-mod-26) • [🇳🇱 Nederlands](#-nederlands-volledige-documentatie-mod-26)

---

## 🇺🇦 Українська: Повний опис (MOD 27)

**ABC DX Edition (MOD 27)** — розширена польова модифікація прошивки на базі ядра **PE5PVB v2.20** для радіоприймачів **TEF6686 + ESP32** з дисплеєм `ILI9341` (`320×240`), вбудованим 41-сторінковим довідником у `NOR Flash` та набором польових приладів і утиліт. Створена спеціально для далекого прийому (DX) за містом та автономної роботи без інтернету.

* **Програмний валкодер (`VFO DIAL` по тапу на `dBµV` — лише для сенсорних екранів):** натискання на цифри рівня сигналу `dBµV` відкриває сенсорну панель налаштування з обертовим колесом, кнопками кроку (`<< -10`, `< -1`, `+1 >`, `+10 >>`), кнопкою прямого вводу (`ЧАСТОТА / FREQ`) та вибором кроку — повноцінна заміна механічного енкодера у польових умовах.
* **Швидкий вибір діапазону (5 кнопок по кнопці `BAND`):** коротке натискання нижньої кнопки корпусу `BAND` відкриває зручне вікно з 5 великими кнопками (`FM`, `УКВ`, `ДВ`, `СВ`, `КВ`) для миттєвого переходу без циклічного перебору (керування сенсором або валкодером; довге натискання > 1 с як і раніше відкриває розширений RDS).
* **Мови інтерфейсу та довідника:** повний переклад усього 41-сторінкового довідника, «Майстерні» (`Прилади та утиліти`) та меню доступний для **Української**, **English** та **Nederlands** (при виборі інших мов основного меню ці розділи автоматично відображаються англійською).
* **Вбудований 41-сторінковий офлайн-довідник (`NOR Flash`):**
  * **Стор. 1:** Обов'язкові правила захисту антенного входу від статики та грози.
  * **Стор. 2–10:** Підбірки частот FM, КХ (день/вечір/ніч та діапазони 13–60 м), СВ, ДХ, морських/авіаційних частот SOS та маяків точного часу (`RWM`) — натискання на рядок миттєво налаштовує приймач на обрану частоту.
  * **Стор. 11–13:** Схема захисту входу (`резистор 100к–1М` + `2 зустрічно-паралельні діоди 1N4148`), живий автоматичний калькулятор розмірів диполя/променя для поточної частоти та поради з монтажу кабелю.
  * **Стор. 14–29:** Фізика поширення радіохвиль, основи телеграфії (абетка Морзе), повний гід по фізичних кнопках і енкодеру, детальний розбір усіх пунктів меню, шпаргалка профілів «Місто / За містом», зміст та нотатки автора.
  * **Стор. 30–38:** 9-сторінкова наочна шпаргалка порівняння налаштувань для **Міста (сильні перешкоди)** та **За містом (слабкі далекі DX-сигнали)**.
  * **Стор. 39:** Вбудоване програмне **калібрування типу та чутливості енкодера** (`МЕХ/ОПТ`, `ПРЯМ/РЕВ`, чутливість `1–4`) для підстройки під конкретний механічний енкодер.
  * **Стор. 40–41:** Інформація про версію та швидкий перехід у «Майстерню».
* **Майстерня (`Прилади та утиліти` — 2 сторінки):**
  * **Час роботи АКБ:** лічильник поточної сесії, минулої сесії та рекорду автономної роботи у пам'яті NVS (утримання кнопки НОВИЙ ТЕСТ 1.3 с повністю обнуляє статистику та рекорд АКБ зі звуковим підтвердженням).
  * **Балуни `1:1` та `1:9`:** наочні схеми намотування та кількість витків для диполів УКХ та довгих антен КХ.
  * **DX-Калькулятор та шкала `SINPO`:** розрахунок довжини хвилі/диполя та інтерактивна 5-бальна оцінка сигналу.
  * **FM-Радар (`87.5–108.0 МГц`):** швидкий візуальний сканер ефіру з графіком рівня сигналу та миттєвим переходом на частоту.
  * **Мої FM (`До 96 комірок у NVS`):** енергонезалежні сторінки пам'яті (до `8 сторінок × 12 комірок`, розширюються автоматично) з озвученням частоти кодом Морзе при збереженні.
  * **Гра «Морський бій» `10×10`:** повноекранна стратегія зі звуковими ефектами (ринда, `SOS` морзянкою, фанфари перемоги).
  * **Тренажер абетки Морзе (`A–Z`, `0–9`), Календар `2027–2028`, Таблиця множення (`2–9`) та монітор вільної RAM.**
* **Розумне енергозбереження та малошумна DX-архітектура:**
  * **Адаптивний ЕКО-диспетчер CPU `240 / 80 МГц`:** автоматично знижує частоту процесора до `80 МГц` у режимі спокійного прослуховування (менше цифрових завад від шини та економія заряду) і миттєво повертає `240 МГц` при натисканні кнопок, обертанні енкодера чи скануванні.
  * **Апаратний `Deep Sleep` (`< 0.2 мА`):** фіксує піни підсвітки та світлодіодів у LOW і переводить лінії дисплея/I2C у високоімпедансний стан при вимкненні.
  * **Захист меню PIN-кодом (`0000`) та прямий ввід частоти:** запобігає випадковій зміні налаштувань у кишені; верхні кнопки на екрані PIN дозволяють запустити **Автопам'ять (`ХВИЛЯ/АМ`)** та **Прямий набір частоти (`ХВИЛЯ/RF`)** без введення пароля.

### Шпаргалка налаштувань: Місто / За містом (`MOD 27`)

| Параметр | Місто (Сильні сигнали / QRM) | За містом (Слабкі далекі DX) |
| :--- | :--- | :--- |
| **Шумодав (Squelch)** | `Авто` | `ВИМК` (не обрізає слабкий DX) |
| **iMS + EQ** | `УВІМК` (гасить перевідбиття) | `ВИМК` (найчистіший звук на слабкому сигналі) |
| **FM AGC (АРУ)** | `84–92 dBµV` | `92 dBµV` (максимальна чутливість) |
| **AM RF Gain (Атенюатор)** | `0–6 dB` | `0 dB` (ніколи не послаблювати слабкий AM/КХ) |
| **Швидкість SPI дисплея** | `Авто` або `40 MHz` | `27 MHz` (мінімум завад від екрана на DX) |
| **Softmute (FM / AM)** | `ВИМК` / `УВІМК` | `ВИМК` / `ВИМК` |
| **Поріг Stereo / HighCut** | `20 dBµV` / `20 dBµV` | `40 dBµV` / `40 dBµV` (чисте моно без шипіння) |
| **Чутливість сканування (FM / AM)** | `10` / `4` | `20–25` / `20` |
| **Використовувати AF (Альт. частоти)** | `УВІМК` або `ВИМК` | `ВИМК` (не перестрибує з DX-частоти) |
| **Допуск помилок RDS** | `Низький` | `Високий` (декодує слабкий дальній RDS) |

### Інструкція з прошивки (`.bin` файли у розділі Releases)

1. **Оновлення поверх існуючої прошивки PE5PVB (`0x10000`):** зашийте `TEF6686_ESP32_MOD27_UPDATE_0x10000.bin` за адресою `0x10000` через *ESP32 Flash Download Tool* або *esptool* (зберігає ваше калібрування тачскріна та налаштування).
2. **Повна чиста прошивка (`0x0000`):** зашийте `TEF6686_ESP32_MOD27_FULL_0x0000.bin` за адресою `0x0000` на чисту плату ESP32 або для повного відновлення.

> **Примітка щодо першого запуску:** при першому ввімкненні після повної прошивки (`FULL_0x0000.bin`) приймач один раз запропонує відкалібрувати сенсорний екран (натиснути стилусом/пальцем на мітки по кутах дисплея), після чого автоматично застосує налаштування **MOD 27** та відкриє головний сенсорний екран FM.

**Швидка прошивка з Робочого столу через PowerShell (без Arduino IDE):**
1. Завантажте потрібний `.bin`-файл на **Робочий стіл** (`Desktop`), підключіть приймач по USB і відкрийте **PowerShell**.
2. Якщо `esptool` ще не встановлено, виконайте один раз: `pip install esptool`
3. **Повна прошивка (`0x0000`):**
```powershell
python -m esptool --chip esp32 --baud 921600 write_flash -z 0x0000 "$HOME\Desktop\TEF6686_ESP32_MOD27_FULL_0x0000.bin"
```
4. **Оновлення поверх існуючої прошивки (`0x10000`):**
```powershell
python -m esptool --chip esp32 --baud 921600 write_flash -z 0x10000 "$HOME\Desktop\TEF6686_ESP32_MOD27_UPDATE_0x10000.bin"
```
### ☕ Підтримка проєкту (Україна та світ)
Якщо ця прошивка стала вам у пригоді, підтримати розробку нових функцій та експерименти з залізом можна на сторінці Donatello (картки України, Європи та крипто):  
[![Donatello](https://img.shields.io/badge/Donatello-Support_%2F_%D0%9F%D1%96%D0%B4%D1%82%D1%80%D0%B8%D0%BC%D0%B0%D1%82%D0%B8-blue?style=flat-square)](https://donatello.to/ua_abc)

---

## 🇬🇧 English: Full Documentation (MOD 27)

**ABC DX Edition (MOD 27)** is an extended, field-ready custom firmware modification built on top of the **PE5PVB v2.20** core for **TEF6686 + ESP32** (`ILI9341` `320×240`) receivers. Designed specifically for real-world rural DXing, weak-signal reception, and autonomous field operation without an internet connection.

* **Virtual VFO Dial (tap on `dBµV` — Touch screen only):** Tapping the signal level readout (`dBµV`) opens an on-screen rotary wheel with fine/coarse step buttons (`<< -10`, `< -1`, `+1 >`, `+10 >>`), direct frequency entry (`FREQ`), and step toggle — a full backup if the mechanical encoder wears out in the field.
* **Instant 5-Button Band Selector (`BAND` button):** Short-pressing the bottom physical `BAND` button opens a 5-button popup (`FM`, `OIRT`, `LW`, `MW`, `SW`) for direct one-tap or encoder band switching without cycling (long press > 1s still opens Advanced RDS).
* **Handbook & Tools Languages:** Full translation of the entire **41-page built-in handbook**, **Workshop (`Tools & Utilities`)**, and custom menus is available in **Ukrainian (`Українська`)**, **English**, and **Dutch (`Nederlands`)**. Other menu languages automatically fall back to English for these sections.
* **Built-in 41-Page Offline Handbook (`NOR Flash`):**
  * **Page 1:** Essential antenna & static/lightning input protection rules.
  * **Pages 2–10:** Curated FM, Shortwave (Day/Night & 13–60m bands), Medium Wave, Long Wave, Maritime/Air SOS, and Time Beacon (`RWM`) frequency tables — tap or click with the encoder to tune instantly.
  * **Pages 11–13:** Input protection schematic (`100k–1M` bleed resistor + `2x 1N4148` antiparallel diodes), live automatic dipole/wire antenna calculator for the current frequency, and coax/longwire installation guide.
  * **Pages 14–29:** Radio wave propagation physics, Morse telegraph basics, complete physical button & encoder guide, detailed menu settings breakdown, City vs. Rural DX profile cheat sheet, table of contents, and author notes.
  * **Pages 30–38:** 9-page visual cheat sheet comparing every receiver setting for **City (high interference)** vs. **Rural DX (weak distant signals)**.
  * **Page 39:** Built-in software **Encoder Type & Sensitivity Calibration** (`MECH/OPT`, `DIR/REV`, sensitivity `1–4`) for easy adjustment to your rotary encoder hardware.
  * **Pages 40–41:** About screen & quick jump to the Workshop.
* **Workshop (`Tools & Utilities` — 2 Pages):**
  * **Battery Runtime Timer:** Tracks active session time, previous session duration, and all-time battery record in NVS flash (hold NEW TEST for 1.3 s to reset all stats and battery record with audio confirmation).
  * **Baluns `1:1` & `1:9` Wiring Guide:** Visual winding diagrams and core turn counts for FM dipoles and SW longwires.
  * **DX Calculator & `SINPO` Scale:** Live wavelength/dipole calculator and interactive 5-parameter signal reporting reference.
  * **FM Spectrum Radar (`87.5–108.0 MHz`):** Fast visual band scanner with signal bar graph and instant tuning.
  * **My FM Stations (`Up to 96 NVS Slots`):** Auto-expanding personal memory pages (up to `8 pages × 12 slots`, stored permanently in NVS) with Morse code audio readout when saving a frequency.
  * **Sea Battle `10×10` Game:** Full-screen naval strategy game with sound effects (ship's bell, Morse `SOS`, victory fanfare).
  * **Morse Code Trainer (`A–Z`, `0–9`), Calendar `2027–2028`, Multiplication Table (`2–9`), and Live RAM Monitor.**
* **Smart Power & Low-Noise DX Architecture:**
  * **Adaptive `240 / 80 MHz` ECO CPU Dispatcher:** Automatically drops ESP32 clock speed to `80 MHz` during idle listening to reduce digital bus noise and save battery, jumping back to `240 MHz` instantaneously on any button press, rotary turn, or scan.
  * **True Hardware `Deep Sleep` (`< 0.2 mA`):** Holds LCD backlight and LED pins LOW and puts display/I2C lines into high impedance on sleep/auto-off.
  * **Menu PIN Lock (`0000`) & Direct Frequency Keypad:** Prevents accidental menu changes in your pocket; top buttons on the PIN screen launch **Auto Memory (`WAVE/AM`)** and **Direct Frequency Entry (`WAVE/RF`)** without needing a password.

### Recommended Settings: City vs. Rural DX (`MOD 27`)

| Parameter | City (Strong Signals / QRM) | Rural DX (Weak Distant Signals) |
| :--- | :--- | :--- |
| **Squelch** | `Auto` | `OFF` (prevents cutting faint DX) |
| **iMS + EQ** | `ON` (suppresses multipath) | `OFF` (cleanest weak-signal audio) |
| **FM AGC** | `84–92 dBµV` | `92 dBµV` (maximum sensitivity) |
| **AM RF Gain (Attenuator)** | `0–6 dB` | `0 dB` (never attenuate weak AM/SW) |
| **SPI Display Speed** | `Auto` or `40 MHz` | `27 MHz` (minimum LCD hash on DX) |
| **Softmute (FM / AM)** | `OFF` / `ON` | `OFF` / `OFF` |
| **Stereo / HighCut Threshold** | `20 dBµV` / `20 dBµV` | `40 dBµV` / `40 dBµV` (hiss-free mono) |
| **Scan Sensitivity (FM / AM)** | `10` / `4` | `20–25` / `20` |
| **Use AF (Alt. Frequencies)** | `ON` or `OFF` | `OFF` (stops jumping off DX frequency) |
| **RDS Error Tolerance** | `Low` | `High` (decodes weak distant RDS) |

### Flashing Instructions (`.bin` Releases)

1. **Update over existing PE5PVB firmware (`0x10000`):** Flash `TEF6686_ESP32_MOD27_UPDATE_0x10000.bin` at address `0x10000` using *ESP32 Flash Download Tool* or *esptool* (keeps your existing touch calibration and settings).
2. **Full clean flash (`0x0000`):** Flash `TEF6686_ESP32_MOD27_FULL_0x0000.bin` at address `0x0000` on a blank ESP32 or for complete recovery.

> **First-Boot Note:** On first power-up after flashing the full image (`FULL_0x0000.bin`), the receiver will prompt once for touchscreen corner calibration, then automatically load the **MOD 27** defaults and open the main touch interface.

**Quick Flashing from Desktop via PowerShell (without Arduino IDE):**
1. Download the desired `.bin` file to your **Desktop**, connect the receiver via USB, and open **PowerShell**.
2. Install `esptool` once if needed: `pip install esptool`
3. **Full clean flash (`0x0000`):**
```powershell
python -m esptool --chip esp32 --baud 921600 write_flash -z 0x0000 "$HOME\Desktop\TEF6686_ESP32_MOD27_FULL_0x0000.bin"
```
4. **Update over existing firmware (`0x10000`):**
```powershell
python -m esptool --chip esp32 --baud 921600 write_flash -z 0x10000 "$HOME\Desktop\TEF6686_ESP32_MOD27_UPDATE_0x10000.bin"
```
### ☕ Support Development
If you find this firmware useful, you can support further development and hardware experiments via Donatello (Cards & Crypto):  
[![Donatello](https://img.shields.io/badge/Donatello-Support_%2F_%D0%9F%D1%96%D0%B4%D1%82%D1%80%D0%B8%D0%BC%D0%B0%D1%82%D0%B8-blue?style=flat-square)](https://donatello.to/ua_abc)

---

## 🇳🇱 Nederlands: Volledige Documentatie (MOD 27)

**ABC DX Edition (MOD 27)** is een uitgebreide aangepaste firmware-modificatie gebaseerd op de **PE5PVB v2.20** kern voor **TEF6686 + ESP32** (`ILI9341` `320×240`) ontvangers. Speciaal ontwikkeld voor verre DX-ontvangst buiten de stad, zwakke signalen en zelfstandig gebruik in het veld zonder internetverbinding.

* **Virtuele Afstemknop (tik op `dBµV` — alleen touchscreen):** Tikken op de signaalsterkte (`dBµV`) opent een virtueel afstemwiel op het scherm met stapknoppen (`<< -10`, `< -1`, `+1 >`, `+10 >>`), directe frequentie-invoer (`FREQ`) en stapkeuze — volledige back-up voor de mechanische encoder in het veld.
* **Directe 5-Knops Bandselectie (`BAND`-knop):** Kort indrukken van de onderste fysieke `BAND`-knop opent een venster met 5 grote knoppen (`FM`, `OIRT`, `LG`, `MG`, `KG`) om direct met het scherm of de encoder te wisselen zonder door te klikken (lang indrukken > 1s opent nog steeds uitgebreide RDS).
* **Talen van Gids & Werkplaats:** Volledige vertaling van de gehele **ingebouwde gids van 41 pagina's**, de **Werkplaats (`Tools & Hulpmiddelen`)** en alle aangepaste menu's is beschikbaar in het **Oekraïens (`Українська`)**, **Engels (`English`)** en **Nederlands**. Bij andere menutaalkeuzes schakelen deze secties automatisch over naar het Engels.
* **Ingebouwde Offline Gids van 41 Pagina's (`NOR Flash`):**
  * **Pagina 1:** Belangrijke regels voor antenne-, statische- en bliksembeveiliging van de gevoelige TEF6686-ingang.
  * **Pagina's 2–10:** Overzichtelijke frequentietabellen voor FM, Korte Golf (dag/nacht & 13–60m banden), Middengolf, Lange Golf, Maritieme/Luchtvaart SOS-frequenties en tijdbakens (`RWM`) — tik of druk met de encoder om direct af te stemmen.
  * **Pagina's 11–13:** Ingangsbeveiligingsschema (`100k–1M` weerstand + `2x 1N4148` diodes), automatische live antennecalculator voor de huidige frequentie en tips voor coax- en langdraadmontage.
  * **Pagina's 14–29:** Fysica van radiogolven, basisprincipes van Morse-telegrafie, volledige handleiding voor fysieke knoppen en encoder, uitleg bij alle menu-instellingen, profielvergelijking Stad vs. Buiten DX, inhoudsopgave en opmerkingen van de auteur.
  * **Pagina's 30–38:** Visuele spiekbrief van 9 pagina's met alle instellingen voor **Stad (veel storing)** versus **Buiten de stad (zwakke verre DX-signalen)**.
  * **Pagina 39:** Ingebouwde softwarematige **Encoder Kalibratie** (`MECH/OPT`, `DIR/REV`, gevoeligheid `1–4`) voor nauwkeurige afstemming op uw draaiknop.
  * **Pagina's 40–41:** Over de firmware & directe toegang tot de Werkplaats.
* **Werkplaats (`Tools & Hulpmiddelen` — 2 Pagina's):**
  * **Accuduur Timer:** Houdt de huidige sessietijd, vorige sessie en het hoogste accurecord bij in het NVS-geheugen (houd NIEUWE TEST 1,3 s ingedrukt om alle statistieken en het accurecord te wissen met geluidssignaal).
  * **Baluns `1:1` & `1:9` Schema's:** Duidelijke wikkelschema's en aantallen windingen voor FM-dipolen en KG-langdraadantennes.
  * **DX-Calculator & `SINPO`-schaal:** Live golflengte-/dipoolcalculator en overzicht van de 5-cijferige SINPO-signaalrapportage.
  * **FM-Spectrumradar (`87.5–108.0 MHz`):** Snelle visuele bandscanner met signaalgrafiek en directe afstemming.
  * **Mijn FM-Zenders (`Tot 96 NVS-slots`):** Zelfuitbreidende geheugenpagina's (tot `8 pagina's × 12 slots`, blijvend opgeslagen in NVS) met Morse-geluidsweergave bij het opslaan van een frequentie.
  * **Zeeslag `10×10` Spel:** Volledig scherm zeeslagspel tegen de radio met geluidseffecten (scheepsbel, Morse `SOS`, overwinningsfanfare).
  * **Morse-trainer (`A–Z`, `0–9`), Kalender `2027–2028`, Tafels van Vermenigvuldiging (`2–9`) en Live RAM-Monitor.**
* **Slim Energiebeheer & Storingsarme DX-architectuur:**
  * **Adaptieve `240 / 80 MHz` ECO CPU-regelaar:** Verlaagt de kloksnelheid van de ESP32 automatisch naar `80 MHz` tijdens rustig luisteren (minder digitale storing en langere accuduur) en schakelt direct terug naar `240 MHz` bij bediening of scannen.
  * **Echte Hardware `Deep Sleep` (`< 0.2 mA`):** Vergrendelt backlight- en LED-pinnen op LOW en zet display-/I2C-lijnen in hoge impedantie bij uitschakelen.
  * **Menu PIN-vergrendeling (`0000`) & Directe Frequentie-invoer:** Voorkomt ongewenste wijzigingen in het menu; de bovenste knoppen op het PIN-scherm openen direct **Autogeheugen (`GOLF/AM`)** en **Directe Frequentie-invoer (`GOLF/RF`)** zonder wachtwoord.

### Aanbevolen Instellingen: Stad vs. Buiten DX (`MOD 27`)

| Instelling | Stad (Sterke Zenders / Storing) | Buiten de Stad (Zwakke Verre DX) |
| :--- | :--- | :--- |
| **Squelch (Ruisonderdrukking)** | `Auto` | `UIT` (kapt zwakke DX niet af) |
| **iMS + EQ** | `AAN` (dempt reflecties) | `UIT` (puurste zwak-signaal audio) |
| **FM AGC** | `84–92 dBµV` | `92 dBµV` (maximale gevoeligheid) |
| **AM RF Gain (Verzwakker)** | `0–6 dB` | `0 dB` (nooit verzwakken bij DX) |
| **SPI-snelheid Scherm** | `Auto` of `40 MHz` | `27 MHz` (minste schermstoring) |
| **Softmute (FM / AM)** | `UIT` / `AAN` | `UIT` / `UIT` |
| **Stereo / HighCut Drempel** | `20 dBµV` / `20 dBµV` | `40 dBµV` / `40 dBµV` (ruisvrij mono) |
| **Zoekgevoeligheid (FM / AM)** | `10` / `4` | `20–25` / `20` |
| **Gebruik AF (Alt. Freq.)** | `AAN` of `UIT` | `UIT` (voorkomt verspringen van DX) |
| **RDS-fouttolerantie** | `Laag` | `Hoog` (leest zwakke verre RDS) |

### Installatie & Flashen (`.bin` Bestanden)

1. **Update bovenop bestaande PE5PVB-firmware (`0x10000`):** Flash `TEF6686_ESP32_MOD27_UPDATE_0x10000.bin` op adres `0x10000` met *ESP32 Flash Download Tool* of *esptool* (behoudt uw huidige touchscreen-kalibratie en instellingen).
2. **Volledige schone installatie (`0x0000`):** Flash `TEF6686_ESP32_MOD27_FULL_0x0000.bin` op adres `0x0000` op een lege ESP32 of voor volledig herstel.

> **Opmerking bij eerste keer opstarten:** Na het flashen van de volledige image (`FULL_0x0000.bin`) vraagt de ontvanger eenmalig om het touchscreen in de hoeken te kalibreren. Daarna worden automatisch de **MOD 27**-standaardinstellingen geladen en opent het hoofdscherm.

**Snel flashen vanaf het Bureaublad via PowerShell (zonder Arduino IDE):**
1. Download het gewenste `.bin`-bestand naar uw **Bureaublad** (`Desktop`), sluit de ontvanger via USB aan en open **PowerShell**.
2. Installeer `esptool` eenmalig indien nodig: `pip install esptool`
3. **Volledige schone installatie (`0x0000`):**
```powershell
python -m esptool --chip esp32 --baud 921600 write_flash -z 0x0000 "$HOME\Desktop\TEF6686_ESP32_MOD27_FULL_0x0000.bin"
```
4. **Update bovenop bestaande firmware (`0x10000`):**
```powershell
python -m esptool --chip esp32 --baud 921600 write_flash -z 0x10000 "$HOME\Desktop\TEF6686_ESP32_MOD27_UPDATE_0x10000.bin"
```
### ☕ Ondersteun de Ontwikkeling
Vindt u deze firmware nuttig? U kunt de verdere ontwikkeling en hardware-experimenten steunen via Donatello (Kaarten & Crypto):  
[![Donatello](https://img.shields.io/badge/Donatello-Support_%2F_%D0%9F%D1%96%D0%B4%D1%82%D1%80%D0%B8%D0%BC%D0%B0%D1%82%D0%B8-blue?style=flat-square)](https://donatello.to/ua_abc)
