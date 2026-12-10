# TEF6686 ESP32 — MOD 26 (ABC DX Edition)

[![Downloads](https://shields.io)](https://github.com)
[![Release](https://shields.io)](https://github.com)

**Language / Мова / Taal:** [🇺🇦 Українська](#-українська-повний-опис-mod-26) • [🇬🇧 English](#-english-full-documentation-mod-26) • [🇳🇱 Nederlands](#-nederlands-volledige-documentatie-mod-26)

---

## 🇺🇦 Українська: Повний опис (MOD 26)

**ABC DX Edition (MOD 26)** — розширена польова модифікація прошивки на базі ядра **PE5PVB v2.20** для радіоприймачів **TEF6686 + ESP32** з дисплеєм **ILI9341 (`320×240`)**, вбудованим 41-сторінковим довідником у `NOR Flash` та набором польових приладів і утиліт. Створена спеціально для далекого прийому (DX) за містом та автономної роботи без інтернету.

* **Мови інтерфейсу та довідника:** повний переклад усього **41-сторінкового довідника**, **«Майстерні» (`Прилади та утиліти`)** та меню доступний для **Української**, **English** та **Nederlands** (при виборі інших мов основного меню ці розділи автоматично відображаються англійською).
* **Вбудований 41-сторінковий офлайн-довідник (`NOR Flash`):**
  * **Стор. 1:** Обов'язкові правила захисту антенного входу від статики та грози.
  * **Стор. 2–10:** Підбірки частот FM, КХ (день/вечір/ніч та діапазони 13–60 м), СВ, ДХ, морських/авіаційних частот SOS та маяків точного часу (`RWM`) — натискання на рядок миттєво налаштовує приймач на обрану частоту.
  * **Стор. 11–13:** Схема захисту входу (`резистор 100к–1М` + `2 зустрічно-паралельні діоди 1N4148`), живий автоматичний калькулятор розмірів диполя/променя для поточної частоти та поради з монтажу кабелю.
  * **Стор. 14–29:** Фізика поширення радіохвиль, основи телеграфії (абетка Морзе), повний гід по фізичних кнопках і енкодеру, детальний розбір усіх пунктів меню, шпаргалка профілів «Місто / За містом», зміст та нотатки автора.
  * **Стор. 30–38:** 9-сторінкова наочна шпаргалка порівняння налаштувань для **Міста (сильні перешкоди)** та **За містом (слабкі далекі DX-сигнали)**.
  * **Стор. 39:** Вбудоване програмне **калібрування типу та чутливості енкодера** (`МЕХ/ОПТ`, `ПРЯМ/РЕВ`, чутливість `1–4`) для підстройки під конкретний механічний енкодер.
  * **Стор. 40–41:** Інформація про версію та швидкий перехід у **«Майстерню»**.
* **Майстерня (`Прилади та утиліти` — 2 сторінки):**
  * **Час роботи АКБ:** лічильник поточної сесії, минулої сесії та рекорду автономної роботи у пам'яті NVS.
  * **Балуни `1:1` та `1:9`:** наочні схеми намотування та кількість витків для диполів УКХ та довгих антен КХ.
  * **DX-Калькулятор та шкала `SINPO`:** розрахунок довжини хвилі/диполя та інтерактивна 5-бальна оцінка сигналу.
  * **FM-Радар (`87.5–108.0 МГц`):** швидкий візуальний сканер ефіру з графіком рівня сигналу та миттєвим переходом на частоту.
  * **Мої FM (`До 96 комірок у NVS`):** енергонезалежні сторінки пам'яті (до `8 сторінок × 12 комірок`, розширюються автоматично) з озвученням частоти кодом Морзе при збереженні.
  * **Гра «Морський бій» `10×10`:** повноекранна стратегія зі звуковими ефектами (ринда, `SOS` морзянкою, фанфари перемоги).
  * **Тренажер абетки Морзе (`A–Z`, `0–9`), Календар `2027–2028`, Таблиця множення (`2–9`) та монітор вільної RAM.**
* **Розумне енергозбереження та малошумна DX-архітектура:**
  * **Адаптивний ЕКО-диспетчер CPU `240 / 80 МГц`:** автоматично знижує частоту процесора до `80 МГц` у режимі спокійного прослуховування (менше цифрових завад від шини та економія заряду) і миттєво повертає `240 МГц` при натисканні кнопок, обертанні енкодера чи скануванні.
  * **Апаратний `Deep Sleep` (`< 0.2 мА`):** фіксує піни підсвітки та світлодіодів у LOW і переводить лінії дисплея/I2C у високоімпедансний стан при вимкненні.
  * **Захист меню PIN-кодом (`0000`) та прямий ввід частоти:** запобігає випадковій зміні налаштувань у кишені; верхні кнопки на екрані PIN дозволяють запустити **Автопам'ять (`ХВИЛЯ/AM`)** та **Прямий набір частоти (`ХВИЛЯ/RF`)** без введення пароля.

### Шпаргалка налаштувань: Місто / За містом (`MOD 26`)

| Параметр | Місто (Сильні сигнали / QRM) | За містом (Слабкі далекі DX) |
| :--- | :--- | :--- |
| **Шумодав (Squelch)** | `Авто` | `ВИМК` (не обрізає слабкий DX) |
| **iMS + EQ** | `УВІМК` (гасить перевідбиття) | `ВИМК` (найчистіший звук на слабкому сигналі) |
| **FM AGC (АРУ)** | `84–92 dBµV` | `92 dBµV` (максимальна чутливість) |
| **AM RF Gain (Атенюатор)** | `0–6 dB` | `0 dB` (ніколи не послаблювати слабкий АМ/КХ) |
| **Швидкість SPI дисплея** | `Авто` або `40 MHz` | `27 MHz` (мінімум завад від екрана на DX) |
| **Softmute (FM / AM)** | `ВИМК` / `УВІМК` | `ВИМК` / `ВИМК` |
| **Поріг Stereo / HighCut** | `20 dBµV` / `20 dBµV` | `40 dBµV` / `40 dBµV` (чисте моно без шипіння) |
| **Чутливість сканування (FM / AM)** | `10` / `4` | `20–25` / `20` |
| **Використовувати AF (Альт. частоти)** | `УВІМК` або `ВИМК` | `ВИМК` (не перестрибує з DX-частоти) |
| **Допуск помилок RDS** | `Низький` | `Високий` (декодує слабкий дальній RDS) |

### Інструкція з прошивки (`.bin` файли у розділі Releases)
1. **Оновлення поверх існуючої прошивки PE5PVB (`0x10000`):** зашийте ``TEF6686_ESP32_MOD26_UPDATE_0x10000.bin`` за адресою **`0x10000`** через *ESP32 Flash Download Tool* або *esptool* (зберігає ваше калібрування тачскріна та налаштування).
2. **Повна чиста прошивка (`0x0000`):** зашийте ``TEF6686_ESP32_MOD26_FULL_0x0000.bin`` за адресою **`0x0000`** на чисту плату ESP32 або для повного відновлення.
---

## 🇳🇱 Nederlands: Volledige Documentatie (MOD 26)

**ABC DX Edition (MOD 26)** is een uitgebreide aangepaste firmware-modificatie gebaseerd op de **PE5PVB v2.20** kern voor **TEF6686 + ESP32** (`ILI9341 320×240`) ontvangers. Speciaal ontwikkeld voor verre DX-ontvangst buiten de stad, zwakke signalen en zelfstandig gebruik in het veld zonder internetverbinding.

* **Talen van Gids & Werkplaats:** Volledige vertaling van de gehele **ingebouwde gids van 41 pagina's**, de **Werkplaats (`Tools & Hulpmiddelen`)** en alle aangepaste menu's is beschikbaar in het **Oekraïens (`Українська`)**, **Engels (`English`)** en **Nederlands**. Bij andere menutaalkeuzes schakelen deze secties automatisch over naar het Engels.
* **Ingebouwde Offline Gids van 41 Pagina's (`NOR Flash`):**
  * **Pagina 1:** Belangrijke regels voor antenne-, statische- en bliksembeveiliging van de gevoelige TEF6686-ingang.
  * **Pagina's 2–10:** Overzichtelijke frequentietabellen voor FM, Korte Golf (dag/nacht & 13–60m banden), Middengolf, Lange Golf, Maritieme/Luchtvaart SOS-frequenties en tijdbakens (`RWM`) — tik of druk met de encoder om direct af te stemmen.
  * **Pagina's 11–13:** Ingangsbeveiligingsschema (`100k–1M` weerstand + `2× 1N4148` diodes), automatische live antennecalculator voor de huidige frequentie en tips voor coax- en langdraadmontage.
  * **Pagina's 14–29:** Fysica van radiogolven, basisprincipes van Morse-telegrafie, volledige handleiding voor fysieke knoppen en encoder, uitleg bij alle menu-instellingen, profielvergelijking Stad vs. Buiten DX, inhoudsopgave en opmerkingen van de auteur.
  * **Pagina's 30–38:** Visuele spiekbrief van 9 pagina's met alle instellingen voor **Stad (veel storing)** versus **Buiten de stad (zwakke verre DX-signalen)**.
  * **Pagina 39:** Ingebouwde softwarematige **Encoder Kalibratie** (`MECH/OPT`, `DIR/REV`, gevoeligheid `1–4`) voor nauwkeurige afstemming op uw draaiknop.
  * **Pagina's 40–41:** Over de firmware & directe toegang tot de **Werkplaats**.
* **Werkplaats (`Tools & Hulpmiddelen` — 2 Pagina's):**
  * **Accuduur Timer:** Houdt de huidige sessietijd, vorige sessie en het hoogste accurecord bij in het NVS-geheugen.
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

### Aanbevolen Instellingen: Stad vs. Buiten DX (`MOD 26`)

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
1. **Update bovenop bestaande PE5PVB-firmware (`0x10000`):** Flash `TEF6686_ESP32_MOD26_UPDATE_0x10000.bin` op adres **`0x10000`** met *ESP32 Flash Download Tool* of *esptool* (behoudt uw huidige touchscreen-kalibratie en instellingen).
2. **Volledige schone installatie (`0x0000`):** Flash `TEF6686_ESP32_MOD26_FULL_0x0000.bin` op adres **`0x0000`** op een lege ESP32 of voor volledig herstel.