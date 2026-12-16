#include "soc/soc.h"
#include <Preferences.h>
Preferences userFmPrefs;
uint16_t userFmFreq[96];
bool fmListFromMenu = false;
bool userFmLoaded = false;
bool userFmClearMode = false;
int8_t bookSelIdx = -1;
uint8_t lastDrawnBand = 255;

#include "soc/rtc_cntl_reg.h"
#include <WiFiClient.h>
#include <HTTPClient.h>
#include <EEPROM.h>
#include <Wire.h>
#include <math.h>
#include <TimeLib.h>
#include <TFT_eSPI.h>               // https://github.com/ohmytime/TFT_eSPI_DynamicSpeed/archive/refs/heads/master.zip (please then edit the User_Setup.h as described in the Wiki)
#include <Hash.h>                   // https://github.com/bbx10/Hash_tng/archive/refs/heads/master.zip
#include <WebServer.h>
#include <SPIFFS.h>
#include "src/NTPupdate.h"
#include "src/WiFiConnect.h"
#include "src/WiFiConnectParam.h"
#include "src/FONT16.h"
//#include "src/FONT16.h"
#include "src/FONT28.h"
//#include "src/FONT28.h"
#include "src/FONT48DEC.h"
#include "src/FREQFONT.h"
#include "src/TEF6686.h"
#include "src/constants.h"
#include "src/language.h"
#include "src/gui.h"
#include "src/guide_full.h"
#include "src/baluns_gui.h"
#include "src/dx_calc_gui.h"
#include "src/comms.h"
#include "src/rds.h"
#include "src/touch.h"
#include "src/logbook.h"

#define ROTARY_PIN_A    34
#define ROTARY_PIN_B    36
#define ROTARY_BUTTON   39
#define PIN_POT         35
#define BATTERY_PIN     13
#define BANDBUTTON       4
#define BWBUTTON        25
#define MODEBUTTON      26
#define CONTRASTPIN     2
#define STANDBYLED      19
#define SMETERPIN       27
#define TOUCHIRQ        33
#define EXT_IRQ         14

#define DYNAMIC_SPI_SPEED   // uncomment to enable dynamic SPI Speed https://github.com/ohmytime/TFT_eSPI_DynamicSpeed
//#define HAS_AIR_BAND        // uncomment to enable Air Band(Make sure you have Air Band extend board)

#ifdef ARS
TFT_eSPI tft = TFT_eSPI(320, 240);
#else
TFT_eSPI tft = TFT_eSPI(240, 320);
#endif

#ifdef DYNAMIC_SPI_SPEED
bool dynamicspi = true;
#else
bool dynamicspi = false;
#endif

bool advancedRDS;
bool afmethodBold;
bool afpage;
bool afscreen;
bool aftest;
bool artheadold;
bool autoDST;
bool autolog;
bool autologged;
bool autosquelch = true;
bool batterydetect = true;
bool beepresetstart;
bool beepresetstop;
bool BWreset;
bool bwtouchtune;
bool BWtune;
bool change;
bool clockampm;
bool compressedold;
bool direction;
bool dropout;
bool dynamicPTYold;
bool edgebeep;
bool externaltune;
bool findMemoryAF;
bool firstTouchHandled = false;
bool flashing;
bool fmsi;
bool fullsearchrds;
bool hasafold;
bool hasCTold;
bool haseonold;
bool hasrtplusold;
bool hastmcold;
bool initdxscan;
bool invertdisplay;
bool leave;
bool LowLevelInit;
bool memorystore;
bool memreset;
bool memtune;
bool menu;
bool menuopen;
bool mwstepsize;
#ifdef HAS_AIR_BAND
bool airstepsize;
#endif
bool nobattery;
bool NTPupdated;
bool optenc;
bool rdsflagreset;
bool rdsreset;
bool RDSSPYTCP;
bool RDSSPYUSB;
bool RDSstatus;
bool RDSstatusold;
bool rdsstereoold;
bool rotaryaccelerate = true;
bool rtcset;
bool scandxmode;
bool scanholdflag;
bool scanholdonsignal;
bool scanmem;
bool scanmute;
bool screenmute;
bool screensavertriggered = false;
bool seek;
bool seekinit;
bool setupmode;
bool showclock;
bool showlongps;
bool usesquelch;
bool softmuteam;
bool softmutefm;
bool SQ;
bool Stereostatusold;
bool StereoToggle;
bool store;
bool TAold;
bool TPold;
bool touchrepeat = false;
bool touch_detect;
bool tuned;
bool USBmode;
bool XDRGTKdata;
bool XDRGTKMuteScreen;
bool XDRGTKTCP;
bool XDRGTKUSB;
bool XDRMute;
bool XDRScan;
bool wifi;
bool wificonnected;
byte af_counterold;
byte aid_counterold;
byte af;
byte afpagenr;
byte amagc;
byte amnb;
byte amscansens;
byte audiomode;
byte band;
byte bandAM;
byte bandFM;
byte bandforbidden;
byte battery;
byte batteryold;
byte batteryoptions;
byte BWset;
byte BWsettemp;
byte BWsetAM;
byte BWsetFM;
byte BWsetRecall;
byte BWtemp;
byte charwidth = 8;
byte chipmodel;
byte hardwaremodel;
byte ContrastSet;
byte CurrentSkin;
byte CurrentTheme;
byte displayflip;
byte ECCold;
byte eonptyold[20];
byte EQset;
byte fmagc;
byte fmscansens;
byte fmdefaultstepsize;
byte fmnb;
byte fmdeemphasis;
byte freqfont;
byte amcodect;
byte amcodectcount;
byte amgain;
byte freqoldcount;
byte HighCutLevel;
byte HighCutOffset;
byte items[10] = {10, static_cast<byte>(dynamicspi ? 10 : 9), 10, 10, 10, 10, 9, 10, 10, 9};
byte iMSEQ;
byte iMSset;
byte language;
byte licold;
byte longbandpress;
byte memdoublepi;
byte memorypos;
byte memoryposold;
byte memoryposstatus;
byte mempionly;
byte memstartpos;
byte memstoppos;
byte menuitem;
byte menupage;
byte MSold;
byte poweroptions;
byte rdsblockold;
byte rdsqualityold;
byte rotarymode;
byte touchrotating;
byte scancancel;
byte scanstart;
byte scanstop;
byte scanhold;
byte scanmodeold;
byte screensaverOptions[5] = {0, 3, 10, 30, 60};
byte screensaverset;
byte showmodulation;
byte showrdserrors;
byte showSWMIBand;
byte submenu;
byte stationlistid;
byte nowToggleSWMIBand = 1;
byte stepsize;
byte StereoLevel;
byte subnetclient;
byte TEF;
byte tot;
byte tunemode;
byte unit;
byte spispeed;
char buff[16];
char eonpicodeold[20][6];
char programTypePrevious[18];
char rabbitearstime[100][21];
const uint8_t* currentFont = nullptr;
float vPerold;
int ActiveColor;
int ActiveColorSmooth;
int AGC;
int AMLevelOffset;
int BackgroundColor;
int BackgroundColor1;
int BackgroundColor2;
int BackgroundColor3;
int BackgroundColor4;
int BackgroundColor5;
int BarSignificantColor;
int BarInsignificantColor;
int BatteryValueColor;
int BatteryValueColorSmooth;
int batupdatetimer;
int BWAutoColor;
int BWAutoColorSmooth;
int BWOld;
int bwupdatetimer;
int DeEmphasis;
int DisplayedSegments;
int ForceMono;
int FrameColor;
int FreqColor;
int FreqColorSmooth;
int freq_in = 0;
int freqold;
int GreyoutColor;
int InsignificantColor;
int InsignificantColorSmooth;
int menuoption = ITEM1;
int ModBarInsignificantColor;
int ModBarSignificantColor;
int MStatusold;
int offsetupdatetimer;
int OStatusold;
int peakholdold;
int peakholdtimer;
int PrimaryColor;
int PrimaryColorSmooth;
int RDSColor;
int RDSColorSmooth;
int RDSDropoutColor;
int RDSDropoutColorSmooth;
int SignificantColor;
int SignificantColorSmooth;
int StereoColor;
int StereoColorSmooth;
int WifiColorHigh;
int WifiColorLow;
int SquelchShow;
int rotary;
int rotarycounter;
int rotarycounteraccelerator;
int rssi;
int rssiold = 200;
int scanner_filter;
int SecondaryColor;
int SecondaryColorSmooth;
int SNRupdatetimer;
int Sqstatusold;
int Squelch;
int Squelchold;
int SStatusold;
int Stereostatus;
int volume;
int XDRBWset;
int XDRBWsetold;
int xPos;
int xPos2;
int xPos3;
int xPos4;
int xPos5;
int16_t OStatus;
int16_t SAvg;
int16_t SAvg2;
int16_t SAvg3;
int16_t SAvg4;
int16_t SAvg5;
int16_t SStatus;
int16_t MP;
int16_t US;
int8_t MPold = 0;
int8_t USold = 0;
int8_t LevelOffset;
int8_t LowLevelSet;
int8_t NTPoffset;
int8_t CN;
int8_t CNold;
int8_t VolSet;
float batteryVold;
IPAddress remoteip;
String AIDString;
String cryptedpassword;
String ECColdString;
String ECCString;
String eonpsold[20];
String LIColdString;
String LICString;
String pinstringold;
String PIold;
String PSold;
String ptynold = " ";
String PTYold;
String RabbitearsPassword;
String RabbitearsUser;
String rds_clock;
String rds_clockold;
String rds_date;
String rds_dateold;
String RDSSPYRDS;
String RDSSPYRDSold;
String RTold;
String salt;
String saltkey = "                ";
String stationIDold;
String stationStateold;
String StereoStatusCommand;
String StereoStatusCommandold;
String SWMIBandstring = String();
String SWMIBandstringold = String();
String XDRGTK_key;
String XDRGTKRDS;
String XDRGTKRDSold;
uint16_t BW;
uint16_t MStatus;
uint16_t rabbitearspi[100]; // first is for 88.1, 2nd 88.3, etc. to 107.9 MHz
uint16_t SWMIBandPos;
uint16_t SWMIBandPosold;
uint16_t TouchCalData[5];
uint16_t USN;
uint16_t WAM;
uint8_t buff_pos;
unsigned int ConverterSet;
unsigned int freq_scan;
unsigned int frequency;
unsigned int frequency_OIRT;
unsigned int frequency_AM;
unsigned int frequency_LW;
unsigned int frequency_MIBand_11M;
unsigned int frequency_MIBand_120M;
unsigned int frequency_MIBand_13M;
unsigned int frequency_MIBand_15M;
unsigned int frequency_MIBand_160M;
unsigned int frequency_MIBand_16M;
unsigned int frequency_MIBand_19M;
unsigned int frequency_MIBand_22M;
unsigned int frequency_MIBand_25M;
unsigned int frequency_MIBand_31M;
unsigned int frequency_MIBand_41M;
unsigned int frequency_MIBand_49M;
unsigned int frequency_MIBand_60M;
unsigned int frequency_MIBand_75M;
unsigned int frequency_MIBand_90M;
unsigned int frequency_MW;
unsigned int frequency_SW;
#ifdef HAS_AIR_BAND
unsigned int frequency_AIR;
unsigned int AIRHighEdgeSet;
unsigned int AIRLowEdgeSet;
#endif
unsigned int frequencyold;
unsigned int HighEdgeOIRTSet;
unsigned int HighEdgeSet;
unsigned int LowEdgeOIRTSet;
unsigned int logcounter;
unsigned int LowEdgeSet;
unsigned int LWHighEdgeSet;
unsigned int LWLowEdgeSet;
unsigned int mappedfreqold[20];
unsigned int mappedfreqold2[20];
unsigned int mappedfreqold3[20];
unsigned int memstartfreq;
unsigned int memstopfreq;
unsigned int MWHighEdgeSet;
unsigned int MWLowEdgeSet;
unsigned int scanner_end;
unsigned int scanner_start;
unsigned int scanner_step;
unsigned int SWHighEdgeSet;
unsigned int SWLowEdgeSet;
unsigned long afticker;
unsigned long aftickerhold;
unsigned long aftimer;
unsigned long autosquelchtimer;
unsigned long eonticker;
unsigned long eontickerhold;
unsigned long flashingtimer;
unsigned long keypadtimer;
unsigned long lastTouchTime = 0;
unsigned long lowsignaltimer;
unsigned long ModulationpreviousMillis;
unsigned long ModulationpeakPreviousMillis;
unsigned long NTPtimer;
unsigned long peakholdmillis;
unsigned long pslongticker;
unsigned long pslongtickerhold;
unsigned long rtplusticker;
unsigned long rtplustickerhold;
unsigned long rtticker;
unsigned long rttickerhold;
unsigned long rotarytimer;
unsigned long scantimer;
unsigned long signalstatustimer;
unsigned long tottimer;
unsigned long tuningtimer;
unsigned long udplogtimer;
unsigned long udptimer;

struct HSV {
  float h;
  float s;
  float v;
};

mem presets[EE_PRESETS_CNT];
TEF6686 radio;
ESP32Time rtc(0);

TFT_eSprite FrequencySprite = TFT_eSprite(&tft);
TFT_eSprite RDSSprite = TFT_eSprite(&tft);
TFT_eSprite SquelchSprite = TFT_eSprite(&tft);
TFT_eSprite FullLineSprite = TFT_eSprite(&tft);
TFT_eSprite OneBigLineSprite = TFT_eSprite(&tft);
TFT_eSprite SignalSprite = TFT_eSprite(&tft);
TFT_eSprite PSSprite = TFT_eSprite(&tft);

WiFiConnect wc;
WiFiServer Server(7373);
WiFiClient RemoteClient;
WiFiUDP Udp;
WebServer webserver(80);

hw_timer_t *timScreensaver = NULL;
byte screensaver_IRQ = OFF;
// === 37-СТОРІНКОВА КНИГА ЧАСТОТ ТА ДОВІДНИК ===
uint8_t encThreshold = 2;
void loadEncThreshold() {
  Preferences p;
  p.begin("abc_enc", true);
  encThreshold = p.getUChar("thr", 2);
  if (encThreshold < 1 || encThreshold > 4) encThreshold = 2;
  p.end();
}
void saveEncThreshold(uint8_t thr) {
  encThreshold = thr;
  Preferences p;
  p.begin("abc_enc", false);
  p.putUChar("thr", thr);
  p.end();
}
bool fmListOpen = false;
uint8_t fmListPage = 0;

struct StationPreset {
  uint16_t freq;
  const char* name;
};

extern const StationPreset fmStations[104] = {
  // Сторінка 1 (0..15): Ближні та потужні станції (Бердичів, Житомир, Вінниця)
  {8760,  "87.60 Perets FM"},    {8800,  "88.00 Armiya FM"},
  {8820,  "88.20 Bayraktar"},    {8860,  "88.60 Radio NV"},
  {8930,  "89.30 Ukr.Radio"},    {9000,  "90.00 Record FM"},
  {9090,  "90.90 Pryamiy FM"},   {9130,  "91.30 My-Ukraina"},
  {9170,  "91.70 Radio Roks"},   {9210,  "92.10 Kiss FM"},
  {9270,  "92.70 Melodiya"},     {9350,  "93.50 Shlyager FM"},
  {9420,  "94.20 Radio Relax"},  {9480,  "94.80 Nashe Radio"},
  {9540,  "95.40 Promin"},       {9610,  "96.10 Kultura"},

  // Сторінка 2 (16..31): Житомир і Вінниця (середня дальність)
  {9650,  "96.50 Hit FM"},       {9720,  "97.20 Lux FM"},
  {9780,  "97.80 Misto nad B."}, {9830,  "98.30 Kraina FM"},
  {9860,  "98.60 Tact FM"},      {9900,  "99.00 Avtoradio"},
  {9940,  "99.40 Pyatnytsya"},   {9980,  "99.80 Champion"},
  {10030, "100.30 Shanson"},     {10070, "100.70 Zhytomyr"},
  {10110, "101.10 DJ FM"},       {10130, "101.30 Power FM"},
  {10170, "101.70 Radio 10"},    {10220, "102.20 Zhyva Xv."},
  {10270, "102.70 Europa Plus"}, {10320, "103.20 Svoboda FM"},

  // Сторінка 3 (32..47): Регіональні та сусідні області
  {10340, "103.40 Ukr.Radio"},   {10370, "103.70 Promin"},
  {10400, "104.00 Kultura"},     {10450, "104.50 Radio NV"},
  {10490, "104.90 Armiya FM"},   {10520, "105.20 Bayraktar"},
  {10560, "105.60 Radio Roks"},  {10590, "105.90 Hit FM"},
  {10610, "106.10 Kiss FM"},     {10640, "106.40 Lux FM"},
  {10660, "106.60 Melodiya"},    {10690, "106.90 Shlyager"},
  {10710, "107.10 Nashe Radio"}, {10730, "107.30 Radio Relax"},
  {10750, "107.50 Kraina FM"},   {10780, "107.80 My-Ukraina"},

  // Сторінка 4 (48..63): Дальній прийом (Київ, Хмельницький, Рівне, Біла Церква)
  {8790,  "87.90 Kyiv DX"},      {8900,  "89.00 Rivne DX"},
  {8970,  "89.70 Khmelnytsk"},   {9040,  "90.40 Bila Tserk."},
  {9240,  "92.40 Kyiv Roks"},    {9310,  "93.10 Rivne FM"},
  {9380,  "93.80 Khmel. DX"},    {9510,  "95.10 Bila Ts. 2"},
  {9570,  "95.70 Kyiv NV"},      {9680,  "96.80 Kyiv DJ FM"},
  {9750,  "97.50 Rivne Hit"},    {9800,  "98.00 Kyiv Relax"},
  {10000, "100.00 Kyiv Lux"},    {10150, "101.50 Khmel. Lux"},
  {10250, "102.50 Prostir FM"},  {10500, "105.00 Ukr.Radio K"},

    // Сторінка 5 (64..71): КХ ДЕНЬ (09-18г) АЗІЯ ТА СХІД (6 пунктів)
  {13570, tr3("13570-13870 22m 13-20г ЄВРОПА/АЗІЯ", "13570-13870 22m 13-20u EUROPA/AZIE", "13570-13870 22m 13-20h EUROPE/ASIA")},
  {15100, tr3("15100-15800 19m 10-18г СХІД/АЗ", "15100-15800 19m 10-18u OOST/AZ", "15100-15800 19m 10-18h EAST/AS")},
  {17480, tr3("17480-17900 16m 10-17г КИТАЙ/АЗ", "17480-17900 16m 10-17u CHINA/AZ", "17480-17900 16m 10-17h CHINA/AS")},
  {18900, tr3("18900-19020 15m 11-16г АЗІЯ", "18900-19020 15m 11-16u AZIE", "18900-19020 15m 11-16h ASIA")},
  {21450, tr3("21450-21850 13m 12-15г СХІД", "21450-21850 13m 12-15u OOST", "21450-21850 13m 12-15h EAST")},
  {25670, tr3("25670-26100 11m 12-15г ПІК DX", "25670-26100 11m 12-15u PIEK DX", "25670-26100 11m 12-15h PEAK DX")},
  {13600, tr3("13600 kHz КХ Світ/Євр (День)", "13600 kHz KG Wereld/Eur (Dag)", "13600 kHz SW World/Eur (Day)")},
  {15400, tr3("15400 kHz КХ Світ/Аз (День)", "15400 kHz KG Wereld/Az (Dag)", "15400 kHz SW World/As (Day)")},

  // Сторінка 6 (72..79): КХ ВЕЧІР І НІЧ (16-07г) ЄВРОПА (8 пунктів)
  {11600, tr3("11600-12100 25m 16-23г ЄВРОПА/СХІД", "11600-12100 25m 16-23u EUROPA/OOST", "11600-12100 25m 16-23h EUROPE/EAST")},
  {9400,  tr3("9400-9900   31m 17-01г СВІТ/ЄВРОПА", "9400-9900   31m 17-01u WERELD/EUROPA", "9400-9900   31m 17-01h WORLD/EUROPE")},
  {7200,  tr3("7200-7600   41m 19-07г ЄВРОПА",      "7200-7600   41m 19-07u EUROPA",      "7200-7600   41m 19-07h EUROPE")},
  {5900,  tr3("5900-6200   49m 20-06г БЛИЗ.ЄВРОПА", "5900-6200   49m 20-06u NABIJ EUROPA", "5900-6200   49m 20-06h NEAR EUROPE")},
  {4750,  tr3("4750-5060   60m 21-06г ЄВРОПА/ТРОП.", "4750-5060   60m 21-06u EUROPA/TROP.", "4750-5060   60m 21-06h EUROPE/TROP.")},
  {3900,  tr3("3900-4000   75m 22-05г ЄВРОПА",      "3900-4000   75m 22-05u EUROPA",      "3900-4000   75m 22-05h EUROPE")},
  {3200,  tr3("3200-3400   90m 22-05г НІЧ", "3200-3400   90m 22-05u NACHT", "3200-3400   90m 22-05h NIGHT")},
  {2300,  tr3("2300-2495  120m 23-04г ЗИМА", "2300-2495  120m 23-04u WINTER", "2300-2495  120m 23-04h WINTER")},

  // Сторінка 7 (80..87): СХ ТА ДХ МОВЛЕННЯ (ТОЧНИЙ ЧАС) (5 пунктів)
  {153,   tr3("153 kHz  ДХ Румунія (00-24г)", "153 kHz  LG Roemenie (00-24u)", "153 kHz  LW Romania (00-24h)")},
  {225,   tr3("225 kHz  ДХ Польща 1 (00-24г)", "225 kHz  LG Polen 1 (00-24u)", "225 kHz  LW Poland 1 (00-24h)")},
  {549,   tr3("549 kHz  СХ Укр.Радіо (18-07г)", "549 kHz  MG Ukr.Radio (18-07u)", "549 kHz  MW Ukr.Radio (18-07h)")},
  {1278,  tr3("1278 kHz СХ Укр.Радіо (18-07г)", "1278 kHz MG Ukr.Radio (18-07u)", "1278 kHz MW Ukr.Radio (18-07h)")},
  {1413,  tr3("1413 kHz СХ Вести ФМ (19-06г)", "1413 kHz MG Vesti FM (19-06u)", "1413 kHz MW Vesti FM (19-06h)")},
  {540,   tr3("540 kHz  СХ Угорщина (00-24г)", "540 kHz  MG Hongarije (00-24u)", "540 kHz  MW Hungary (00-24h)")},
  {648,   tr3("648 kHz  СХ BBC Європа (Веч/Ніч)", "648 kHz  MG BBC Europa (Av/Nacht)", "648 kHz  MW BBC Europe (Eve/Night)")},
  {1386,  tr3("1386 kHz СХ Литва/Балтія (Ніч)", "1386 kHz MG Litouwen/Balt (Nacht)", "1386 kHz MW Lithuania/Balt (Night)")},

  // Сторінка 8 (88..95): SOS МОРСЬКІ, АВІА ТА МАЯКИ ЧАСУ (8 пунктів)
  {2182,  tr3("2182 kHz  МОРЕ SOS 24г Міжнар", "2182 kHz  ZEE SOS 24u Internat", "2182 kHz  SEA SOS 24h Internat")},
  {3023,  tr3("3023 kHz  АВІА SOS 24г Пошук/Рят", "3023 kHz  LUCHT SOS 24u SAR", "3023 kHz  AIR SOS 24h SAR")},
  {4125,  tr3("4125 kHz  МОРЕ SOS / Виклик 4m", "4125 kHz  ZEE SOS / Oproep 4m", "4125 kHz  SEA SOS / Calling 4m")},
  {6215,  tr3("6215 kHz  МОРЕ SOS / Виклик 6m", "6215 kHz  ZEE SOS / Oproep 6m", "6215 kHz  SEA SOS / Calling 6m")},
  {8291,  tr3("8291 kHz  МОРЕ SOS / Виклик 8m", "8291 kHz  ZEE SOS / Oproep 8m", "8291 kHz  SEA SOS / Calling 8m")},
  {4996,  tr3("4996 kHz  RWM Маяк часу 24г", "4996 kHz  RWM Tijdbaken 24u", "4996 kHz  RWM Time Beacon 24h")},
  {9996,  tr3("9996 kHz  RWM Маяк часу 24г", "9996 kHz  RWM Tijdbaken 24u", "9996 kHz  RWM Time Beacon 24h")},
  {14996, tr3("14996 kHz RWM Маяк часу 24г", "14996 kHz RWM Tijdbaken 24u", "14996 kHz RWM Time Beacon 24h")},

  // Сторінка 9 (96..103): МЕТРОВІ ДІАПАЗОНИ КХ (13-60 м) (8 пунктів)
  {4900,  tr3("4900 kHz 60m ТРОПІЧНИЙ / НІЧ", "4900 kHz 60m TROPISCH / NACHT", "4900 kHz 60m TROPICAL / NIGHT")},
  {6070,  tr3("6070 kHz 49m ВЕЧІР / НІЧ (ITU)", "6070 kHz 49m AVOND / NACHT (ITU)", "6070 kHz 49m EVE / NIGHT (ITU)")},
  {7300,  tr3("7300 kHz 41m ВЕЧІР / РАНОК", "7300 kHz 41m AVOND / OCHTEND", "7300 kHz 41m EVE / MORNING")},
  {9500,  tr3("9500 kHz 31m ВСЕСВІТНІЙ 24/7", "9500 kHz 31m WERELDWIJD 24/7", "9500 kHz 31m WORLDWIDE 24/7")},
  {11800, tr3("11800 kHz 25m ДЕНЬ / ВЕЧІР (DX)", "11800 kHz 25m DAG / AVOND (DX)", "11800 kHz 25m DAY / EVENING (DX)")},
  {15300, tr3("15300 kHz 19m ДЕННИЙ ДАЛЬНІЙ", "15300 kHz 19m DAG VERRE DX", "15300 kHz 19m DAYTIME LONG DX")},
  {17700, tr3("17700 kHz 16m ДЕНЬ / СОНЦЕ (DX)", "17700 kHz 16m DAG / ZON (DX)", "17700 kHz 16m DAY / SOLAR (DX)")},
  {21600, tr3("21600 kHz 13m ДЕНЬ МАКС.ПРОХІД", "21600 kHz 13m DAG MAX.BEREIK", "21600 kHz 13m DAY MAX.SKIP")}
};

uint8_t calMonth = 0; // 0..11 = 2027 рік, 12..23 = 2028 рік

const char* tr3(const char* ua, const char* nl, const char* en);
bool isUaHoliday(uint16_t y, uint8_t m, uint8_t d, const char** hName) {
  if (m == 1 && d == 1)  { *hName = tr3("1.01 Новий рік", "1.01 Nieuwjaar", "1.01 New Year"); return true; }
  if (m == 3 && d == 8)  { *hName = tr3("8.03 Міжнар. жін. день", "8.03 Vrouwendag", "8.03 Women's Day"); return true; }
  if (m == 5 && d == 1)  { *hName = tr3("1.05 День праці", "1.05 Dag van de Arbeid", "1.05 Labor Day"); return true; }
  if (m == 5 && d == 8)  { *hName = tr3("8.05 День пам'яті та примир.", "8.05 Herdenkingsdag", "8.05 Remembrance Day"); return true; }
  if (m == 6 && d == 28) { *hName = tr3("28.06 День Конституції", "28.06 Grondwetdag (UA)", "28.06 Constitution Day"); return true; }
  if (m == 7 && d == 15) { *hName = tr3("15.07 День Української Держ.", "15.07 Staatshoofddag (UA)", "15.07 Statehood Day"); return true; }
  if (m == 8 && d == 24) { *hName = tr3("24.08 День Незалежності", "24.08 Onafhankelijkheidsdag", "24.08 Independence Day"); return true; }
  if (m == 10 && d == 1) { *hName = tr3("1.10 День захисників і захисниць", "1.10 Verdedigersdag (UA)", "1.10 Defenders Day"); return true; }
  if (m == 12 && d == 25){ *hName = tr3("25.12 Різдво Христове", "25.12 Kerstmis", "25.12 Christmas"); return true; }
  if (y == 2027 && m == 5 && d == 2)  { *hName = tr3("2.05 Великдень (Пасха)", "2.05 Pasen (UA)", "2.05 Easter (UA)"); return true; }
  if (y == 2027 && m == 6 && d == 20) { *hName = tr3("20.06 Трійця", "20.06 Pinksteren (UA)", "20.06 Trinity (UA)"); return true; }
  if (y == 2028 && m == 4 && d == 16) { *hName = tr3("16.04 Великдень (Пасха)", "16.04 Pasen (UA)", "16.04 Easter (UA)"); return true; }
  if (y == 2028 && m == 6 && d == 4)  { *hName = tr3("4.06 Трійця", "4.06 Pinksteren (UA)", "4.06 Trinity (UA)"); return true; }
  return false;
}

void DrawCalendarPage() {
  const char* mNamesUA[]={"СІЧЕНЬ","ЛЮТИЙ","БЕРЕЗЕНЬ","КВІТЕНЬ","ТРАВЕНЬ","ЧЕРВЕНЬ","ЛИПЕНЬ","СЕРПЕНЬ","ВЕРЕСЕНЬ","ЖОВТЕНЬ","ЛИСТОПАД","ГРУДЕНЬ"}; const char* mNamesNL[]={"JANUARI","FEBRUARI","MAART","APRIL","MEI","JUNI","JULI","AUGUSTUS","SEPTEMBER","OKTOBER","NOVEMBER","DECEMBER"}; const char* mNamesEN[]={"JANUARY","FEBRUARY","MARCH","APRIL","MAY","JUNE","JULY","AUGUST","SEPTEMBER","OCTOBER","NOVEMBER","DECEMBER"}; const char** mNames = (strcmp(myLanguage[language][0], "Українська") == 0) ? mNamesUA : ((strcmp(myLanguage[language][0], "Nederlands") == 0) ? mNamesNL : mNamesEN);
  const uint8_t mDays[] = {31,28,31,30,31,30,31,31,30,31,30,31};
  uint16_t year = 2027 + (calMonth / 12);
  uint8_t mIdx = calMonth % 12;
  uint8_t daysInMonth = mDays[mIdx];
  if (year == 2028 && mIdx == 1) daysInMonth = 29;

  uint16_t totalDays = 0;
  for (uint8_t i = 0; i < calMonth; i++) {
    uint16_t yTmp = 2027 + (i / 12);
    uint8_t mTmp = i % 12;
    totalDays += mDays[mTmp] + ((yTmp == 2028 && mTmp == 1) ? 1 : 0);
  }
  uint8_t startDow = (4 + totalDays) % 7;

  tft.drawRect(2, 2, 74, 22, ActiveColor);
  tftPrint(-1, tr3("< МІС", "< MND", "< MON"), 14, 5, ActiveColor, BackgroundColor, 16);
  char headBuf[24];
  snprintf(headBuf, sizeof(headBuf), "%s %d", mNames[mIdx], year);
  tftPrint(0, headBuf, 160, 5, PrimaryColor, BackgroundColor, 16);
  tft.drawRect(244, 2, 74, 22, ActiveColor);
  tftPrint(-1, tr3("МІС >", "MND >", "MON >"), 256, 5, ActiveColor, BackgroundColor, 16);

  const char* dUA[]={"ПН","ВТ","СР","ЧТ","ПТ","СБ","НД"}; const char* dNL[]={"MA","DI","WO","DO","VR","ZA","ZO"}; const char* dEN[]={"MO","TU","WE","TH","FR","SA","SU"}; const char** dNames = (strcmp(myLanguage[language][0], "Українська") == 0) ? dUA : ((strcmp(myLanguage[language][0], "Nederlands") == 0) ? dNL : dEN);
  for (uint8_t c = 0; c < 7; c++) {
    uint16_t colColor = (c >= 5) ? TFT_RED : ActiveColor;
    tftPrint(0, dNames[c], 24 + c * 45, 28, colColor, BackgroundColor, 16);
  }
  tft.drawLine(4, 46, 316, 46, PrimaryColor);

  const char* monthHoliday = "";
  uint8_t row = 0, col = startDow;
  for (uint8_t d = 1; d <= daysInMonth; d++) {
    const char* hTmp = "";
    bool hol = isUaHoliday(year, mIdx + 1, d, &hTmp);
    if (hol) monthHoliday = hTmp;
    uint16_t dColor = (col >= 5 || hol) ? TFT_RED : PrimaryColor;
    char dBuf[16];
    snprintf(dBuf, sizeof(dBuf), "%d", d);
    tftPrint(0, dBuf, 24 + col * 45, 51 + row * 23, dColor, BackgroundColor, 16);
    col++;
    if (col >= 7) { col = 0; row++; }
  }

  if (monthHoliday[0] != '\0') {
    tftPrint(0, monthHoliday, 160, 192, TFT_RED, BackgroundColor, 16);
  } else {
    tftPrint(0, tr3("УКРАЇНА (2027 - 2028)", "OEKRAINE (2027 - 2028)", "UKRAINE (2027 - 2028)"), 160, 192, ActiveColor, BackgroundColor, 16);
  }
}

void DrawProtectionPage() {
  if (strcmp(myLanguage[language][0], "Nederlands") == 0) {

  tftPrint(0, "TEF6686 INGANGSBEVEILIGING", 160, 2, ActiveColor, BackgroundColor, 16);

  // Сигнальна лінія (Центральна жила -> Вхід радіо)
  tftPrint(-1, "ANT", 6, 62, ActiveColor, BackgroundColor, 16);
  tft.drawLine(36, 70, 250, 70, PrimaryColor);
  tft.drawRect(250, 58, 66, 28, ActiveColor);
  tftPrint(0, "TEF6686", 283, 62, ActiveColor, BackgroundColor, 16);

  // Лінія корпусу (GND)
  tft.drawLine(65, 142, 235, 142, PrimaryColor);
  tft.drawLine(150, 142, 150, 154, PrimaryColor);
  tft.drawLine(138, 154, 162, 154, ActiveColor);
  tft.drawLine(143, 158, 157, 158, ActiveColor);
  tft.drawLine(147, 162, 153, 162, ActiveColor);

  // Резистор 100k - 1M (стікання статики)
  tft.drawLine(85, 70, 85, 90, PrimaryColor);
  tft.drawRect(79, 90, 12, 34, ActiveColor);
  tft.drawLine(85, 124, 85, 142, PrimaryColor);
  tftPrint(-1, "R 100k-", 8, 92, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "1 MOm", 14, 110, PrimaryColor, BackgroundColor, 16);

  // Діод 1 (вниз) та Діод 2 (вгору) зустрічно-паралельно
  tft.drawLine(165, 70, 165, 98, PrimaryColor);
  tft.drawTriangle(158, 98, 172, 98, 165, 112, TFT_RED);
  tft.drawLine(158, 112, 172, 112, TFT_RED);
  tft.drawLine(165, 112, 165, 142, PrimaryColor);

  tft.drawLine(200, 70, 200, 98, PrimaryColor);
  tft.drawTriangle(193, 112, 207, 112, 200, 98, TFT_RED);
  tft.drawLine(193, 98, 207, 98, TFT_RED);
  tft.drawLine(200, 112, 200, 142, PrimaryColor);
  tftPrint(-1, "2x 1N4148", 216, 98, TFT_RED, BackgroundColor, 16);

  // Пояснення знизу
  tftPrint(0, "DIRECT OP ANTENNEBUS SOLDEREN!", 160, 168, ActiveColor, BackgroundColor, 16);
  tftPrint(0, "Tussen kern en massa (GND)", 160, 188, PrimaryColor, BackgroundColor, 16);

    return;
  }
  if (strcmp(myLanguage[language][0], "Українська") != 0) {

  tftPrint(0, "TEF6686 INPUT PROTECTION", 160, 2, ActiveColor, BackgroundColor, 16);

  // Сигнальна лінія (Центральна жила -> Вхід радіо)
  tftPrint(-1, "ANT", 6, 62, ActiveColor, BackgroundColor, 16);
  tft.drawLine(36, 70, 250, 70, PrimaryColor);
  tft.drawRect(250, 58, 66, 28, ActiveColor);
  tftPrint(0, "TEF6686", 283, 62, ActiveColor, BackgroundColor, 16);

  // Лінія корпусу (GND)
  tft.drawLine(65, 142, 235, 142, PrimaryColor);
  tft.drawLine(150, 142, 150, 154, PrimaryColor);
  tft.drawLine(138, 154, 162, 154, ActiveColor);
  tft.drawLine(143, 158, 157, 158, ActiveColor);
  tft.drawLine(147, 162, 153, 162, ActiveColor);

  // Резистор 100k - 1M (стікання статики)
  tft.drawLine(85, 70, 85, 90, PrimaryColor);
  tft.drawRect(79, 90, 12, 34, ActiveColor);
  tft.drawLine(85, 124, 85, 142, PrimaryColor);
  tftPrint(-1, "R 100k-", 8, 92, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "1 MOm", 14, 110, PrimaryColor, BackgroundColor, 16);

  // Діод 1 (вниз) та Діод 2 (вгору) зустрічно-паралельно
  tft.drawLine(165, 70, 165, 98, PrimaryColor);
  tft.drawTriangle(158, 98, 172, 98, 165, 112, TFT_RED);
  tft.drawLine(158, 112, 172, 112, TFT_RED);
  tft.drawLine(165, 112, 165, 142, PrimaryColor);

  tft.drawLine(200, 70, 200, 98, PrimaryColor);
  tft.drawTriangle(193, 112, 207, 112, 200, 98, TFT_RED);
  tft.drawLine(193, 98, 207, 98, TFT_RED);
  tft.drawLine(200, 112, 200, 142, PrimaryColor);
  tftPrint(-1, "2x 1N4148", 216, 98, TFT_RED, BackgroundColor, 16);

  // Пояснення знизу
  tftPrint(0, "SOLDER DIRECTLY TO ANTENNA JACK!", 160, 168, ActiveColor, BackgroundColor, 16);
  tftPrint(0, "Between center pin & ground (GND)", 160, 188, PrimaryColor, BackgroundColor, 16);

    return;
  }

  tftPrint(0, "СХЕМА ЗАХИСТУ ВХОДУ TEF6686", 160, 2, ActiveColor, BackgroundColor, 16);

  // Сигнальна лінія (Центральна жила -> Вхід радіо)
  tftPrint(-1, "ANT", 6, 62, ActiveColor, BackgroundColor, 16);
  tft.drawLine(36, 70, 250, 70, PrimaryColor);
  tft.drawRect(250, 58, 66, 28, ActiveColor);
  tftPrint(0, "TEF6686", 283, 62, ActiveColor, BackgroundColor, 16);

  // Лінія корпусу (GND)
  tft.drawLine(65, 142, 235, 142, PrimaryColor);
  tft.drawLine(150, 142, 150, 154, PrimaryColor);
  tft.drawLine(138, 154, 162, 154, ActiveColor);
  tft.drawLine(143, 158, 157, 158, ActiveColor);
  tft.drawLine(147, 162, 153, 162, ActiveColor);

  // Резистор 100k - 1M (стікання статики)
  tft.drawLine(85, 70, 85, 90, PrimaryColor);
  tft.drawRect(79, 90, 12, 34, ActiveColor);
  tft.drawLine(85, 124, 85, 142, PrimaryColor);
  tftPrint(-1, "R 100k-", 8, 92, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "1 MOm", 14, 110, PrimaryColor, BackgroundColor, 16);

  // Діод 1 (вниз) та Діод 2 (вгору) зустрічно-паралельно
  tft.drawLine(165, 70, 165, 98, PrimaryColor);
  tft.drawTriangle(158, 98, 172, 98, 165, 112, TFT_RED);
  tft.drawLine(158, 112, 172, 112, TFT_RED);
  tft.drawLine(165, 112, 165, 142, PrimaryColor);

  tft.drawLine(200, 70, 200, 98, PrimaryColor);
  tft.drawTriangle(193, 112, 207, 112, 200, 98, TFT_RED);
  tft.drawLine(193, 98, 207, 98, TFT_RED);
  tft.drawLine(200, 112, 200, 142, PrimaryColor);
  tftPrint(-1, "2x 1N4148", 216, 98, TFT_RED, BackgroundColor, 16);

  // Пояснення знизу
  tftPrint(0, "ПАЯТИ ПРЯМО НА ГНІЗДО АНТЕНИ!", 160, 168, ActiveColor, BackgroundColor, 16);
  tftPrint(0, "Між центром і корпусом (GND)", 160, 188, PrimaryColor, BackgroundColor, 16);
}

void DrawAntennaPage() {
  if (strcmp(myLanguage[language][0], "Nederlands") == 0) {

  tftPrint(0, "ANTENNEMATEN: FM & KORTE GOLF", 160, 2, ActiveColor, BackgroundColor, 16);

  tft.drawRoundRect(4, 21, 312, 82, 5, PrimaryColor);
  tftPrint(-1, "FM-DIPOUL (88-108 MHz, 2 DELEN):", 12, 25, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "Afstand tussen delen: 15 - 20 mm", 12, 44, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Buis 2-4 mm:  deel = 73.5 cm", 12, 63, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Buis 10-16 mm: deel = 70.5 cm", 12, 82, PrimaryColor, BackgroundColor, 16);

  tft.drawRoundRect(4, 107, 312, 62, 5, PrimaryColor);
  tftPrint(-1, "KG-DRAAD + 9:1 BALUN:", 12, 111, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "Dag (15-22 MHz):   12 - 15 m", 12, 130, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Nacht (3-12 MHz): 20 - 25 m", 12, 149, PrimaryColor, BackgroundColor, 16);

  // Авторозрахунок під поточну частоту приймача
  float fMHz = (band == BAND_FM) ? (frequency / 100.0f) : (frequency_AM / 1000.0f);
  char calcBuf[64];
  if (fMHz > 0.1f) {
    float dipM = 142.5f / fMHz;
    float qtrM = 71.25f / fMHz;
    if (band == BAND_FM) {
      snprintf(calcBuf, sizeof(calcBuf), "%.2fMHz: Dip=%.2fm Deel=%.1fcm", fMHz, dipM, qtrM * 100.0f);
    } else {
      snprintf(calcBuf, sizeof(calcBuf), "%.3fMHz: Dip=%.1fm Draad=%.1fm", fMHz, dipM, qtrM);
    }
  } else {
    snprintf(calcBuf, sizeof(calcBuf), "NU: Kies frequentie");
  }
  tft.drawRoundRect(4, 173, 312, 34, 5, ActiveColor);
  tftPrint(0, calcBuf, 160, 182, ActiveColor, BackgroundColor, 16);

    return;
  }
  if (strcmp(myLanguage[language][0], "Українська") != 0) {

  tftPrint(0, "ANTENNA SIZES: FM & SHORTWAVE", 160, 2, ActiveColor, BackgroundColor, 16);

  tft.drawRoundRect(4, 21, 312, 82, 5, PrimaryColor);
  tftPrint(-1, "FM DIPOLE (88-108 MHz, 2 ELEMENTS):", 12, 25, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "Gap between elements: 15 - 20 mm", 12, 44, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "2-4 mm tube:  element = 73.5 cm", 12, 63, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "10-16 mm tube: element = 70.5 cm", 12, 82, PrimaryColor, BackgroundColor, 16);

  tft.drawRoundRect(4, 107, 312, 62, 5, PrimaryColor);
  tftPrint(-1, "SW LONGWIRE + 9:1 BALUN:", 12, 111, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "Day (15-22 MHz):   12 - 15 m", 12, 130, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Night (3-12 MHz): 20 - 25 m", 12, 149, PrimaryColor, BackgroundColor, 16);

  // Авторозрахунок під поточну частоту приймача
  float fMHz = (band == BAND_FM) ? (frequency / 100.0f) : (frequency_AM / 1000.0f);
  char calcBuf[64];
  if (fMHz > 0.1f) {
    float dipM = 142.5f / fMHz;
    float qtrM = 71.25f / fMHz;
    if (band == BAND_FM) {
      snprintf(calcBuf, sizeof(calcBuf), "%.2fMHz: Dip=%.2fm Elem=%.1fcm", fMHz, dipM, qtrM * 100.0f);
    } else {
      snprintf(calcBuf, sizeof(calcBuf), "%.3fMHz: Dip=%.1fm Wire=%.1fm", fMHz, dipM, qtrM);
    }
  } else {
    snprintf(calcBuf, sizeof(calcBuf), "NOW: Select frequency");
  }
  tft.drawRoundRect(4, 173, 312, 34, 5, ActiveColor);
  tftPrint(0, calcBuf, 160, 182, ActiveColor, BackgroundColor, 16);

    return;
  }

  tftPrint(0, "РОЗМІРИ АНТЕН: УКХ ТА КХ", 160, 2, ActiveColor, BackgroundColor, 16);

  tft.drawRoundRect(4, 21, 312, 82, 5, PrimaryColor);
  tftPrint(-1, "УКХ ДИПОЛЬ (88-108 МГц, 2 ВУСА):", 12, 25, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "Зазор між вусами: 15 - 20 мм", 12, 44, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Трубка 2-4 мм:  вус = 73.5 см", 12, 63, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Трубка 10-16 мм: вус = 70.5 см", 12, 82, PrimaryColor, BackgroundColor, 16);

  tft.drawRoundRect(4, 107, 312, 62, 5, PrimaryColor);
  tftPrint(-1, "КХ ПРОМІНЬ + БАЛУН 9:1:", 12, 111, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "День (15-22 МГц): 12 - 15 м", 12, 130, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Ніч (3-12 МГц):   20 - 25 м", 12, 149, PrimaryColor, BackgroundColor, 16);

  // Авторозрахунок під поточну частоту приймача
  float fMHz = (band == BAND_FM) ? (frequency / 100.0f) : (frequency_AM / 1000.0f);
  char calcBuf[64];
  if (fMHz > 0.1f) {
    float dipM = 142.5f / fMHz;
    float qtrM = 71.25f / fMHz;
    if (band == BAND_FM) {
      snprintf(calcBuf, sizeof(calcBuf), "%.2fMHz: Дип=%.2fм Вус=%.1fсм", fMHz, dipM, qtrM * 100.0f);
    } else {
      snprintf(calcBuf, sizeof(calcBuf), "%.3fMHz: Дип=%.1fм Пром=%.1fм", fMHz, dipM, qtrM);
    }
  } else {
    snprintf(calcBuf, sizeof(calcBuf), "ЗАРАЗ: Оберіть частоту");
  }
  tft.drawRoundRect(4, 173, 312, 34, 5, ActiveColor);
  tftPrint(0, calcBuf, 160, 182, ActiveColor, BackgroundColor, 16);
}

void DrawWiringPage() {
  if (strcmp(myLanguage[language][0], "Nederlands") == 0) {

  tftPrint(0, "FM-COAX & KG-DRAAD MONTAGE", 160, 2, ActiveColor, BackgroundColor, 16);

  tft.drawRoundRect(4, 22, 312, 76, 5, PrimaryColor);
  tftPrint(-1, "FM-COAX (AFVOER VAN DIPOUL):", 12, 27, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "Haaks (90 gr.) afvoeren over 50 cm!", 12, 47, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "In de mast: uitvoer onder dipool", 12, 67, PrimaryColor, BackgroundColor, 16);

  tft.drawRoundRect(4, 104, 312, 102, 5, PrimaryColor);
  tftPrint(-1, "KG-DRAAD & L-ANTENNE (20-25 M):", 12, 109, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "Draadas: NOORD - ZUID (of O-W)", 12, 129, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Zijwaarts ontvangst: Europa & Oost", 12, 149, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "L-vorm: isolatoren, open uiteinde", 12, 169, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Hoogte boven grond: min 2.5 - 3 m", 12, 187, PrimaryColor, BackgroundColor, 16);

    return;
  }
  if (strcmp(myLanguage[language][0], "Українська") != 0) {

  tftPrint(0, "FM COAX & SW WIRE INSTALLATION", 160, 2, ActiveColor, BackgroundColor, 16);

  tft.drawRoundRect(4, 22, 312, 76, 5, PrimaryColor);
  tftPrint(-1, "FM COAX (DIPOLE FEEDLINE):", 12, 27, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "Route at strict 90 deg for 50 cm!", 12, 47, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Inside mast: exit below dipole", 12, 67, PrimaryColor, BackgroundColor, 16);

  tft.drawRoundRect(4, 104, 312, 102, 5, PrimaryColor);
  tftPrint(-1, "SW LONGWIRE & L-ANTENNA (20-25 M):", 12, 109, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "Wire axis: NORTH - SOUTH (or E-W)", 12, 129, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Broadside rx: Europe & East", 12, 149, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "L-shape: insulators, open far end", 12, 169, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Height above ground: min 2.5 - 3 m", 12, 187, PrimaryColor, BackgroundColor, 16);

    return;
  }

  tftPrint(0, "МОНТАЖ КАБЕЛЮ УКХ І КХ ПРОМЕНЯ", 160, 2, ActiveColor, BackgroundColor, 16);

  tft.drawRoundRect(4, 22, 312, 76, 5, PrimaryColor);
  tftPrint(-1, "КАБЕЛЬ УКХ (ВІДВІД ВІД ДИПОЛЯ):", 12, 27, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "Відводити строго під 90 град. 50 см!", 12, 47, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Всередині труби: вихід під диполем", 12, 67, PrimaryColor, BackgroundColor, 16);

  tft.drawRoundRect(4, 104, 312, 102, 5, PrimaryColor);
  tftPrint(-1, "КХ ПРОМІНЬ І П-АНТЕНА (20-25 М):", 12, 109, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "Вісь проводу: ПІВНІЧ - ПД (або СХ-ЗХ)", 12, 129, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Прийом боком: на Європу та Схід", 12, 149, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "П-форма: ізолятори, кінець у повітря", 12, 169, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Висота від землі: мінімум 2.5-3 м", 12, 187, PrimaryColor, BackgroundColor, 16);
}


void DrawGuide1_Main() {
  if (strcmp(myLanguage[language][0], "Nederlands") == 0) {

  tftPrint(0, "14. HOE RADIO & MORSE-TELEGRAAF WERKEN", 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
  tftPrint(-1, "FM-golven gaan rechtstreeks op zicht,", 12, 26, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "terwijl KG weerkaatst op de ionosfeer", 12, 46, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "en duizenden kilometers ver reist!", 12, 66, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "1837: Samuel Morse bedacht telegraaf:", 12, 90, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "punt (.) en streep (- = 3 punten).", 12, 110, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Morse breekt door zware ruis heen", 12, 130, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "waar spraak wegvalt. Groeten, 73!", 12, 150, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "HAAL antenne LOS bij ONWEER!", 12, 174, TFT_RED, BackgroundColor, 16);

    return;
  }
  if (strcmp(myLanguage[language][0], "Українська") != 0) {

  tftPrint(0, "14. HOW RADIO & MORSE TELEGRAPH WORK", 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
  tftPrint(-1, "VHF/FM waves travel line-of-sight,", 12, 26, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "while SW bounces off the ionosphere", 12, 46, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "and travels thousands of kilometers!", 12, 66, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "1837: Samuel Morse invented telegraph:", 12, 90, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "dot (.) and dash (- = 3 dots).", 12, 110, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Morse code cuts through heavy noise", 12, 130, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "where voice fails. Best regards, 73!", 12, 150, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "UNPLUG antenna during THUNDERSTORMS!", 12, 174, TFT_RED, BackgroundColor, 16);

    return;
  }

  tftPrint(0, "14. ЯК ПРАЦЮЄ РАДІО ТА ТЕЛЕГРАФ МОРЗЕ", 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
  tftPrint(-1, "Хвилі УКХ/FM йдуть прямо в зоні видимості,", 12, 26, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "а КХ відбиваються від неба (іоносфери)", 12, 46, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "і летять на тисячі кілометрів!", 12, 66, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "1837 р. Семюель Морзе створив телеграф:", 12, 90, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "крапка (.) та тире (- = 3 крапки).", 12, 110, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Морзянка пробиває крізь будь-які шуми,", 12, 130, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "де голос вже не розібрати. Сигнал 73!", 12, 150, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "У ГРОЗУ антену ОБОВ'ЯЗКОВО виймати!", 12, 174, TFT_RED, BackgroundColor, 16);
}

void DrawGuide2_Main1() {
  if (strcmp(myLanguage[language][0], "Nederlands") == 0) {

  tftPrint(0, "15. BEDIENING: FYSIEKE KNOPPEN", 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
  tftPrint(-1, "ENCODER (draai): freq / STOP zoeken", 12, 26, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "ENCODER (kort): afstemstapgrootte", 12, 46, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, tr3("ВАЛКОДЕР (довго 1с): iMS + EQ (у місті", "ENCODER (lang 1s): iMS + EQ (in stad", "ENCODER (long 1s): iMS + EQ (in city"), 12, 66, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "  dempt reflecties; UIT buiten DX)", 12, 86, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "BW (boven): filterbreedte; lang-Mono", 12, 108, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, tr3("MODE (середня): MAN->AUTO->MEM; довго 1с", "MODE (midden): MAN->AUTO->MEM; lang 1s", "MODE (middle): MAN->AUTO->MEM; long 1s"), 12, 130, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, tr3("  відкриває вхід у Меню по PIN (0000)", "  opent Menu PIN-scherm (code 0000)", "  opens Menu PIN screen (code 0000)"), 12, 150, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "BAND (onder): FM/OIRT/LW/MW/SW; 5s-uit", 12, 174, ActiveColor, BackgroundColor, 16);

    return;
  }
  if (strcmp(myLanguage[language][0], "Українська") != 0) {

  tftPrint(0, "15. CONTROLS: PHYSICAL BUTTONS", 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
  tftPrint(-1, "ENCODER (turn): freq / STOP auto seek", 12, 26, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "ENCODER (short): tuning step size", 12, 46, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, tr3("ВАЛКОДЕР (довго 1с): iMS + EQ (у місті", "ENCODER (lang 1s): iMS + EQ (in stad", "ENCODER (long 1s): iMS + EQ (in city"), 12, 66, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "  clears multipath; OFF in rural DX)", 12, 86, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "BW (top): filter width; long-Mono", 12, 108, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, tr3("MODE (середня): MAN->AUTO->MEM; довго 1с", "MODE (midden): MAN->AUTO->MEM; lang 1s", "MODE (middle): MAN->AUTO->MEM; long 1s"), 12, 130, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, tr3("  відкриває вхід у Меню по PIN (0000)", "  opent Menu PIN-scherm (code 0000)", "  opens Menu PIN screen (code 0000)"), 12, 150, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "BAND (bottom): FM/OIRT/LW/MW/SW; 5s-off", 12, 174, ActiveColor, BackgroundColor, 16);

    return;
  }

  tftPrint(0, "15. ОРГАНИ УПРАВЛІННЯ: ФІЗИЧНІ КНОПКИ", 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
  tftPrint(-1, "ВАЛКОДЕР (оберт): частота / СТОП пошуку", 12, 26, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "ВАЛКОДЕР (коротко): крок налаштування", 12, 46, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, tr3("ВАЛКОДЕР (довго 1с): iMS + EQ (у місті", "ENCODER (lang 1s): iMS + EQ (in stad", "ENCODER (long 1s): iMS + EQ (in city"), 12, 66, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "  прибирає хрипи відбиття; за містом ВИМК)", 12, 86, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "BW (верхня): смуга фільтра; довго-Моно", 12, 108, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, tr3("MODE (середня): MAN->AUTO->MEM; довго 1с", "MODE (midden): MAN->AUTO->MEM; lang 1s", "MODE (middle): MAN->AUTO->MEM; long 1s"), 12, 130, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, tr3("  відкриває вхід у Меню по PIN (0000)", "  opent Menu PIN-scherm (code 0000)", "  opens Menu PIN screen (code 0000)"), 12, 150, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "BAND (нижня): FM/УКВ/ДВ/СВ/КВ; 5с-сон", 12, 174, ActiveColor, BackgroundColor, 16);
}

void DrawGuide3_Main2() {
  if (strcmp(myLanguage[language][0], "Nederlands") == 0) {

  tftPrint(0, "16. BEDIENING: ENCODER IN DE GIDS", 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
  tftPrint(-1, "Draai in Gids: bladert vooruit/terug", 12, 26, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "Kort BW: blauwe selectiebalk aan/uit", 12, 46, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, tr3("  у списках частот, Моїх FM, Морзе та іграх", "  in freq-lijsten, Mijn FM, Morse & spel", "  in freq lists, My FM, Morse & games"), 12, 66, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Druk encoder: kiest freq, slaat FM op", 12, 88, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "  in geheugen (+Morse) of speelt geluid", 12, 108, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Lang BW (0.6s) in Mijn FM: WISSEN!", 12, 130, TFT_RED, BackgroundColor, 16);
  tftPrint(-1, "Werkplaats: kies tools & instrumenten", 12, 152, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "PIN-scherm: langs 14 toetsen + GOLF", 12, 174, ActiveColor, BackgroundColor, 16);

    return;
  }
  if (strcmp(myLanguage[language][0], "Українська") != 0) {

  tftPrint(0, "16. CONTROLS: ENCODER IN HANDBOOK", 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
  tftPrint(-1, "Turn in Book: flips pages next/prev", 12, 26, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "Short BW: toggles blue item highlight", 12, 46, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, tr3("  у списках частот, Моїх FM, Морзе та іграх", "  in freq-lijsten, Mijn FM, Morse & spel", "  in freq lists, My FM, Morse & games"), 12, 66, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Press encoder: tunes freq, saves", 12, 88, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "  FM to slot (+Morse) or plays audio", 12, 108, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Long BW (0.6s) in My FM: ERASE mode!", 12, 130, TFT_RED, BackgroundColor, 16);
  tftPrint(-1, "Workshop: select tools & instruments", 12, 152, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "PIN screen: steps 14 keys + WAVE", 12, 174, ActiveColor, BackgroundColor, 16);

    return;
  }

  tftPrint(0, "16. ОРГАНИ УПРАВЛІННЯ: ВАЛКОДЕР У КНИЗІ", 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
  tftPrint(-1, "Оберт у Книзі: гортає сторінки вперед/назад", 12, 26, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "Коротко BW: вмикає синю підсвітку вибору", 12, 46, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, tr3("  у списках частот, Моїх FM, Морзе та іграх", "  in freq-lijsten, Mijn FM, Morse & spel", "  in freq lists, My FM, Morse & games"), 12, 66, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Натиск валкодера: вмикає частоту, зберігає", 12, 88, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "  FM у комірку (+Морзе) або грає звук", 12, 108, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Довго BW (0.6с) у Мої FM: режим СТИРАТИ!", 12, 130, TFT_RED, BackgroundColor, 16);
  tftPrint(-1, "Майстерня: вибір приладів та інструментів", 12, 152, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Екран PIN: обходить усі 14 кнопок + ХВИЛЯ", 12, 174, ActiveColor, BackgroundColor, 16);
}

void DrawGuide4_Audio() {
  if (strcmp(myLanguage[language][0], "Nederlands") == 0) {

  tftPrint(0, "17. BEDIENING: TOUCHSCREEN", 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
  tftPrint(-1, "NOR FLASH: rechtsonder in FM,", 12, 26, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "  SW/MW/LW - Poseidon, VERDER>> (freqs)", 12, 46, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Freq-cijfers: stap | FM/SW: bandwissel", 12, 68, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "MAN/AUTO/MEM: modus | AUTO BW: filters", 12, 90, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Signaalmeter eenheid: dBuV / dBf / dBm", 12, 112, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "RDS/PS/RT vlak (linksonder): full RDS", 12, 134, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "Op PIN-scherm (zonder code): GOLF/AM", 12, 156, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "  (autogeheugen) & GOLF/RF (freq invoer)", 12, 176, PrimaryColor, BackgroundColor, 16);

    return;
  }
  if (strcmp(myLanguage[language][0], "Українська") != 0) {

  tftPrint(0, "17. CONTROLS: TOUCHSCREEN", 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
  tftPrint(-1, "NOR FLASH: bottom-right in FM,", 12, 26, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "  SW/MW/LW - Poseidon, NEXT>> (all freqs)", 12, 46, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Freq digits: step | FM/SW: switch band", 12, 68, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "MAN/AUTO/MEM: mode | AUTO BW: filters", 12, 90, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Signal meter unit: dBuV / dBf / dBm", 12, 112, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "RDS/PS/RT area (bottom-left): full RDS", 12, 134, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "On PIN screen (no password): WAVE/AM", 12, 156, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "  (auto memory) & WAVE/RF (direct freq)", 12, 176, PrimaryColor, BackgroundColor, 16);

    return;
  }

  tftPrint(0, "17. ОРГАНИ УПРАВЛІННЯ: СЕНСОРНИЙ ЕКРАН", 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
  tftPrint(-1, "NOR FLASH: у FM справа внизу,", 12, 26, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "  КВ/СВ/ДВ - Посейдон, ДАЛІ>> (всі частоти)", 12, 46, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Цифри частоти: крок | FM/КВ: зміна діап.", 12, 68, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "MAN/AUTO/MEM: режим | AUTO BW: фільтри", 12, 90, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Шкала сигналу: dBuV / dBf / dBm", 12, 112, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Зона RDS/PS/RT (зліва внизу): повний RDS", 12, 134, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "На екрані PIN (без пароля): ХВИЛЯ/АП", 12, 156, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "  (автопам'ять) та ХВИЛЯ/РЧ (ввід частоти)", 12, 176, PrimaryColor, BackgroundColor, 16);
}

void DrawGuide5_FM() {
  if (strcmp(myLanguage[language][0], "Nederlands") == 0) {

  tftPrint(0, "18. INSTELLINGEN: ALGEMEEN (STAD / DX)", 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
  tftPrint(-1, tr3("Шумодав: у місті Авто; за за містом ВИМК", "Squelch: Auto in stad; UIT buiten DX", "Squelch: Auto in city; OFF in rural DX"), 12, 26, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "  (om zwakke DX-zenders te horen!)", 12, 46, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "FM AGC: 84-92 stad; 92 dBuV buiten DX", 12, 68, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "AM AGC: 100 dBuV (max AM gevoeligheid)", 12, 90, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "SPI-snelheid: 27 MHz (minste storing", 12, 112, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "  van scherm bij zwakke DX-ontvangst!)", 12, 132, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Banden: FM+OIRT & LW+MW+SW | Auto uit", 12, 154, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Model: TOUCH / PORTABLE / STANDARD", 12, 176, PrimaryColor, BackgroundColor, 16);

    return;
  }
  if (strcmp(myLanguage[language][0], "Українська") != 0) {

  tftPrint(0, "18. SETTINGS: MAIN (CITY / RURAL DX)", 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
  tftPrint(-1, tr3("Шумодав: у місті Авто; за за містом ВИМК", "Squelch: Auto in stad; UIT buiten DX", "Squelch: Auto in city; OFF in rural DX"), 12, 26, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "  (to not cut faint distant DX signals!)", 12, 46, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "FM AGC: 84-92 city; 92 dBuV rural DX", 12, 68, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "AM AGC: 100 dBuV (max AM sensitivity)", 12, 90, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "SPI speed: 27 MHz (minimum noise from", 12, 112, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "  LCD during weak rural DX reception!)", 12, 132, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Bands: FM+OIRT & LW+MW+SW | Auto off", 12, 154, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Model: TOUCH / PORTABLE / STANDARD", 12, 176, PrimaryColor, BackgroundColor, 16);

    return;
  }

  tftPrint(0, "18. НАЛАШТУВАННЯ: ОСНОВНІ (МІСТО / ЗА МІСТОМ)", 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
  tftPrint(-1, tr3("Шумодав: у місті Авто; за за містом ВИМК", "Squelch: Auto in stad; UIT buiten DX", "Squelch: Auto in city; OFF in rural DX"), 12, 26, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "  (щоб не різати тихі далекі DX-станції!)", 12, 46, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "FM AGC: у місті 84-92; за містом 92 dBuV", 12, 68, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "AM AGC: 100 dBuV (макс. чутливість АМ)", 12, 90, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Швидкість SPI: 27 MHz (мінімум завад від", 12, 112, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "  екрана при слабкому прийомі за містом!)", 12, 132, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Діапазони: FM+УКВ і ДВ+СВ+КВ | Автовимк", 12, 154, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Модель: СЕНСОРНИЙ / ПОРТАТ. / СТАНДАРТ", 12, 176, PrimaryColor, BackgroundColor, 16);
}

void DrawGuide6_AM() {
  if (strcmp(myLanguage[language][0], "Nederlands") == 0) {

  tftPrint(0, "19. INSTELLINGEN: GELUID & NIEUWE ITEMS", 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
  tftPrint(-1, "Volume: 0dB | Deemphasis: 50us (Europa)", 12, 26, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, tr3("Поріг стерео: місто 20; за ЗА МІСТОМ 40 dBuV", "Stereo-drempel: 20 stad; 40 dBuV buiten", "Stereo thr: 20 city; 40 dBuV rural DX"), 12, 46, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "  (zwakke zenders in mono ruisvrij!)", 12, 66, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, tr3("Відсікання ВЧ: місто 20; за ЗА МІСТОМ 40 dBuV", "HighCut-drempel: 20 stad; 40 dBuV buiten", "HighCut thr: 20 city; 40 dBuV rural DX"), 12, 88, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "8. NOR FLASH: opent deze gids vanuit menu", 12, 110, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "9. RESERVE: vrije plek voor extra tools", 12, 132, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "10. ENCODER: MECH DIR GEV:2 (standaard)", 12, 152, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "  Bij slijtage/sprongen: zet GEV:1 of 3", 12, 174, ActiveColor, BackgroundColor, 16);

    return;
  }
  if (strcmp(myLanguage[language][0], "Українська") != 0) {

  tftPrint(0, "19. SETTINGS: AUDIO & NEW ITEMS", 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
  tftPrint(-1, "Volume: 0dB | Deemphasis: 50us (Europe)", 12, 26, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, tr3("Поріг стерео: місто 20; за ЗА МІСТОМ 40 dBuV", "Stereo-drempel: 20 stad; 40 dBuV buiten", "Stereo thr: 20 city; 40 dBuV rural DX"), 12, 46, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "  (weak stations in mono stay hiss-free!)", 12, 66, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, tr3("Відсікання ВЧ: місто 20; за ЗА МІСТОМ 40 dBuV", "HighCut-drempel: 20 stad; 40 dBuV buiten", "HighCut thr: 20 city; 40 dBuV rural DX"), 12, 88, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "8. NOR FLASH: opens this guide from menu", 12, 110, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "9. SPARE: free slot for custom tools", 12, 132, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "10. ENCODER: MECH DIR SENS:2 (default)", 12, 152, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "  If worn or skipping: set SENS:1 or 3", 12, 174, ActiveColor, BackgroundColor, 16);

    return;
  }

  tftPrint(0, "19. НАЛАШТУВАННЯ: АУДІО ТА НОВІ ПУНКТИ", 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
  tftPrint(-1, "Гучність: 0dB | Деемфаза: 50us (Україна)", 12, 26, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, tr3("Поріг стерео: місто 20; за ЗА МІСТОМ 40 dBuV", "Stereo-drempel: 20 stad; 40 dBuV buiten", "Stereo thr: 20 city; 40 dBuV rural DX"), 12, 46, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "  (слабкі станції в моно не шиплять!)", 12, 66, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, tr3("Відсікання ВЧ: місто 20; за ЗА МІСТОМ 40 dBuV", "HighCut-drempel: 20 stad; 40 dBuV buiten", "HighCut thr: 20 city; 40 dBuV rural DX"), 12, 88, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "8. NOR FLASH: відкриває цей розділ з меню", 12, 110, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "9. РЕЗЕРВНА: вільний слот для функцій", 12, 132, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "10. ВАЛКОДЕР: МЕХ ПРЯМ ЧУТ:2 (стандарт)", 12, 152, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "  Якщо зношений/пропускає: ставте ЧУТ:1", 12, 174, ActiveColor, BackgroundColor, 16);
}

void DrawGuide7_DX() {
  if (strcmp(myLanguage[language][0], "Nederlands") == 0) {

  tftPrint(0, "20. INSTELLINGEN: FM (STAD / BUITEN DX)", 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
  tftPrint(-1, "Offset: 0 | Niveau: 0 | Stap: 100 kHz", 12, 26, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Laag signaalgrens: -15 dBuV", 12, 48, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Softmute FM: UIT!", 12, 70, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "  Dempt zwakke verre DX-zenders niet", 12, 90, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Ruisfilter (NB): AAN stad; UIT buiten", 12, 112, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "FMSI (stereo-verbreding): UIT (minder ruis)", 12, 134, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Zoekgevoeligheid: 10 stad; buiten DX", 12, 156, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "  zet 20-25 (vangt zwakste zenders)", 12, 176, PrimaryColor, BackgroundColor, 16);

    return;
  }
  if (strcmp(myLanguage[language][0], "Українська") != 0) {

  tftPrint(0, "20. SETTINGS: FM (CITY / RURAL DX)", 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
  tftPrint(-1, "Offset: 0 | Level: 0 | Step: 100 kHz", 12, 26, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Low level threshold: -15 dBuV", 12, 48, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Softmute FM: OFF!", 12, 70, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "  Does not mute faint distant DX outside", 12, 90, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Noise blanker (NB): ON city; OFF rural", 12, 112, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "FMSI (stereo expand): OFF (less noise)", 12, 134, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Scan sensitivity: 10 city; rural DX", 12, 156, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "  set 20-25 (catches weakest stations)", 12, 176, PrimaryColor, BackgroundColor, 16);

    return;
  }

  tftPrint(0, "20. НАЛАШТУВАННЯ: FM (МІСТО / ЗА МІСТОМ)", 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
  tftPrint(-1, "Зміщення: 0 | Рівень: 0 | Крок: 100 kHz", 12, 26, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Поріг низького рівня: -15 dBuV", 12, 48, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Приглушення FM (Softmute): ВИМКН.!", 12, 70, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "  За містом не душить тихий дальній DX", 12, 90, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Подавлення шуму (NB): місто Ув; ЗА МІСТОМ Вимк", 12, 112, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "FMSI (розшир. стерео): Вимкн. (менше шуму)", 12, 134, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Чутливість сканування: місто 10; за містом", 12, 156, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "  ставте 20-25 (ловить найслабші станції)", 12, 176, PrimaryColor, BackgroundColor, 16);
}

void DrawGuide8_AutoMem() {
  if (strcmp(myLanguage[language][0], "Nederlands") == 0) {

  tftPrint(0, tr3("21. НАЛАШТУВАННЯ: AM (КВ / СВ / ДВ)", "21. INSTELLINGEN: AM (KG / MG / LG)", "21. SETTINGS: AM (SW / MW / LW)"), 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
  tftPrint(-1, "AM-antenneversterking: ALTIJD 0 dB!", 12, 26, TFT_RED, BackgroundColor, 16);
  tftPrint(-1, "  Dit is een verzwakker: 36 dB doodt", 12, 46, TFT_RED, BackgroundColor, 16);
  tftPrint(-1, "  zwakke signalen buiten 63 keer!", 12, 66, TFT_RED, BackgroundColor, 16);
  tftPrint(-1, "AM zoekgevoeligheid: 20 (i.p.v. 4)", 12, 88, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "Softmute AM: UIT (voor DX)", 12, 110, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "AM ruisfilter (NB): AAN stad; BUITEN", 12, 132, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "  UIT | CoChannel: 100% / Drempel: 3", 12, 152, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "MG-stap: 9 kHz (Europa) / 10 kHz (VS)", 12, 174, PrimaryColor, BackgroundColor, 16);

    return;
  }
  if (strcmp(myLanguage[language][0], "Українська") != 0) {

  tftPrint(0, tr3("21. НАЛАШТУВАННЯ: AM (КВ / СВ / ДВ)", "21. INSTELLINGEN: AM (KG / MG / LG)", "21. SETTINGS: AM (SW / MW / LW)"), 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
  tftPrint(-1, "AM Antenna gain: ALWAYS 0 dB!", 12, 26, TFT_RED, BackgroundColor, 16);
  tftPrint(-1, "  It is an attenuator: 36 dB kills", 12, 46, TFT_RED, BackgroundColor, 16);
  tftPrint(-1, "  weak rural signals by 63 times!", 12, 66, TFT_RED, BackgroundColor, 16);
  tftPrint(-1, "AM Scan sensitivity: 20 (instead of 4)", 12, 88, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "Softmute AM: OFF (for DX)", 12, 110, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "AM Noise blanker (NB): ON city; RURAL", 12, 132, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "  OFF | CoChannel: 100% / Threshold: 3", 12, 152, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "MW step: 9 kHz (Europe) / 10 kHz (USA)", 12, 174, PrimaryColor, BackgroundColor, 16);

    return;
  }

  tftPrint(0, tr3("21. НАЛАШТУВАННЯ: AM (КВ / СВ / ДВ)", "21. INSTELLINGEN: AM (KG / MG / LG)", "21. SETTINGS: AM (SW / MW / LW)"), 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
  tftPrint(-1, "Підсилення АМ-антени: ЗАВЖДИ 0 dB!", 12, 26, TFT_RED, BackgroundColor, 16);
  tftPrint(-1, "  Це ослаблювач (атенюатор): 36 dB вбиває", 12, 46, TFT_RED, BackgroundColor, 16);
  tftPrint(-1, "  слабкий сигнал за містом у 63 рази!", 12, 66, TFT_RED, BackgroundColor, 16);
  tftPrint(-1, "Чутливість сканування АМ: 20 (замість 4)", 12, 88, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "Приглушення АМ (Softmute): ВИМКН. (для DX)", 12, 110, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Подавлення шуму АМ (NB): місто Ув; ЗА МІСТОМ", 12, 132, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "  Вимкн. | CoChannel: 100% / Поріг: 3", 12, 152, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Крок MW: 9 kHz (Європа) / 10 kHz (США)", 12, 174, PrimaryColor, BackgroundColor, 16);
}

void DrawGuide9_MyFM() {
  if (strcmp(myLanguage[language][0], "Nederlands") == 0) {

  tftPrint(0, "22. INSTELLINGEN: RDS & SCHERM", 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
  tftPrint(-1, "Gebruik AF (Alt Freq): UIT (verplicht!)", 12, 26, TFT_RED, BackgroundColor, 16);
  tftPrint(-1, "  Anders springt de radio van de DX-golf", 12, 46, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "RDS-fouten: Laag stad; HOOG buiten DX", 12, 68, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "  (leest zwakke RDS-tekst buiten)", 12, 88, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "RDS Regio: Europa | RT-buffer: AAN", 12, 110, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Lange PS: AAN | Sorteer AF: AAN", 12, 132, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Scherm: Thema (14 kleuren), Freq-font,", 12, 154, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "  Modulatie (AAN), Klok & Batterij (%)", 12, 174, PrimaryColor, BackgroundColor, 16);

    return;
  }
  if (strcmp(myLanguage[language][0], "Українська") != 0) {

  tftPrint(0, "22. SETTINGS: RDS & DISPLAY", 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
  tftPrint(-1, "Use AF (Alt Freq): OFF (essential!)", 12, 26, TFT_RED, BackgroundColor, 16);
  tftPrint(-1, "  Otherwise radio jumps off DX frequency", 12, 46, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "RDS errors: Low city; HIGH rural DX", 12, 68, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "  (allows decoding weak RDS outside)", 12, 88, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "RDS Region: Europe | RT buffer: ON", 12, 110, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Long PS: ON | Sort AF: ON", 12, 132, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Display: Theme (14 colors), Freq font,", 12, 154, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "  Modulation (ON), Clock & Battery (%)", 12, 174, PrimaryColor, BackgroundColor, 16);

    return;
  }

  tftPrint(0, "22. НАЛАШТУВАННЯ: RDS ТА ДИСПЛЕЙ", 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
  tftPrint(-1, "Використовувати AF: ВИМКН. (обов'язково!)", 12, 26, TFT_RED, BackgroundColor, 16);
  tftPrint(-1, "  Інакше приймач сам стрибатиме з частоти", 12, 46, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Помилки RDS: місто Малий; ЗА МІСТОМ Великий", 12, 68, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "  (за містом дозволяє читати слабкий RDS)", 12, 88, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Регіон RDS: Європа | RT буфер: Ув.", 12, 110, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Довгий PS: Ув. | Сортування AF: Ув.", 12, 132, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Дисплей: Тема (14 кольорів), Шрифт частоти,", 12, 154, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "  Модуляція (Ув), Годинник та Батарея (%)", 12, 174, PrimaryColor, BackgroundColor, 16);
}

void DrawGuide10_RDS() {
  if (strcmp(myLanguage[language][0], "Nederlands") == 0) {

  tftPrint(0, "23. INSTELLINGEN: DX-SCAN & AUTOGEHEUGEN", 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
  tftPrint(-1, "DX-MODUS: scant band continu met pauze", 12, 26, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "  Wachttijd: 5 s | Geheugenkanalen: UIT", 12, 46, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "  DX Autologger (flash-logboek): AAN", 12, 66, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "AUTOGEHEUGEN (GOLF/AM): vult kanalen", 12, 90, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "  Gevoeligheid: 10 stad; zet 20 buiten", 12, 110, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "  Kanalen: 2 - 40 (kanaal 1 beschermd)", 12, 130, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "  Alleen met RDS: UIT (BUITEN DX heeft", 12, 152, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "  veel verre zenders zonder RDS!)", 12, 174, PrimaryColor, BackgroundColor, 16);

    return;
  }
  if (strcmp(myLanguage[language][0], "Українська") != 0) {

  tftPrint(0, "23. SETTINGS: DX SCANNER & AUTO MEMORY", 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
  tftPrint(-1, "DX MODE: scans band continuously w/ pause", 12, 26, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "  Wait time: 5 s | Memory channels: OFF", 12, 46, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "  DX Autologger (flash log): ON", 12, 66, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "AUTO MEMORY (WAVE/AM): fills presets", 12, 90, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "  Sensitivity: 10 city; set 20 rural DX", 12, 110, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "  Channels: 2 - 40 (slot 1 is protected)", 12, 130, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "  Only with RDS: OFF (RURAL DX has many", 12, 152, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "  distant stations audible without RDS!)", 12, 174, PrimaryColor, BackgroundColor, 16);

    return;
  }

  tftPrint(0, "23. НАЛАШТУВАННЯ: DX-СКАНЕР І АВТОПАМ'ЯТЬ", 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
  tftPrint(-1, "DX-РЕЖИМ: сканує ефір по колу з паузою", 12, 26, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "  Час очік.: 5 с | Канали пам'яті: Вимкн.", 12, 46, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "  Автореєстратор DX (журнал на флеш): Ув.", 12, 66, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "АВТОПАМ'ЯТЬ (ХВИЛЯ/АП): заповнює комірки", 12, 90, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "  Чутливість: місто 10; за містом ставте 20", 12, 110, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "  Канали: 2 - 40 (1-ша комірка захищена)", 12, 130, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "  Тільки з RDS: Вимкн. (ЗА МІСТОМ багато", 12, 152, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "  далеких станцій чути без RDS!)", 12, 174, PrimaryColor, BackgroundColor, 16);
}

void DrawGuide11_Buttons() {
  if (strcmp(myLanguage[language][0], "Nederlands") == 0) {

  tftPrint(0, "24. MIJN FM-ZENDERS (TOT 96 NVS-SLOTS)", 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
  tftPrint(-1, "Breidt zelf uit (tot 8 pag. x 12 slots)", 12, 26, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "Pagina's groeien mee bij opslaan", 12, 46, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "in NVS-geheugen (blijft na uitschakelen).", 12, 66, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Opslaan: in FM tik '+ Leeg' -", 12, 90, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "  venster verschijnt met Morse-geluid!", 12, 110, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Luisteren: tik op een opgeslagen slot", 12, 132, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Wissen: tik 'WISSEN' (of 0.6s BW)", 12, 154, TFT_RED, BackgroundColor, 16);
  tftPrint(-1, "  en kies het gemarkeerde kanaal!", 12, 174, PrimaryColor, BackgroundColor, 16);

    return;
  }
  if (strcmp(myLanguage[language][0], "Українська") != 0) {

  tftPrint(0, "24. MY FM STATIONS (UP TO 96 NVS SLOTS)", 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
  tftPrint(-1, "Auto-expanding (up to 8 pages x 12 slots)", 12, 26, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "Pages grow automatically as you save", 12, 46, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "stored in NVS (kept after power off).", 12, 66, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Save: in FM tap '+ Empty' -", 12, 90, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "  popup appears with Morse code audio!", 12, 110, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Tune: tap any saved frequency slot", 12, 132, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Erase: tap 'CLEAR' (or hold BW 0.6s)", 12, 154, TFT_RED, BackgroundColor, 16);
  tftPrint(-1, "  and select the highlighted slot!", 12, 174, PrimaryColor, BackgroundColor, 16);

    return;
  }

  tftPrint(0, "24. МОЇ FM СТАНЦІЇ (ДО 96 КОМІРОК NVS)", 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
  tftPrint(-1, "Саморозширювана (до 8 стор. по 12 комірок)", 12, 26, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "Всі 8 стор. видно не одразу: ростуть самі", 12, 46, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "по мірі заповнення (NVS, не стираються).", 12, 66, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Запис: в FM натисніть '+ Порожньо' -", 12, 90, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "  з'явиться вікно та озвучка кодом Морзе!", 12, 110, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Ввімкнути: натисніть на збережену частоту", 12, 132, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Стерти: натисніть 'ОЧИСТ.' (або 0.6с BW)", 12, 154, TFT_RED, BackgroundColor, 16);
  tftPrint(-1, "  та виберіть підсвічену комірку!", 12, 174, PrimaryColor, BackgroundColor, 16);
}

void DrawGuide12_Touch() {
  if (strcmp(myLanguage[language][0], "Nederlands") == 0) {
    tftPrint(0, "25. PROFIELEN: STAD VS BUITEN DX", 160, 2, ActiveColor, BackgroundColor, 16);
    tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
    tftPrint(-1, "STAD (dichtbij masten, sterke storing):", 12, 26, ActiveColor, BackgroundColor, 16);
    tftPrint(-1, "  Squelch: Auto | iMS+EQ: AAN | Zoek: 10", 12, 46, PrimaryColor, BackgroundColor, 16);
    tftPrint(-1, "  FM AGC: 84-92 | Stereo/HiCut: 20 dBuV", 12, 66, PrimaryColor, BackgroundColor, 16);
    tftPrint(-1, "  RDS-fouten: Laag | Filter: AUTO BW", 12, 86, PrimaryColor, BackgroundColor, 16);
    tftPrint(-1, "BUITEN DE STAD (zwakke DX-signalen):", 12, 112, TFT_RED, BackgroundColor, 16);
    tftPrint(-1, "  Squelch: UIT | iMS+EQ: UIT | Zoek: 20", 12, 132, PrimaryColor, BackgroundColor, 16);
    tftPrint(-1, "  FM AGC: 92 | AM Gain: 0dB | SPI: 27MHz", 12, 152, PrimaryColor, BackgroundColor, 16);
    tftPrint(-1, "  Softmute: UIT | Stereo/HiCut: 40 | RDS: Hoog", 12, 174, PrimaryColor, BackgroundColor, 16);
    return;
  }
  if (strcmp(myLanguage[language][0], "Українська") != 0) {
    tftPrint(0, "25. PROFILES: CITY VS RURAL DX", 160, 2, ActiveColor, BackgroundColor, 16);
    tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
    tftPrint(-1, "CITY (near towers, strong interference):", 12, 26, ActiveColor, BackgroundColor, 16);
    tftPrint(-1, "  Squelch: Auto | iMS+EQ: ON | Scan: 10", 12, 46, PrimaryColor, BackgroundColor, 16);
    tftPrint(-1, "  FM AGC: 84-92 | Stereo/HiCut thr: 20", 12, 66, PrimaryColor, BackgroundColor, 16);
    tftPrint(-1, "  RDS errors: Low | Filter: AUTO BW", 12, 86, PrimaryColor, BackgroundColor, 16);
    tftPrint(-1, "RURAL / OUT OF TOWN (weak DX signals):", 12, 112, TFT_RED, BackgroundColor, 16);
    tftPrint(-1, "  Squelch: OFF | iMS+EQ: OFF | Scan: 20", 12, 132, PrimaryColor, BackgroundColor, 16);
    tftPrint(-1, "  FM AGC: 92 | AM Gain: 0dB | SPI: 27MHz", 12, 152, PrimaryColor, BackgroundColor, 16);
    tftPrint(-1, "  Softmute: OFF | Stereo/HiCut: 40 | RDS: Hi", 12, 174, PrimaryColor, BackgroundColor, 16);
    return;
  }
  tftPrint(0, "25. ШПАРГАЛКА ПРОФІЛІВ: МІСТО VS ЗА МІСТОМ", 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
  tftPrint(-1, "У МІСТІ (поруч із вишками, багато завад):", 12, 26, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "  Шумодав: Авто | iMS+EQ: Ув. | Скан: 10", 12, 46, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "  FM AGC: 84-92 | Пороги Стерео/ВЧ: 20", 12, 66, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "  Помилки RDS: Малий | Смуга: AUTO BW", 12, 86, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "ЗА МІСТОМ (дальній DX-прийом):", 12, 112, TFT_RED, BackgroundColor, 16);
  tftPrint(-1, "  Шумодав: ВИМК | iMS+EQ: ВИМК | Скан: 20", 12, 132, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "  FM AGC: 92 | AM Gain: 0dB | SPI: 27MHz", 12, 152, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "  Softmute: ВИМК | Стерео/ВЧ: 40 | RDS: Вел", 12, 174, PrimaryColor, BackgroundColor, 16);
}

void DrawGuide13_Contents() {
  if (strcmp(myLanguage[language][0], "Nederlands") == 0) {

  tftPrint(0, "26. FreeRTOS NOR Flash INHOUD", 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
  tftPrint(-1, "1: Ingangs- & bliksembeveiliging", 12, 26, TFT_RED, BackgroundColor, 16);
  tftPrint(-1, "2-10: FM, KG, MG, LG & CB frequenties", 12, 48, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "11-13: Beveiligingsschema & calculator", 12, 70, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "14-17: Golf-fysica, Morse & Bediening", 12, 92, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "18-25: Alle instellingen (Stad / DX)", 12, 114, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "26-29: Inhoud, Auteur & Kalender", 12, 136, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "30+: Mijn FM (96) + Radar + Tafels", 12, 158, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Werkplaats: tools, FM-Radar, Kalender", 12, 180, ActiveColor, BackgroundColor, 16);

    return;
  }
  if (strcmp(myLanguage[language][0], "Українська") != 0) {

  tftPrint(0, "26. FreeRTOS NOR Flash CONTENTS", 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
  tftPrint(-1, "1: Input & antenna lightning protection", 12, 26, TFT_RED, BackgroundColor, 16);
  tftPrint(-1, "2-10: FM, SW, MW, LW & CB frequencies", 12, 48, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "11-13: Protection circuit & calculator", 12, 70, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "14-17: Wave physics, Morse & Controls", 12, 92, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "18-25: All settings (City / RURAL DX)", 12, 114, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "26-29: Contents, Author & Calendar", 12, 136, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "30+: My FM (96) + Radar + Times Table", 12, 158, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Workshop: tools, FM-Radar, Calendar", 12, 180, ActiveColor, BackgroundColor, 16);

    return;
  }

  tftPrint(0, "26. ЗМІСТ FreeRTOS NOR Flash", 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
  tftPrint(-1, "1: Захист входу та антени (гроза)", 12, 26, TFT_RED, BackgroundColor, 16);
  tftPrint(-1, "2-10: Частоти FM, КВ, СВ, ДВ, Сі-Бі", 12, 48, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "11-13: Схема захисту та калькулятор", 12, 70, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "14-17: Фізика хвиль, Морзе та Кнопки", 12, 92, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "18-25: Всі налаштування (Місто / ЗА МІСТОМ)", 12, 114, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "26-29: Зміст, Від автора та Календар", 12, 136, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "30+: Мої FM (96) + Радар + Множення", 12, 158, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Майстерня: прилади, FM-Радар, Календар", 12, 180, ActiveColor, BackgroundColor, 16);
}

void DrawGuide14_Author1() {
  if (strcmp(myLanguage[language][0], "Nederlands") == 0) {

  tftPrint(0, "27. TOEVOEGINGEN & VAN AUTEUR (DL.1)", 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
    tftPrint(-1, "Dank van SkyWave-DX aan kernauteur", 12, 26, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "PE5PVB / TEF6686 en Google AI", 12, 46, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "(LLM developed by Google) voor code!", 12, 66, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Deze mod is gemaakt voor wie nog", 12, 92, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "radio leert kennen - als handboek", 12, 112, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "voor de gebruiker. Alles onthouden", 12, 132, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "is onmogelijk, dus deze gids staat", 12, 152, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "altijd klaar in het geheugen!", 12, 178, ActiveColor, BackgroundColor, 16);


    return;
  }
  if (strcmp(myLanguage[language][0], "Українська") != 0) {

  tftPrint(0, "27. ADDITIONS & FROM AUTHOR (PT.1)", 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
    tftPrint(-1, "Thanks from SkyWave-DX to core author", 12, 26, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "PE5PVB / TEF6686 and Google AI", 12, 46, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "(LLM developed by Google) for code!", 12, 66, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "This mod was made for someone who", 12, 92, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "is still learning radio - as a guide,", 12, 112, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "as a user. Remembering everything", 12, 132, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "is impossible, so this handbook is", 12, 152, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "always handy right inside the radio!", 12, 178, ActiveColor, BackgroundColor, 16);


    return;
  }

  tftPrint(0, "27. ДОПОВНЕННЯ ТА ВІД АВТОРА (Ч.1)", 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
    tftPrint(-1, "Подяка від SkyWave-DX автору ядра", 12, 26, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "PE5PVB / TEF6686 та Google AI", 12, 46, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "(LLM developed by Google) за код!", 12, 66, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Мод робився для людини, яка ще", 12, 92, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "мало знає радіо - для навчання", 12, 112, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "як користувач. Адже все пам'ятати", 12, 132, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "неможливо, тож цей довідник завжди", 12, 152, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "під рукою прямо в пам'яті приймача!", 12, 178, ActiveColor, BackgroundColor, 16);

}

void DrawGuide15_Author2() {
  if (strcmp(myLanguage[language][0], "Nederlands") == 0) {

  tftPrint(0, "28. VAN DE AUTEUR (ABC DX EDITION)", 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
  tftPrint(-1, "Sommige menu-items en gidspagina's", 12, 26, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "zijn vertaald voor UA / NL / EN.", 12, 46, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Fouten gebeuren - excuses vooraf,", 12, 68, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "vooral als je iets nieuws bouwt!", 12, 88, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Schrijf feedback - ik pas het aan.", 12, 108, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Flash-reserve: ~250 KB vrije ruimte,", 12, 132, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "genoeg plaats voor nieuwe functies!", 12, 152, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "Veel luisterplezier en verre DX! 73!", 12, 178, TFT_RED, BackgroundColor, 16);

    return;
  }
  if (strcmp(myLanguage[language][0], "Українська") != 0) {

  tftPrint(0, "28. FROM THE AUTHOR (ABC DX EDITION)", 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
  tftPrint(-1, "Some menu items and handbook pages", 12, 26, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "are translated for UA / NL / EN.", 12, 46, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Mistakes happen - sorry in advance,", 12, 68, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "especially when building new things!", 12, 88, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Write feedback - I will fix when free.", 12, 108, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Flash reserve: ~250 KB free space,", 12, 132, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "plenty of room for future updates!", 12, 152, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "Enjoy the bands and distant DX! 73!", 12, 178, TFT_RED, BackgroundColor, 16);

    return;
  }

  tftPrint(0, "28. ВІД АВТОРА (ABC DX EDITION)", 160, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(4, 22, 312, 184, 5, PrimaryColor);
  tftPrint(-1, "Деякі пункти меню та сторінки довідника", 12, 26, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "при зміні мови поки без перекладу.", 12, 46, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Є помилки - вибачайте: вони бувають,", 12, 68, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "особливо у тих, хто щось робить!", 12, 88, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Пишіть - поправлю, як буде час.", 12, 108, PrimaryColor, BackgroundColor, 16);
  tftPrint(-1, "Запас пам'яті: ще ~380 стор. тексту,", 12, 132, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "а без Wi-Fi влізе до ~1000 сторінок!", 12, 152, ActiveColor, BackgroundColor, 16);
  tftPrint(-1, "Гарного ефіру та далеких DX! 73!", 12, 178, TFT_RED, BackgroundColor, 16);
}
// === ГРА "МОРСЬКИЙ БІЙ 10x10" (ДВА ПОВНОЕКРАННІ ВІКНА) ===
uint8_t sbMy[10][10] = {0};
uint8_t sbEn[10][10] = {0};
bool sbInit = false;
uint8_t sbState = 0;       // 0=гра, 1=перемога, 2=програш
uint8_t sbMsg = 0;         // 0=Ваш хід, 1=Підбив!, 2=Потопив!, 3=Мимо
uint8_t sbView = 1;
uint8_t sbCurR = 4, sbCurC = 4;

void sbPlaceFleet(uint8_t grid[10][10]) {
  for (uint8_t r = 0; r < 10; r++)
    for (uint8_t c = 0; c < 10; c++) grid[r][c] = 0;
  const uint8_t ships[9] = {3, 2, 2, 2, 1, 1, 1, 1, 1};
  for (uint8_t s = 0; s < 9; s++) {
    uint8_t len = ships[s];
    for (uint16_t att = 0; att < 400; att++) {
      bool horiz = random(0, 2);
      uint8_t r0 = random(0, horiz ? 10 : (11 - len));
      uint8_t c0 = random(0, horiz ? (11 - len) : 10);
      bool ok = true;
      for (uint8_t k = 0; k < len; k++) {
        uint8_t rr = r0 + (horiz ? 0 : k);
        uint8_t cc = c0 + (horiz ? k : 0);
        for (int8_t dr = -1; dr <= 1; dr++) {
          for (int8_t dc = -1; dc <= 1; dc++) {
            int8_t nr = rr + dr, nc = cc + dc;
            if (nr >= 0 && nr < 10 && nc >= 0 && nc < 10 && grid[nr][nc] != 0) ok = false;
          }
        }
      }
      if (ok) {
        for (uint8_t k = 0; k < len; k++)
          grid[r0 + (horiz ? 0 : k)][c0 + (horiz ? k : 0)] = 1;
        break;
      }
    }
  }
}

bool sbShipSunk(uint8_t grid[10][10], uint8_t r, uint8_t c) {
  bool vis[10][10] = {false};
  uint8_t qr[100], qc[100], head = 0, tail = 0;
  qr[tail] = r; qc[tail] = c; tail++;
  vis[r][c] = true;
  while (head < tail) {
    uint8_t cr = qr[head], cc = qc[head]; head++;
    if (grid[cr][cc] == 1) return false;
    const int8_t dr[4] = {-1, 1, 0, 0};
    const int8_t dc[4] = {0, 0, -1, 1};
    for (uint8_t d = 0; d < 4; d++) {
      int8_t nr = cr + dr[d], nc = cc + dc[d];
      if (nr >= 0 && nr < 10 && nc >= 0 && nc < 10 && !vis[nr][nc] && (grid[nr][nc] == 1 || grid[nr][nc] == 3)) {
        vis[nr][nc] = true;
        qr[tail] = nr; qc[tail] = nc; tail++;
      }
    }
  }
  for (uint8_t i = 0; i < tail; i++) {
    for (int8_t dr = -1; dr <= 1; dr++) {
      for (int8_t dc = -1; dc <= 1; dc++) {
        int8_t nr = qr[i] + dr, nc = qc[i] + dc;
        if (nr >= 0 && nr < 10 && nc >= 0 && nc < 10 && grid[nr][nc] == 0) grid[nr][nc] = 2;
      }
    }
  }
  return true;
}

bool sbAllSunk(uint8_t grid[10][10]) {
  for (uint8_t r = 0; r < 10; r++)
    for (uint8_t c = 0; c < 10; c++)
      if (grid[r][c] == 1) return false;
  return true;
}

void sbNewGame() {
  randomSeed(millis() + analogRead(0));
  sbPlaceFleet(sbMy);
  sbPlaceFleet(sbEn);
  sbState = 0;
  sbMsg = 0;
  sbView = 1;
  sbInit = true;
}

void sbBotTurn() {
  while (sbState == 0) {
    int8_t tr = -1, tc = -1;
    for (uint8_t r = 0; r < 10 && tr == -1; r++) {
      for (uint8_t c = 0; c < 10 && tr == -1; c++) {
        if (sbMy[r][c] == 3) {
          const int8_t dr[4] = {-1, 1, 0, 0};
          const int8_t dc[4] = {0, 0, -1, 1};
          for (uint8_t d = 0; d < 4; d++) {
            int8_t nr = r + dr[d], nc = c + dc[d];
            if (nr >= 0 && nr < 10 && nc >= 0 && nc < 10 && (sbMy[nr][nc] == 0 || sbMy[nr][nc] == 1)) {
              tr = nr; tc = nc; break;
            }
          }
        }
      }
    }
    if (tr == -1) {
      uint8_t candR[100], candC[100], cnt = 0;
      for (uint8_t r = 0; r < 10; r++)
        for (uint8_t c = 0; c < 10; c++)
          if (sbMy[r][c] == 0 || sbMy[r][c] == 1) { candR[cnt] = r; candC[cnt] = c; cnt++; }
      if (cnt == 0) break;
      uint8_t pick = random(0, cnt);
      tr = candR[pick]; tc = candC[pick];
    }
    if (sbMy[tr][tc] == 1) {
      sbMy[tr][tc] = 3;
      sbShipSunk(sbMy, tr, tc);
      if (sbAllSunk(sbMy)) { sbState = 2; break; }
    } else {
      sbMy[tr][tc] = 2;
      break;
    }
  }
}

void PlaySeaSound(uint8_t type);
void DrawSnowflake(int16_t x, int16_t y, uint16_t col) {
  tft.drawPixel(x, y, col);
  tft.drawFastHLine(x - 3, y, 7, col);
  tft.drawFastVLine(x, y - 3, 7, col);
  tft.drawLine(x - 2, y - 2, x + 2, y + 2, col);
  tft.drawLine(x - 2, y + 2, x + 2, y - 2, col);
}

void DrawFireworkBurst(int16_t cx, int16_t cy, uint8_t r, uint16_t col) {
  for (int8_t dx = -1; dx <= 1; dx++) {
    for (int8_t dy = -1; dy <= 1; dy++) {
      if (dx == 0 && dy == 0) continue;
      tft.drawLine(cx + dx * 2, cy + dy * 2, cx + dx * r, cy + dy * r, col);
    }
  }
}

void AnimateSeaVictory() {
  static uint32_t lastSnowMs = 0;
  static int16_t sx[10] = {12, 26, 42, 54, 18, 266, 280, 296, 310, 274};
  static int16_t sy[10] = {48, 75, 110, 155, 190, 52, 80, 120, 165, 195};
  static uint8_t fwStep = 0;
  if (millis() - lastSnowMs < 140) return;
  lastSnowMs = millis();

  for (uint8_t i = 0; i < 10; i++) {
    DrawSnowflake(sx[i], sy[i], BackgroundColor);
    sy[i] += 7;
    if (sy[i] > 206) {
      sy[i] = 46;
      sx[i] = (i < 5) ? random(8, 57) : random(263, 312);
    }
    DrawSnowflake(sx[i], sy[i], (i % 2 == 0) ? TFT_WHITE : TFT_CYAN);
  }

  uint16_t cols[4] = {TFT_YELLOW, TFT_RED, TFT_GREEN, TFT_CYAN};
  int16_t fx[3] = {95, 160, 225};
  int16_t fy[3] = {42, 36, 44};
  uint8_t idx = fwStep % 3;
  DrawFireworkBurst(fx[idx], fy[idx], 11, BackgroundColor);
  fwStep++;
  uint8_t nextIdx = fwStep % 3;
  DrawFireworkBurst(fx[nextIdx], fy[nextIdx], 11, cols[fwStep % 4]);
}

void DrawSeaBattlePage() {
  if (!sbInit) { sbNewGame(); PlaySeaSound(0); }

  tft.drawRoundRect(2, 6, 54, 34, 4, SecondaryColor);
  tftPrint(0, sbView ? tr3("ФЛОТ", "VLOOT", "FLEET") : tr3("ВОРОГ", "VIJAND", "ENEMY"), 29, 15, SecondaryColor, BackgroundColor, 16);

  tft.drawRoundRect(264, 6, 54, 34, 4, TFT_WHITE);
  tftPrint(0, tr3("НОВА", "NIEUW", "NEW"), 291, 15, TFT_WHITE, BackgroundColor, 16);

  uint16_t borderCol = sbView ? TFT_GREEN : TFT_GREENYELLOW;
  for (uint8_t r = 0; r < 10; r++) {
    for (uint8_t c = 0; c < 10; c++) {
      uint16_t gx = 60 + c * 20, gy = 6 + r * 20;
      tft.drawRect(gx, gy, 20, 20, borderCol);
      if (sbView && sbState == 0 && hardwaremodel != PORTABLE_TOUCH_ILI9341 && r == sbCurR && c == sbCurC) {
        tft.fillRect(gx + 2, gy + 2, 16, 16, 0x03E0);
        tft.drawRect(gx + 1, gy + 1, 18, 18, TFT_WHITE);
      }
      uint8_t val = sbView ? sbEn[r][c] : sbMy[r][c];
      if (!sbView && val == 1) {
        tft.fillRect(gx + 3, gy + 3, 14, 14, TFT_GREENYELLOW);
      } else if (val == 2) {
        tft.fillCircle(gx + 10, gy + 10, 2, TFT_WHITE);
      } else if (val == 3) {
        tft.drawLine(gx + 3, gy + 3, gx + 16, gy + 16, TFT_RED);
        tft.drawLine(gx + 16, gy + 3, gx + 3, gy + 16, TFT_RED);
        tft.drawLine(gx + 4, gy + 3, gx + 16, gy + 15, TFT_RED);
        tft.drawLine(gx + 15, gy + 3, gx + 3, gy + 15, TFT_RED);
      }
    }
  }

  // Боковые панели статусов на свободных полях слева (X=32) и справа (X=288) — нижние кнопки полностью свободны!
  if (sbState == 1) {
    tft.fillRoundRect(68, 72, 184, 60, 6, 0x0260);
    tft.drawRoundRect(68, 72, 184, 60, 6, TFT_GREEN);
    tftPrint(0, tr3("ПЕРЕМОГА!", "GEWONNEN!", "VICTORY!"), 160, 78, TFT_WHITE, 0x0260, 28);
    tftPrint(0, tr3("ФЛОТ ВОРОГА ЗНИЩЕНО", "VIJANDELIJKE VLOOT WEG", "ENEMY FLEET DESTROYED"), 160, 110, TFT_YELLOW, 0x0260, 16);
    tft.fillRoundRect(90, 136, 140, 28, 5, 0x03E0);
    tft.drawRoundRect(90, 136, 140, 28, 5, TFT_GREEN);
    tftPrint(0, tr3("НОВА ГРА", "NIEUW SPEL", "NEW GAME"), 160, 142, TFT_WHITE, 0x03E0, 16);
    AnimateSeaVictory();
  } else if (sbState == 2) {
    tft.fillRoundRect(68, 72, 184, 60, 6, 0x3000);
    tft.drawRoundRect(68, 72, 184, 60, 6, TFT_RED);
    tftPrint(0, tr3("ПОРАЗКА!", "VERLOREN!", "DEFEAT!"), 160, 78, TFT_WHITE, 0x3000, 28);
    tftPrint(0, tr3("ВАШ ФЛОТ ЗАТОНУВ", "UW VLOOT IS GEZONKEN", "YOUR FLEET SUNK"), 160, 110, TFT_YELLOW, 0x3000, 16);
    tft.fillRoundRect(90, 136, 140, 28, 5, 0x4000);
    tft.drawRoundRect(90, 136, 140, 28, 5, TFT_RED);
    tftPrint(0, tr3("НОВА ГРА", "NIEUW SPEL", "NEW GAME"), 160, 142, TFT_WHITE, 0x4000, 16);
  } else {
    // Левая панель (X=32): крупный 3-этажный статус выстрела/хода
    if (sbMsg == 1) {
      tftPrint(0, tr3("ПІДБИВ!", "RAAK!", "HIT!"), 32, 68, TFT_YELLOW, BackgroundColor, 16);
      tftPrint(0, tr3("СТРІЛЯЙ", "SCHIET", "SHOOT"), 32, 92, TFT_GREEN, BackgroundColor, 16);
      tftPrint(0, tr3("ЩЕ!", "NOG!", "AGAIN!"), 32, 114, TFT_GREEN, BackgroundColor, 16);
    } else if (sbMsg == 2) {
      tftPrint(0, tr3("ПОТОПИВ!", "GEZONKEN!", "SUNK!"), 32, 68, TFT_RED, BackgroundColor, 16);
      tftPrint(0, tr3("ВАШ", "UW", "YOUR"), 32, 92, TFT_GREEN, BackgroundColor, 16);
      tftPrint(0, tr3("ХІД!", "BEURT!", "TURN!"), 32, 114, TFT_GREEN, BackgroundColor, 16);
    } else if (sbMsg == 3) {
      tftPrint(0, tr3("МІМО!", "MIS!", "MISS!"), 32, 68, TFT_WHITE, BackgroundColor, 16);
      tftPrint(0, tr3("ХІД", "BEURT", "TURN"), 32, 92, TFT_YELLOW, BackgroundColor, 16);
      tftPrint(0, tr3("ВОРОГА", "VIJAND", "ENEMY"), 32, 114, TFT_YELLOW, BackgroundColor, 16);
    } else {
      tftPrint(0, tr3("ВАШ", "UW", "YOUR"), 32, 76, TFT_GREEN, BackgroundColor, 16);
      tftPrint(0, tr3("ХІД!", "BEURT!", "TURN!"), 32, 100, TFT_GREEN, BackgroundColor, 16);
    }

    // Правая панель (X=288): режим экрана и подсказка
    tftPrint(0, sbView ? tr3("ПОЛЕ", "VELD", "ENEMY") : tr3("МІЙ", "MIJN", "MY"), 291, 68, TFT_GREEN, BackgroundColor, 16);
    tftPrint(0, sbView ? tr3("ВОРОГА", "VIJAND", "ENEMY") : tr3("ФЛОТ", "VLOOT", "FLEET"), 291, 92, TFT_GREEN, BackgroundColor, 16);
    tftPrint(0, "10x10", 291, 116, SecondaryColor, BackgroundColor, 16);
  }
}


void loadUserFmFreqs() {
  if (userFmLoaded) return;
  userFmPrefs.begin("userfm", false);
  for (uint8_t i = 0; i < 96; i++) {
    char key[8];
    snprintf(key, sizeof(key), "f%d", i);
    userFmFreq[i] = userFmPrefs.getUShort(key, 0);
  }
  userFmLoaded = true;
}

void PlayMorseChar(char c);

void announceFmSlotSaved(uint16_t freq) {
  tft.fillRoundRect(30, 72, 260, 86, 8, 0xA000);
  tft.drawRoundRect(30, 72, 260, 86, 8, TFT_WHITE);
  tft.drawRoundRect(31, 73, 258, 84, 7, TFT_WHITE);
  tftPrint(0, tr3("ЗБЕРЕЖЕНО:", "OPGESLAGEN:", "SAVED:"), 160, 84, TFT_WHITE, 0xA000, 16);
  char fBuf[24];
  snprintf(fBuf, sizeof(fBuf), "%d.%02d MHz", freq / 100, freq % 100);
  tftPrint(0, fBuf, 160, 114, TFT_WHITE, 0xA000, 28);

  char digits[10];
  if (freq % 10 == 0) snprintf(digits, sizeof(digits), "%d", freq / 10);
  else snprintf(digits, sizeof(digits), "%d", freq);

  for (uint8_t i = 0; digits[i] != '\0'; i++) {
    PlayMorseChar(digits[i]);
    delay(90);
  }
}

void announceFmSlotCleared() {
  tft.fillRoundRect(50, 82, 220, 66, 8, 0xA000);
  tft.drawRoundRect(50, 82, 220, 66, 8, TFT_WHITE);
  tftPrint(0, tr3("КОМІРКУ ОЧИЩЕНО!", "KANAAL GEWIST!", "SLOT CLEARED!"), 160, 105, TFT_WHITE, 0xA000, 16);
  radio.tone(550, -3, 140);
  delay(160);
  radio.tone(380, -3, 220);
  delay(240);
}

void saveUserFmFreq(uint8_t slot, uint16_t freq) {
  if (slot >= 96) return;
  loadUserFmFreqs();
  userFmFreq[slot] = freq;
  char key[8];
  snprintf(key, sizeof(key), "f%d", slot);
  userFmPrefs.putUShort(key, freq);
}

void loadUserFmFreqs();

uint8_t getActiveFmPages() {
  loadUserFmFreqs();
  int8_t lastUsed = -1;
  for (uint8_t i = 0; i < 96; i++) {
    if (userFmFreq[i] > 0) lastUsed = i;
  }
  if (lastUsed < 0) return 1;
  uint8_t p = (lastUsed / 12) + 2;
  if (p > 8) p = 8;
  return p;
}

uint32_t batCurSec = 0;
uint32_t batPrevSec = 0;
uint32_t batBestSec = 0;
uint32_t batTestStartMs = 0;
uint32_t batLastSaveMs = 0;
bool batPopupOpen = false;
uint8_t batBtnIdx = 1;
bool fromDavinci = false;
uint8_t davinciSubPage = 0;
uint32_t tornadoCleanCount = 0;
uint8_t batReserveMsg = 0;

void initBatteryTimer() {
  Preferences bp;
  bp.begin("abc_bat", false);
  uint32_t lastUnfinished = bp.getUInt("cur", 0);
  batPrevSec = bp.getUInt("prev", 0);
  batBestSec = bp.getUInt("best", 0);
  if (lastUnfinished >= 60) {
    batPrevSec = lastUnfinished;
    if (batPrevSec > batBestSec) batBestSec = batPrevSec;
    bp.putUInt("prev", batPrevSec);
    bp.putUInt("best", batBestSec);
  }
  bp.putUInt("cur", 0);
  bp.end();
  batTestStartMs = millis();
  batLastSaveMs = millis();
}

void saveBatteryTimerNow() {
  batCurSec = (millis() - batTestStartMs) / 1000UL;
  Preferences bp;
  bp.begin("abc_bat", false);
  bp.putUInt("cur", batCurSec);
  if (batCurSec > batBestSec) {
    batBestSec = batCurSec;
    bp.putUInt("best", batBestSec);
  }
  bp.end();
  batLastSaveMs = millis();
}

void resetBatteryTestNow() {
  batCurSec = 0;
  batTestStartMs = millis();
  batLastSaveMs = millis();
  Preferences bp;
  bp.begin("abc_bat", false);
  bp.putUInt("cur", 0);
  bp.end();
}

void DrawBatIconPlusMinus(int16_t x, int16_t y) {
  tft.fillRect(x + 4, y, 6, 3, TFT_RED);
  tft.fillRect(x + 20, y, 6, 3, 0xFFDF);
  tft.drawRoundRect(x, y + 3, 30, 18, 2, 0xFEA0);
  tft.fillRect(x + 2, y + 5, 26, 14, 0x0320);
  tft.drawFastHLine(x + 5, y + 12, 7, TFT_RED);
  tft.drawFastVLine(x + 8, y + 9, 7, TFT_RED);
  tft.drawFastHLine(x + 18, y + 12, 7, 0xFFDF);
}

void DrawExtraButtonsPage() {
  const uint16_t DV_BG = 0x20A0, DV_GOLD = 0xFEA0, DV_BRONZE = 0x9B20;
  const uint16_t DV_CARD = 0x3121, DV_ACTIVE = 0x0261, DV_SEL = 0x580B, DV_CREAM = 0xFFDF;
  if (batPopupOpen) {
    tft.fillScreen(BackgroundColor);
    batCurSec = (millis() - batTestStartMs) / 1000UL;
    tft.fillRoundRect(8, 16, 304, 184, 8, 0x1880);
    tft.drawRoundRect(8, 16, 304, 184, 8, DV_GOLD);
    DrawBatIconPlusMinus(24, 28);
    tftPrint(-1, tr3("СТАТИСТИКА РОБОТИ АКБ", "ACCUDUUR STATISTIEKEN", "BATTERY RUNTIME STATS"), 64, 32, DV_GOLD, 0x1880, 16);
    char b1[64], b2[64], b3[64];
    snprintf(b1, sizeof(b1), tr3("Зараз працює: %lu год %02lu хв %02lu с", "Actieve tijd: %lu u %02lu m %02lu s", "Current run: %lu h %02lu m %02lu s"), batCurSec / 3600UL, (batCurSec % 3600UL) / 60UL, batCurSec % 60UL);
    snprintf(b2, sizeof(b2), tr3("Минула сесія: %lu год %02lu хв", "Vorige sessie: %lu u %02lu m", "Last session: %lu h %02lu m"), batPrevSec / 3600UL, (batPrevSec % 3600UL) / 60UL);
    snprintf(b3, sizeof(b3), tr3("Рекорд АКБ:   %lu год %02lu хв", "Accurecord:   %lu u %02lu m", "Battery record: %lu h %02lu m"), batBestSec / 3600UL, (batBestSec % 3600UL) / 60UL);
    tftPrint(-1, b1, 24, 64, DV_CREAM, 0x1880, 16);
    tftPrint(-1, b2, 24, 92, DV_GOLD, 0x1880, 16);
    tftPrint(-1, b3, 24, 120, 0x07E0, 0x1880, 16);
    uint16_t bgNew = (batBtnIdx == 0) ? 0xA000 : 0x6000;
    uint16_t brNew = (batBtnIdx == 0) ? 0xFFE0 : DV_GOLD;
    uint16_t bgCls = (batBtnIdx == 1) ? 0x04A0 : DV_ACTIVE;
    uint16_t brCls = (batBtnIdx == 1) ? 0xFFE0 : DV_GOLD;
    tft.fillRoundRect(24, 152, 136, 36, 5, bgNew); tft.drawRoundRect(24, 152, 136, 36, 5, brNew);
    if (batBtnIdx == 0) tft.drawRoundRect(25, 153, 134, 34, 4, brNew);
    tftPrint(0, tr3("НОВИЙ ТЕСТ", "NIEUWE TEST", "NEW TEST"), 92, 162, DV_CREAM, bgNew, 16);
    tft.fillRoundRect(172, 152, 124, 36, 5, bgCls); tft.drawRoundRect(172, 152, 124, 36, 5, brCls);
    if (batBtnIdx == 1) tft.drawRoundRect(173, 153, 122, 34, 4, brCls);
    tftPrint(0, tr3("ЗАКРИТИ", "SLUITEN", "CLOSE"), 234, 162, DV_CREAM, bgCls, 16);
    return;
  } else if (batReserveMsg == 100) {
    tft.fillScreen(BackgroundColor);
    tft.fillRoundRect(8, 16, 304, 184, 8, 0x1880);
    tft.drawRoundRect(8, 16, 304, 184, 8, 0x05F7);
    tftPrint(0, tr3("МОНІТОР ПАМ'ЯТІ ТА СИСТЕМИ", "GEHEUGEN & SYSTEEM MONITOR", "MEMORY & SYSTEM MONITOR"), 160, 28, 0x05F7, 0x1880, 16);
    char m1[64], m2[64], m3[64];
    snprintf(m1, sizeof(m1), tr3("Вільна RAM:   %lu KB", "Vrij RAM:     %lu KB", "Free RAM:     %lu KB"), (unsigned long)(ESP.getFreeHeap() / 1024UL));
    snprintf(m2, sizeof(m2), tr3("Мін. запас:   %lu KB", "Min. vrij:    %lu KB", "Min free:     %lu KB"), (unsigned long)(ESP.getMinFreeHeap() / 1024UL));
    snprintf(m3, sizeof(m3), tr3("Очисток RAM: %lu (OK)", "RAM opschoningen: %lu", "RAM cleanups: %lu"), (unsigned long)tornadoCleanCount);
    tftPrint(-1, m1, 24, 62, DV_CREAM, 0x1880, 16);
    tftPrint(-1, m2, 24, 90, DV_GOLD, 0x1880, 16);
    tftPrint(-1, m3, 24, 118, 0x07E0, 0x1880, 16);
    tft.fillRoundRect(90, 152, 140, 36, 5, DV_ACTIVE); tft.drawRoundRect(90, 152, 140, 36, 5, 0x05F7);
    tftPrint(0, tr3("ЗАКРИТИ", "SLUITEN", "CLOSE"), 160, 162, DV_CREAM, DV_ACTIVE, 16);
    return;
  } else if (dxCalcView > 0) {
    DrawDxCalcOverlay();
    return;
  } else if (balunView > 0) {
    DrawBalunOverlay();
    return;
  } else if (batReserveMsg > 0) {
    tft.fillScreen(BackgroundColor);
    tft.fillRoundRect(18, 48, 284, 116, 8, 0x28C0); tft.drawRoundRect(18, 48, 284, 116, 8, DV_GOLD);
    char rBuf[32]; snprintf(rBuf, sizeof(rBuf), tr3("КНОПКА РЕЗЕРВ %d", "RESERVE KNOP %d", "SPARE BUTTON %d"), batReserveMsg);
    tftPrint(0, rBuf, 160, 68, DV_GOLD, 0x28C0, 16);
    tftPrint(0, tr3("Вільний слот для нових функцій", "Vrije plek voor nieuwe functies", "Free slot for future functions"), 160, 102, DV_CREAM, 0x28C0, 16);
    tftPrint(0, tr3("(натисніть будь-де для виходу)", "(tik ergens om te sluiten)", "(tap anywhere to close)"), 160, 132, 0xCE59, 0x28C0, 16);
    return;
  }

  uint16_t pageBadgeCol = (davinciSubPage == 0) ? DV_GOLD : 0x05F7;
  tft.fillRoundRect(4, 1, 68, 17, 3, pageBadgeCol);
  tftPrint(0, (davinciSubPage == 0) ? tr3("СТОР. 1/2", "PAG. 1/2", "PAGE 1/2") : tr3("СТОР. 2/2", "PAG. 2/2", "PAGE 2/2"), 38, 2, BackgroundColor, pageBadgeCol, 16);
  tftPrint(0, tr3("ПРИЛАДИ ТА УТИЛІТИ", "TOOLS & HULPMIDDELEN", "TOOLS & UTILITIES"), 162, 2, pageBadgeCol, BackgroundColor, 16);
  tft.drawRoundRect(250, 1, 66, 17, 3, pageBadgeCol);
  tftPrint(0, (davinciSubPage == 0) ? tr3("СТОР.2 >", "PAG.2 >", "PAGE 2 >") : tr3("< СТОР.1", "< PAG.1", "< PAGE 1"), 283, 2, pageBadgeCol, BackgroundColor, 16);

  tft.fillRoundRect(2, 20, 316, 190, 7, DV_BG);
  tft.drawRoundRect(2, 20, 316, 190, 7, DV_GOLD);
  tft.drawRoundRect(4, 22, 312, 186, 5, DV_BRONZE);
  tft.fillCircle(8, 26, 2, DV_GOLD); tft.fillCircle(311, 26, 2, DV_GOLD);
  tft.fillCircle(8, 203, 2, DV_GOLD); tft.fillCircle(311, 203, 2, DV_GOLD);

  const char* labels1[] = {tr3("ЧАС РОБОТИ АКБ", "ACCUDUUR TEST", "BATTERY RUNTIME"), tr3("БАЛУНИ 1:1 / 1:9", "BALUNS 1:1 / 1:9", "BALUNS 1:1 / 1:9"), tr3("DX-КАЛЬК. / SINPO", "DX-CALC. / SINPO", "DX-CALC. / SINPO"), tr3("FM-СКАНЕР", "FM-SCANNER", "FM-SCANNER"), tr3("МОРСЬКИЙ БІЙ", "ZEESLAG", "SEA BATTLE"), tr3("ПАМ'ЯТЬ 96 FM", "GEHEUGEN 96 FM", "MEMORY 96 FM")};
  const char* labels2[] = {tr3("АЗБУКА МОРЗЕ", "MORSE-ALFABET", "MORSE CODE"), tr3("КАЛЕНДАР 2027-28", "KALENDER 2027-28", "CALENDAR 2027-28"), tr3("ТАБЛИЦЯ МНОЖ.", "TAFELS 2 - 9", "TIMES TABLE"), tr3("МОНІТОР RAM", "RAM MONITOR", "RAM MONITOR"), tr3("РЕЗЕРВ 11", "RESERVE 11", "SPARE 11"), tr3("РЕЗЕРВ 12", "RESERVE 12", "SPARE 12")};
  const char* subs1[]   = {"", "", "", "87.5-108 MHz", tr3("ГРА 10x10+ЗВУК", "SPEL 10x10+GELUID", "GAME 10x10+AUDIO"), tr3("8 СТОР. NVS", "8 PAG. NVS", "8 PAGES NVS")};
  const char* subs2[]   = {tr3("КОД / ЗВУК", "CODE / GELUID", "CODE / AUDIO"), tr3("УКРАЇНА 2027-28", "OEKRAINE 2027-28", "UKRAINE 2027-28"), tr3("КЛАСИКА 2 - 9", "KLASSIEK 2 - 9", "CLASSIC 2 - 9"), tr3("МОНІТОР ПАМ'ЯТІ", "GEHEUGENMONITOR", "MEMORY MONITOR"), tr3("ВІЛЬНИЙ СЛОТ", "VRIJ SLOT", "FREE SLOT"), tr3("ВІЛЬНИЙ СЛОТ", "VRIJ SLOT", "FREE SLOT")};
  const char** labels = (davinciSubPage == 0) ? labels1 : labels2;
  const char** subs   = (davinciSubPage == 0) ? subs1 : subs2;

  for (uint8_t i = 0; i < 6; i++) {
    uint16_t bx = 9 + (i % 2) * 153;
    uint16_t by = 27 + (i / 2) * 59;
    bool isSel = (bookSelIdx == i);
    uint16_t bg = isSel ? DV_SEL : ((davinciSubPage == 0 && i == 0) ? DV_ACTIVE : DV_CARD);
    uint16_t brd = isSel ? DV_CREAM : ((davinciSubPage == 0 && i == 0) ? DV_GOLD : DV_BRONZE);
    tft.fillRoundRect(bx + 1, by + 2, 149, 53, 6, 0x1040);
    tft.fillRoundRect(bx, by, 149, 53, 6, bg);
    tft.drawRoundRect(bx, by, 149, 53, 6, brd);
    if ((davinciSubPage == 0 && i == 0) || isSel) tft.drawRoundRect(bx + 1, by + 1, 147, 51, 5, DV_GOLD);

    if (davinciSubPage == 0 && i == 0) {
      DrawBatIconPlusMinus(bx + 59, by + 5);
      tftPrint(0, labels[i], bx + 74, by + 30, DV_CREAM, bg, 16);
    } else if (davinciSubPage == 0 && i == 1) {
      DrawMiniToroidIcon(bx + 74, by + 13);
      tftPrint(0, labels[i], bx + 74, by + 30, DV_CREAM, bg, 16);
    } else if (davinciSubPage == 0 && i == 2) {
      DrawMiniWaveIcon(bx + 74, by + 13);
      tftPrint(0, labels[i], bx + 74, by + 30, DV_CREAM, bg, 16);
    } else {
      bool isFree = (davinciSubPage == 1 && i >= 4);
      tftPrint(0, labels[i], bx + 74, by + 10, isSel ? DV_CREAM : (isFree ? 0xCE59 : DV_GOLD), bg, 16);
      tftPrint(0, subs[i], bx + 74, by + 31, isFree ? 0x9B20 : 0x05F7, bg, 16);
    }
  }
}
uint8_t getTotalBookPages() {
  return PAGE_DAVINCI + 1;
}

uint8_t radarLevel[83] = {0};
uint8_t radarCursor = 0;
bool radarScanned = false;

void runFmRadarScan() {
  uint8_t prevBand = band;
  unsigned int prevFreq = frequency;
  bool wasMuted = radio.mute;
  radio.setMute();
  if (band != BAND_FM) {
    radio.power(0);
    delay(40);
  }
  tftPrint(0, tr3("СКАНУВАННЯ FM 87.5 - 108.0...", "FM SCANNEN 87.5 - 108.0...", "SCANNING FM 87.5 - 108.0..."), 160, 100, ActiveColor, BackgroundColor, 16);
  uint8_t maxVal = 0;
  uint8_t maxIdx = 0;
  for (uint8_t i = 0; i < 83; i++) {
    unsigned int f = 8750 + i * 25;
    radio.SetFreq(f);
    delay(28);
    int16_t s = 0, o = 0;
    uint16_t u = 0, w = 0, b = 0, m = 0;
    int8_t c = 0;
    radio.getStatus(s, u, w, o, b, m, c);
    int lvl = s / 10;
    if (lvl < 0) lvl = 0;
    if (lvl > 80) lvl = 80;
    radarLevel[i] = (uint8_t)lvl;
    if (lvl > maxVal) { maxVal = lvl; maxIdx = i; }
  }
  radarCursor = maxIdx;
  radarScanned = true;
  if (prevBand != BAND_FM) {
    SelectBand();
  } else {
    radio.SetFreq(prevFreq);
  }
  if (!wasMuted) radio.setUnMute();
}

void DrawFmRadarPage() {
  if (!radarScanned) {
    runFmRadarScan();
    tft.fillScreen(BackgroundColor);
  }
  tftPrint(-1, tr3("РАДАР FM (87.5-108)", "FM-RADAR (87.5-108)", "FM-RADAR (87.5-108)"), 6, 2, ActiveColor, BackgroundColor, 16);
  tft.drawRoundRect(236, 1, 80, 18, 3, SecondaryColor);
  tftPrint(-1, tr3("СКАН", "SCAN", "SCAN"), 256, 2, SecondaryColor, BackgroundColor, 16);

  tft.drawRect(2, 21, 316, 163, FrameColor);
  for (uint8_t g = 1; g <= 3; g++) {
    uint16_t gy = 171 - g * 46;
    for (uint16_t gx = 6; gx < 314; gx += 6) tft.drawPixel(gx, gy, GreyoutColor);
  }
  tft.setTextColor(GreyoutColor, BackgroundColor);
  tft.drawString("60", 5, 34, 1);
  tft.drawString("40", 5, 80, 1);
  tft.drawString("20", 5, 126, 1);
  tft.drawFastHLine(4, 172, 312, GreyoutColor);
  const char* fMarks[] = {"88", "92", "96", "100", "104", "108"};
  for (uint8_t m = 0; m < 6; m++) {
    uint16_t mx = 10 + m * 58;
    tft.drawFastVLine(mx, 172, 3, GreyoutColor);
    tft.drawString(fMarks[m], mx - 4, 175, 1);
  }
  for (uint8_t i = 0; i < 83; i++) {
    uint16_t x = 5 + i * 3 + (i * 3) / 4;
    uint8_t lvl = (radarLevel[i] > 60) ? 60 : radarLevel[i];
    uint16_t h = map(lvl, 0, 60, 8, 145);
    if (i == radarCursor) {
      for (uint16_t vy = 24; vy < 171 - h; vy += 4) tft.drawPixel(x + 1, vy, 0x7800);
      tft.fillRect(x - 1, 171 - h, 4, h, TFT_RED);
      tft.fillRect(x - 1, 169 - h, 4, 3, TFT_WHITE);
    } else {
      uint16_t col = (radarLevel[i] > 32) ? ActiveColor : PrimaryColor;
      tft.fillRect(x, 171 - h, 2, h, col);
    }
  }
  uint16_t curFreq = 8750 + radarCursor * 25;
  char infoBuf[64];
  snprintf(infoBuf, sizeof(infoBuf), tr3("Курсор: %d.%02d MHz | Рівень: %d dBuV", "Cursor: %d.%02d MHz | Signaal: %d dBuV", "Cursor: %d.%02d MHz | Level: %d dBuV"), curFreq / 100, curFreq % 100, radarLevel[radarCursor]);
  tftPrint(0, infoBuf, 160, 186, ActiveColor, BackgroundColor, 16);
}

void DrawUserFmPage(uint8_t subPage) {
  loadUserFmFreqs();
  char hdr[48];
  snprintf(hdr, sizeof(hdr), tr3("МОЇ FM СТАНЦІЇ (%d/%d)", "MIJN FM-ZENDERS (%d/%d)", "MY FM STATIONS (%d/%d)"), subPage + 1, getActiveFmPages());
  tftPrint(-1, hdr, 8, 2, ActiveColor, BackgroundColor, 16);

  uint16_t clrCol = userFmClearMode ? TFT_RED : TFT_WHITE;
  tft.drawRoundRect(236, 1, 82, 18, 3, clrCol);
  tftPrint(-1, userFmClearMode ? tr3("СТИРАТИ!", "WISSEN!", "ERASE!") : tr3("ОЧИСТ.", "WISSEN", "CLEAR"), 244, 2, clrCol, BackgroundColor, 16);

  for (uint8_t i = 0; i < 12; i++) {
    uint8_t slot = subPage * 12 + i;
    uint8_t col = i % 3;
    uint8_t row = i / 3;
    uint16_t x = 4 + col * 105;
    uint16_t y = 24 + row * 46;
    uint16_t f = userFmFreq[slot];
    bool isSel = (bookSelIdx == i);
    uint16_t cellBg = isSel ? (userFmClearMode ? 0xA000 : 0x381F) : BackgroundColor;
    if (isSel) {
      tft.fillRoundRect(x, y, 101, 41, 4, cellBg);
      tft.drawRoundRect(x, y, 101, 41, 4, TFT_WHITE);
    } else {
      tft.drawRoundRect(x, y, 101, 41, 4, PrimaryColor);
    }

    char numBuf[8];
    snprintf(numBuf, sizeof(numBuf), "%d", slot + 1);
    tftPrint(-1, numBuf, x + 4, y + 3, TFT_WHITE, cellBg, 16);

    if (f > 0) {
      char fBuf[12];
      snprintf(fBuf, sizeof(fBuf), "%d.%02d", f / 100, f % 100);
      tftPrint(0, fBuf, x + 52, y + 18, isSel ? TFT_WHITE : ActiveColor, cellBg, 16);
    } else {
      tftPrint(0, tr3("+ Порожньо", "+ Leeg", "+ Empty"), x + 50, y + 18, TFT_WHITE, cellBg, 16);
    }
  }
}

void DrawMultTablePage(uint8_t part) {
  uint8_t startBase = (part == 0) ? 2 : 6;
  tftPrint(0, (part == 0) ? tr3("ТАБЛИЦЯ МНОЖЕННЯ (2 - 5)", "TAFELS VAN VERMENIGVULDIGING (2-5)", "MULTIPLICATION TABLE (2 - 5)") : tr3("ТАБЛИЦЯ МНОЖЕННЯ (6 - 9)", "TAFELS VAN VERMENIGVULDIGING (6-9)", "MULTIPLICATION TABLE (6 - 9)"), 160, 2, ActiveColor, BackgroundColor, 16);
  for (uint8_t c = 0; c < 4; c++) {
    uint16_t x = 4 + c * 79;
    tft.drawRect(x, 21, 77, 189, PrimaryColor);
    uint8_t base = startBase + c;
    for (uint8_t r = 0; r < 8; r++) {
      uint8_t mult = r + 2;
      char b[16];
      snprintf(b, sizeof(b), "%dx%d=%d", base, mult, base * mult);
      tftPrint(-1, b, x + 6, 26 + r * 22, (c % 2 == 0) ? PrimaryColor : ActiveColor, BackgroundColor, 16);
    }
  }
}


void DrawMorsePage() {
  tftPrint(0, tr3("АЗБУКА МОРЗЕ (SOS: ... --- ...)", "MORSE-ALFABET (SOS: ... --- ...)", "MORSE CODE (SOS: ... --- ...)"), 160, 2, ActiveColor, BackgroundColor, 16);
  const char* col1[] = {"A .-", "B -...", "C -.-.", "D -..", "E .", "F ..-.", "G --.", "H ....", "I .."};
  const char* col2[] = {"J .---", "K -.-", "L .-..", "M --", "N -.", "O ---", "P .--.", "Q --.-", "R .-."};
  const char* col3[] = {"S ...", "T -", "U ..-", "V ...-", "W .--", "X -..-", "Y -.--", "Z --..", "0 -----"};
  const char* col4[] = {"1 .----", "2 ..---", "3 ...--", "4 ....-", "5 .....", "6 -....", "7 --...", "8 ---..", "9 ----."};
  tft.drawLine(78, 22, 78, 200, FrameColor);
  tft.drawLine(158, 22, 158, 200, FrameColor);
  tft.drawLine(238, 22, 238, 200, FrameColor);
  for (uint8_t i = 0; i < 9; i++) {
    uint16_t y = 22 + i * 20;
    bool s0 = (bookSelIdx == i), s1 = (bookSelIdx == 9 + i), s2 = (bookSelIdx == 18 + i), s3 = (bookSelIdx == 27 + i);
    if (s0) { tft.fillRect(2, y - 1, 75, 19, 0x381F); tft.drawRect(2, y - 1, 75, 19, TFT_WHITE); }
    if (s1) { tft.fillRect(80, y - 1, 77, 19, 0x381F); tft.drawRect(80, y - 1, 77, 19, TFT_WHITE); }
    if (s2) { tft.fillRect(160, y - 1, 77, 19, 0x381F); tft.drawRect(160, y - 1, 77, 19, TFT_WHITE); }
    if (s3) { tft.fillRect(240, y - 1, 78, 19, 0x381F); tft.drawRect(240, y - 1, 78, 19, TFT_WHITE); }
    tftPrint(-1, col1[i], 6,   y, s0 ? TFT_WHITE : PrimaryColor, s0 ? 0x381F : BackgroundColor, 16);
    tftPrint(-1, col2[i], 83,  y, s1 ? TFT_WHITE : PrimaryColor, s1 ? 0x381F : BackgroundColor, 16);
    tftPrint(-1, col3[i], 163, y, s2 ? TFT_WHITE : PrimaryColor, s2 ? 0x381F : BackgroundColor, 16);
    tftPrint(-1, col4[i], 243, y, s3 ? TFT_WHITE : ActiveColor,  s3 ? 0x381F : BackgroundColor, 16);
  }
}


const char* tr3(const char* ua, const char* nl, const char* en) {
  if (strcmp(myLanguage[language][0], "Українська") == 0) return ua;
  if (strcmp(myLanguage[language][0], "Nederlands") == 0) return nl;
  return en;
}
// === 4 ЖИВЫХ ДЕКОРАТИВНЫХ И ТЕСТОВЫХ ЭКРАНА (СТР. 2..5 КНИГИ) ===
uint8_t lcdTestMode = 0;
int16_t plasmaTouchX = -1, plasmaTouchY = -1;
uint32_t plasmaTouchMs = 0;
uint8_t vuPeak[9] = {0};

void drawSingleJelly(int cx, int cy, int baseRx, int baseRy, int tentLen, float phase, uint16_t hue, bool erase) {
  float pulse = sinf(phase);
  int rx = baseRx + (int)(pulse * (baseRx * 0.16f));
  int ry = baseRy - (int)(pulse * (baseRy * 0.14f));
  uint16_t cRim = erase ? TFT_BLACK : HSVtoRGB565((hue + 85) % 360, 1.0f, 1.0f);
  uint16_t cEye = erase ? TFT_BLACK : TFT_WHITE;

  for (int k = -3; k <= 3; k++) {
    int tx0 = cx + k * (rx / 4), ty0 = cy + 2;
    uint16_t tCol = erase ? TFT_BLACK : HSVtoRGB565((hue + 18 * abs(k) + 45) % 360, 1.0f, 1.0f);
    int px = tx0, py = ty0, len = (k == 0) ? tentLen : (tentLen - abs(k) * (tentLen / 9));
    for (int s = 1; s <= 7; s++) {
      int ny = ty0 + (len * s) / 7;
      int nx = tx0 + (int)(sinf(phase - s * 0.6f + k * 0.45f) * (3.5f + s * 0.9f));
      tft.drawLine(px, py, nx, ny, tCol);
      if (abs(k) <= 1) tft.drawLine(px + 1, py, nx + 1, ny, cRim);
      px = nx; py = ny;
    }
  }
  for (int dy = -ry; dy <= 2; dy++) {
    float norm = (float)dy / (float)ry;
    int hw = (int)(rx * sqrtf(max(0.0f, 1.0f - norm * norm)));
    uint16_t rowCol = erase ? TFT_BLACK : HSVtoRGB565((hue + (dy + ry) * 2) % 360, 0.92f, 1.0f);
    tft.drawFastHLine(cx - hw, cy + dy, hw * 2 + 1, rowCol);
  }
  tft.drawFastHLine(cx - rx, cy + 2, rx * 2 + 1, cRim);
  tft.drawFastHLine(cx - rx + 2, cy + 3, rx * 2 - 3, cEye);
  if (baseRx >= 34) { tft.drawCircle(cx - 11, cy - 9, 5, cEye); tft.drawCircle(cx + 11, cy - 9, 5, cEye); }
  else { tft.drawCircle(cx - 7, cy - 6, 3, cEye); tft.drawCircle(cx + 7, cy - 6, 3, cEye); }
}

void DrawLavaScreen(bool fullInit) {
  if (!fmListOpen) return;
  static float phase = 0.0f, oldPhase = 0.0f;
  static int ox1 = 112, oy1 = 76, ox2 = 232, oy2 = 104;
  static uint16_t hue = 175; static uint8_t hueTick = 0; static uint32_t lastJellyMs = 0;
  if (fullInit) {
    tft.fillRect(0, 0, 320, 211, TFT_BLACK);
    ox1 = 112 + (int)(sinf(phase * 0.32f) * 16.0f);
    oy1 = 76  + (int)(cosf(phase * 0.45f) * 14.0f);
    ox2 = 232 + (int)(cosf(phase * 0.28f) * 14.0f);
    oy2 = 104 + (int)(sinf(phase * 0.42f) * 15.0f);
    oldPhase = phase;
  }
  if (!fullInit && (millis() - lastJellyMs < 75)) return;
  lastJellyMs = millis();

  if (!fullInit) {
    drawSingleJelly(ox1, oy1, 44, 30, 92, oldPhase, hue, true);
    drawSingleJelly(ox2, oy2, 28, 20, 64, oldPhase + 1.8f, hue, true);
  }
  phase += 0.14f; hueTick++;
  if (hueTick >= 3) { hueTick = 0; hue = (hue + 1) % 360; }

  int nx1 = 112 + (int)(sinf(phase * 0.32f) * 16.0f);
  int ny1 = 76  + (int)(cosf(phase * 0.45f) * 14.0f);
  int nx2 = 232 + (int)(cosf(phase * 0.28f) * 14.0f);
  int ny2 = 104 + (int)(sinf(phase * 0.42f) * 15.0f);

  drawSingleJelly(nx1, ny1, 44, 30, 92, phase, hue, false);
  drawSingleJelly(nx2, ny2, 28, 20, 64, phase + 1.8f, (hue + 120) % 360, false);

  ox1 = nx1; oy1 = ny1; ox2 = nx2; oy2 = ny2; oldPhase = phase;
}
void DrawLcdTestScreen(bool fullInit) {
  static uint16_t hue = 0; static uint32_t lastHueMs = 0;
  if (lcdTestMode == 0) {
    if (!fullInit && (millis() - lastHueMs < 55)) return;
    lastHueMs = millis();
    uint16_t c = HSVtoRGB565(hue, 1.0f, 1.0f); hue = (hue + 6) % 360;
    tft.fillRect(2, 2, 316, 208, c);
    tft.fillRoundRect(42, 86, 236, 38, 6, 0x1040); tft.drawRoundRect(42, 86, 236, 38, 6, TFT_WHITE);
    tftPrint(0, tr3("ТЕСТ RGB (ТАП / BW)", "RGB TEST (TIK / BW)", "RGB TEST (TAP / BW)"), 160, 97, TFT_WHITE, 0x1040, 16);
    return;
  }
  if (!fullInit) return;
  uint16_t cols[5] = {TFT_RED, TFT_GREEN, TFT_BLUE, TFT_WHITE, TFT_BLACK};
  const char* names[5] = {"RED (255,0,0)", "GREEN (0,255,0)", "BLUE (0,0,255)", "WHITE (255,255,255)", "BLACK (0,0,0)"};
  if (lcdTestMode <= 5) {
    uint16_t bg = cols[lcdTestMode - 1]; uint16_t fg = (lcdTestMode == 4) ? TFT_BLACK : TFT_WHITE;
    tft.fillRect(0, 0, 320, 211, bg); tftPrint(0, names[lcdTestMode - 1], 160, 96, fg, bg, 16);
  } else {
    tft.fillRect(0, 0, 320, 211, TFT_BLACK);
    for (int x = 0; x < 320; x += 20) tft.drawFastVLine(x, 0, 210, 0x07F5);
    for (int y = 0; y <= 210; y += 20) tft.drawFastHLine(0, y, 320, 0xFEA0);
    tft.drawRect(0, 0, 320, 211, TFT_RED); tftPrint(0, "GRID 320x240 OK", 160, 96, TFT_WHITE, TFT_BLACK, 16);
  }
}

void DrawPlasmaBallScreen(bool fullInit) {
  static uint32_t lastPlasmaMs = 0;
  const int cx = 160, cy = 105;
  if (fullInit) tft.fillRect(0, 0, 320, 211, TFT_BLACK);
  if (!fullInit && (millis() - lastPlasmaMs < 75)) return;
  lastPlasmaMs = millis();

  tft.fillRect(0, 0, 320, 211, TFT_BLACK);
  uint16_t boltCols[6] = {0xF81F, 0x07FF, 0xFFE0, 0x07E0, 0xFD20, 0x05FF};
  bool hasTouch = (plasmaTouchX >= 0 && (millis() - plasmaTouchMs < 900));
  uint8_t numBolts = hasTouch ? 5 : 7;

  for (uint8_t b = 0; b < numBolts; b++) {
    int tx, ty;
    uint16_t col = boltCols[(b + (millis() / 150)) % 6];
    if (hasTouch && b == 0) {
      tx = constrain(plasmaTouchX, 4, 315);
      ty = constrain(plasmaTouchY, 4, 206);
      col = TFT_WHITE;
    } else {
      uint8_t side = random(0, 4);
      if (side == 0) { tx = random(4, 316); ty = 4; }
      else if (side == 1) { tx = random(4, 316); ty = 206; }
      else if (side == 2) { tx = 4; ty = random(4, 207); }
      else { tx = 315; ty = random(4, 207); }
    }
    int px = cx, py = cy;
    for (uint8_t s = 1; s <= 7; s++) {
      int nx = cx + ((tx - cx) * s) / 7;
      int ny = cy + ((ty - cy) * s) / 7;
      if (s < 7) { nx += random(-14, 15); ny += random(-12, 13); }
      tft.drawLine(px, py, nx, ny, col);
      if (hasTouch && b == 0) tft.drawLine(px + 1, py, nx + 1, ny, 0x07FF);
      px = nx; py = ny;
    }
    tft.fillCircle(tx, ty, (hasTouch && b == 0) ? 4 : 2, col);
  }
  tft.fillCircle(cx, cy, 14, 0x3010); tft.drawCircle(cx, cy, 14, 0xF81F);
  tft.fillCircle(cx, cy, 8, 0x05FF); tft.fillCircle(cx, cy, 4, TFT_WHITE);
}
void DrawMusicVizScreen(bool fullInit) {
  static uint32_t lastVizMs = 0;
  if (fullInit) {
    tft.fillRect(0, 0, 320, 211, 0x0842); tft.drawRoundRect(2, 2, 316, 207, 6, 0x05FF);
    tftPrint(0, tr3("ЕКВАЛАЙЗЕР / ЦВІТОМУЗИКА", "EQUALIZER / LICHTORGEL", "EQUALIZER / COLOR MUSIC"), 160, 8, 0x05FF, 0x0842, 16);
    for (uint8_t i = 0; i < 9; i++) vuPeak[i] = 0;
  }
  if (!fullInit && (millis() - lastVizMs < 55)) return;
  lastVizMs = millis();
  int lvl = (band < BAND_GAP) ? MStatus : (SStatus / 8);
  if (SQ || seek) lvl = 0;
  lvl = constrain(lvl, 0, 120);
  uint16_t barCols[9] = {0x07E0, 0x07F5, 0x05FF, 0x03FF, 0xFEA0, 0xFFE0, 0xFD20, 0xF81F, TFT_RED};
  for (uint8_t i = 0; i < 9; i++) {
    uint16_t x = 16 + i * 33;
    int jitter = (lvl > 4) ? random(-18, 24) : 0;
    int h = constrain(map(lvl + jitter, 0, 120, 4, 152), 4, 152);
    if (h > vuPeak[i]) vuPeak[i] = h; else if (vuPeak[i] > 4) vuPeak[i] -= 3;
    tft.fillRect(x, 32, 24, 156 - h, 0x0842); tft.fillRect(x, 188 - h, 24, h, barCols[i]);
    tft.drawFastHLine(x, 188 - vuPeak[i], 24, TFT_WHITE); tft.drawFastHLine(x, 189 - vuPeak[i], 24, TFT_WHITE);
  }
  char mStr[40]; snprintf(mStr, sizeof(mStr), "MOD: %d%%  |  SIG: %d.%d dB", (band < BAND_GAP ? MStatus : 0), SStatus / 10, abs(SStatus % 10));
  tft.fillRect(30, 191, 260, 16, 0x0842); tftPrint(0, mStr, 160, 191, 0xFEA0, 0x0842, 16);
}void DrawFmList() {
  tft.fillScreen(BackgroundColor);

    if (fmListPage == 0) {
    tftPrint(0, tr3("! ЗАХИСТ ВХОДУ ТА АНТЕНИ !", "! INGANGS- & ANTENNEBEVEILIGING !", "! INPUT & ANTENNA PROTECTION !"), 160, 2, TFT_RED, BackgroundColor, 16);
    tft.drawRoundRect(4, 24, 312, 182, 6, TFT_RED);
    tftPrint(0, tr3("ЧУТЛИВИЙ ВХІД TEF6686!", "GEVOELIGE TEF6686-INGANG!", "SENSITIVE TEF6686 INPUT!"), 160, 32, ActiveColor, BackgroundColor, 16);
    tftPrint(-1, tr3("1. У ГРОЗУ: ОБОВ'ЯЗКОВО", "1. BIJ ONWEER: VERPLICHT", "1. THUNDERSTORM: ALWAYS"), 14, 58, PrimaryColor, BackgroundColor, 16);
    tftPrint(-1, tr3("   ВІДКЛЮЧАТИ ЗОВНІШНЮ АНТЕНУ!", "   BUITENANTENNE LOSKOPPELEN!", "   DISCONNECT OUTDOOR ANTENNA!"), 14, 78, TFT_RED, BackgroundColor, 16);
    tftPrint(-1, tr3("2. У СУХУ, ВІТРЯНУ ТА ДОЩОВУ", "2. BIJ DROOG, WINDERIG OF NAT", "2. IN DRY, WINDY OR RAINY"), 14, 104, PrimaryColor, BackgroundColor, 16);
    tftPrint(-1, tr3("   ПОГОДУ: ВИЙМАТИ РОЗ'ЄМ (СТАТИКА).", "   WEER: STEKKER UIT (STATISCH).", "   WEATHER: UNPLUG JACK (STATIC)."), 14, 124, PrimaryColor, BackgroundColor, 16);
    tftPrint(-1, tr3("3. ПРИ ВИХОДІ З ДОМУ ТА ПРОСТОЇ:", "3. BIJ VERTREK OF STILSTAND:", "3. WHEN LEAVING OR IDLE:"), 14, 150, PrimaryColor, BackgroundColor, 16);
    tftPrint(-1, tr3("   ВІД'ЄДНУВАТИ КАБЕЛЬ ВІД РАДІО!", "   ANTENNEKABEL LOSKOPPELEN!", "   UNPLUG ANTENNA FROM RADIO!"), 14, 170, ActiveColor, BackgroundColor, 16);
  } else if (fmListPage == 1) { DrawLavaScreen(true); }
  else if (fmListPage == 2) { DrawLcdTestScreen(true); }
  else if (fmListPage == 3) { DrawPlasmaBallScreen(true); }
  else if (fmListPage == 4) { DrawMusicVizScreen(true); }
  else if (fmListPage <= 9) {
    const char* titles[] = {
      tr3("КВ ДЕНЬ (09-18г) АЗІЯ/СХІД", "KG OVERDAG (09-18u) AZIE/OOST", "SW DAYTIME (09-18h) ASIA/EAST"),
      tr3("КВ ВЕЧІР/НІЧ (16-07г) ЄВРОПА", "KG AVOND/NACHT (16-07u) EUROPA", "SW EVENING/NIGHT (16-07h) EUROPE"),
      tr3("СВ ТА ДВ МОВЛЕННЯ (ТОЧНИЙ ЧАС)", "MG & LG OMROEP (EXACTE TIJD)", "MW & LW BROADCAST (EXACT TIME)"),
      tr3("SOS МОРСЬКІ, АВІА ТА МАЯКИ", "SOS MARITIEM, LUCHT & BAKENS", "SOS MARITIME, AIR & BEACONS"),
      tr3("МЕТРОВІ ДІАПАЗОНИ КХ (13-60 м)", "KG METERBANDEN (13-60 m)", "SW METER BANDS (13-60 m)")
    };
    uint8_t listIdx = fmListPage - 5;
    tftPrint(0, titles[listIdx], 160, 2, ActiveColor, BackgroundColor, 16);
    for (uint8_t row = 0; row < 8; row++) {
      uint8_t idx = 64 + listIdx * 8 + row;
      if (fmStations[idx].freq == 0) break;
      uint16_t y = 22 + row * 23;
      bool sel = (bookSelIdx == row);
      if (sel) { tft.fillRect(2, y, 316, 21, 0x381F); tft.drawRect(2, y, 316, 21, TFT_WHITE); }
      else tft.drawRect(2, y, 316, 21, PrimaryColor);
      tftPrint(-1, fmStations[idx].name, 8, y + 3, sel ? TFT_WHITE : PrimaryColor, sel ? 0x381F : BackgroundColor, 16);
    }
  } else if (fmListPage >= PAGE_GUIDE_START && fmListPage < PAGE_DAVINCI) {
    DrawFullGuidePage(fmListPage - PAGE_GUIDE_START);
  } else if (fmListPage == PAGE_DAVINCI) {
    DrawExtraButtonsPage();
  } else if (fmListPage == PAGE_CALENDAR) {
    DrawCalendarPage();
  } else {
    uint8_t fmP = getActiveFmPages();
    if (fmListPage >= PAGE_MYFM_START && fmListPage < (PAGE_MYFM_START + fmP)) {
      DrawUserFmPage(fmListPage - PAGE_MYFM_START);
    } else if (fmListPage == (PAGE_MYFM_START + fmP)) {
      DrawFmRadarPage();
    } else if (fmListPage == (PAGE_MYFM_START + 1 + fmP)) {
      DrawMultTablePage(0);
    } else if (fmListPage == (PAGE_MYFM_START + 2 + fmP)) {
      DrawMultTablePage(1);
    } else if (fmListPage == (PAGE_MYFM_START + 3 + fmP)) {
      DrawMorsePage();
    } else {
      DrawSeaBattlePage();
    }
  }

  tft.drawRect(2, 213, 98, 25, ActiveColor);
  tftPrint(-1, "< PREV", 22, 218, ActiveColor, BackgroundColor, 16);

  tft.drawRect(105, 213, 110, 25, PrimaryColor);
  char pageBuf[16];
  snprintf(pageBuf, sizeof(pageBuf), "EXIT (%d/%d)", fmListPage + 1, getTotalBookPages());



  tftPrint(-1, pageBuf, 112, 218, PrimaryColor, BackgroundColor, 16);

  tft.drawRect(220, 213, 98, 25, ActiveColor);
  tftPrint(-1, "NEXT >", 242, 218, ActiveColor, BackgroundColor, 16);
}
  volatile bool stopScanFlag = false;
  void IRAM_ATTR Touch_IRQ_Handler();
  void IRAM_ATTR read_encoder();

void setup() {
  WRITE_PERI_REG(RTC_CNTL_BROWN_OUT_REG, 0);
  gpio_set_drive_capability((gpio_num_t) 5, GPIO_DRIVE_CAP_0);
  gpio_set_drive_capability((gpio_num_t) 16, GPIO_DRIVE_CAP_0);
  gpio_set_drive_capability((gpio_num_t) 17, GPIO_DRIVE_CAP_0);
  gpio_set_drive_capability((gpio_num_t) 18, GPIO_DRIVE_CAP_0);
  gpio_set_drive_capability((gpio_num_t) 19, GPIO_DRIVE_CAP_0);
  gpio_set_drive_capability((gpio_num_t) 21, GPIO_DRIVE_CAP_0);
  gpio_set_drive_capability((gpio_num_t) 22, GPIO_DRIVE_CAP_0);
  gpio_set_drive_capability((gpio_num_t) 23, GPIO_DRIVE_CAP_0);

  setupmode = true;
  EEPROM.begin(EE_TOTAL_CNT);
  if (EEPROM.readByte(EE_BYTE_CHECKBYTE) != EE_CHECKBYTE_VALUE) DefaultSettings();
  loadEncThreshold();
  initBatteryTimer();

  frequency = EEPROM.readUInt(EE_UINT16_FREQUENCY_FM);
  frequency_OIRT = EEPROM.readUInt(EE_UINT16_FREQUENCY_OIRT);
  VolSet = EEPROM.readByte(EE_BYTE_VOLSET);
  ConverterSet = EEPROM.readUInt(EE_UINT16_CONVERTERSET);
  LowEdgeSet = EEPROM.readUInt(EE_UINT16_FMLOWEDGESET);
  HighEdgeSet = EEPROM.readUInt(EE_UINT16_FMHIGHEDGESET);
  ContrastSet = EEPROM.readByte(EE_BYTE_CONTRASTSET); if (ContrastSet < 10 || ContrastSet > 100) ContrastSet = 50;
  StereoLevel = EEPROM.readByte(EE_BYTE_STEREOLEVEL);
  bandFM = EEPROM.readByte(EE_BYTE_BANDFM);
  bandAM = EEPROM.readByte(EE_BYTE_BANDAM);
  HighCutLevel = EEPROM.readByte(EE_BYTE_HIGHCUTLEVEL);
  HighCutOffset = EEPROM.readByte(EE_BYTE_HIGHCUTOFFSET);
  LevelOffset = EEPROM.readByte(EE_BYTE_LEVELOFFSET);
  radio.rds.rtbuffer = EEPROM.readByte(EE_BYTE_RTBUFFER);
  edgebeep = EEPROM.readByte(EE_BYTE_EDGEBEEP);
  softmuteam = EEPROM.readByte(EE_BYTE_SOFTMUTEAM);
  softmutefm = EEPROM.readByte(EE_BYTE_SOFTMUTEFM);
  frequency_AM = EEPROM.readUInt(EE_UINT16_FREQUENCY_AM);
  language = EEPROM.readByte(EE_BYTE_LANGUAGE);
  showrdserrors = EEPROM.readByte(EE_BYTE_SHOWRDSERRORS);
  TEF = EEPROM.readByte(EE_BYTE_TEF);
  displayflip = EEPROM.readByte(EE_BYTE_DISPLAYFLIP);
  rotarymode = EEPROM.readByte(EE_BYTE_ROTARYMODE);
  tunemode = EEPROM.readByte(EE_BYTE_TUNEMODE);
  if (tunemode == TUNE_MAN) stepsize = EEPROM.readByte(EE_BYTE_STEPSIZE); else stepsize = 0;
  optenc = EEPROM.readByte(EE_BYTE_OPTENC);
  iMSset = EEPROM.readByte(EE_BYTE_IMSSET);
  EQset = EEPROM.readByte(EE_BYTE_EQSET);
  band = EEPROM.readByte(EE_BYTE_BAND);
  LowLevelSet = EEPROM.readByte(EE_BYTE_LOWLEVELSET);
  memorypos = EEPROM.readByte(EE_BYTE_MEMORYPOS);
  radio.rds.region = EEPROM.readByte(EE_BYTE_REGION);
  radio.underscore = EEPROM.readByte(EE_BYTE_RDS_UNDERSCORE);
  USBmode = EEPROM.readByte(EE_BYTE_USBMODE);
  wifi = EEPROM.readByte(EE_BYTE_WIFI);
  subnetclient = EEPROM.readByte(EE_BYTE_SUBNETCLIENT);
  showSWMIBand = EEPROM.readByte(EE_BYTE_SHOWSWMIBAND);
  radio.rds.filter = EEPROM.readByte(EE_BYTE_RDS_FILTER);
  radio.rds.pierrors = EEPROM.readByte(EE_BYTE_RDS_PIERRORS);
  frequency_LW = EEPROM.readUInt(EE_UINT16_FREQUENCY_LW);
  frequency_MW = EEPROM.readUInt(EE_UINT16_FREQUENCY_MW);
  frequency_SW = EEPROM.readUInt(EE_UINT16_FREQUENCY_SW);
#ifdef HAS_AIR_BAND
  frequency_AIR = EEPROM.readUInt(EE_UINT16_FREQUENCY_AIR);
#endif
  XDRGTK_key = EEPROM.readString(EE_STRING_XDRGTK_KEY);
  RabbitearsUser = EEPROM.readString(EE_STRING_RABBITEARSUSER);
  RabbitearsPassword = EEPROM.readString(EE_STRING_RABBITEARSPASSWORD);
  usesquelch = EEPROM.readByte(EE_BYTE_USESQUELCH);
  showmodulation = EEPROM.readByte(EE_BYTE_SHOWMODULATION);
  amnb = EEPROM.readByte(EE_BYTE_AM_NB);
  fmnb = EEPROM.readByte(EE_BYTE_FM_NB);
  audiomode = EEPROM.readByte(EE_BYTE_AUDIOMODE);
  touchrotating = EEPROM.readByte(EE_BYTE_TOUCH_ROTATING);
  hardwaremodel = EEPROM.readByte(EE_BYTE_HARDWARE_MODEL);
  poweroptions = EEPROM.readByte(EE_BYTE_POWEROPTIONS);
  CurrentTheme = EEPROM.readByte(EE_BYTE_CURRENTTHEME); if (CurrentTheme > 13) { CurrentTheme = 0; EEPROM.writeByte(EE_BYTE_CURRENTTHEME, 0); EEPROM.commit(); }
  fmdefaultstepsize = EEPROM.readByte(EE_BYTE_FMDEFAULTSTEPSIZE);
  screensaverset = EEPROM.readByte(EE_BYTE_SCREENSAVERSET);
  AMLevelOffset = EEPROM.readInt(EE_INT16_AMLEVELOFFSET);
  unit = EEPROM.readByte(EE_BYTE_UNIT);
  af = EEPROM.readByte(EE_BYTE_AF);
  if (af == 2) radio.rds.afreg = true; else radio.rds.afreg = false;
  StereoToggle = EEPROM.readByte(EE_BYTE_STEREO);
  batteryoptions = EEPROM.readByte(EE_BYTE_BATTERY_OPTIONS);
  amcodect = EEPROM.readByte(EE_BYTE_AM_CO_DECT);
  amcodectcount = EEPROM.readByte(EE_BYTE_AM_CO_DECT_COUNT);
  amgain = EEPROM.readByte(EE_BYTE_AM_RF_GAIN);
  radio.rds.sortaf = EEPROM.readByte(EE_BYTE_SORTAF);
  stationlistid = EEPROM.readByte(EE_BYTE_STATIONLISTID);
  fmdeemphasis = EEPROM.readByte(EE_BYTE_FM_DEEMPHASIS);
  BWsetFM = EEPROM.readByte(EE_BYTE_BWSET_FM);
  BWsetAM = EEPROM.readByte(EE_BYTE_BWSET_AM);
  nowToggleSWMIBand = EEPROM.readByte(EE_BYTE_BANDAUTOSW);
  radio.rds.fastps = EEPROM.readByte(EE_BYTE_FASTPS);
  tot = EEPROM.readByte(EE_BYTE_TOT);
  mwstepsize = EEPROM.readByte(EE_BYTE_MWREGION);
#ifdef HAS_AIR_BAND
  airstepsize = EEPROM.readByte(EE_BYTE_AIRSTEPSIZE);
#endif
  spispeed = EEPROM.readByte(EE_BYTE_SPISPEED);
  amscansens = EEPROM.readByte(EE_BYTE_AMSCANSENS);
  fmscansens = EEPROM.readByte(EE_BYTE_FMSCANSENS);
  freqfont = EEPROM.readByte(EE_BYTE_FREQFONT);
  CurrentSkin = EEPROM.readByte(EE_BYTE_SKIN);
  XDRGTKMuteScreen = EEPROM.readByte(EE_BYTE_XDRGTKMUTE);
  fmagc = EEPROM.readByte(EE_BYTE_FMAGC);
  amagc = EEPROM.readByte(EE_BYTE_AMAGC);
  fmsi = EEPROM.readByte(EE_BYTE_FMSI);
  scanstart = EEPROM.readByte(EE_BYTE_SCANSTART);
  scanstop = EEPROM.readByte(EE_BYTE_SCANSTOP);
  scanhold = EEPROM.readByte(EE_BYTE_SCANHOLD);
  scanmem = EEPROM.readByte(EE_BYTE_SCANMEM);
  scancancel = EEPROM.readByte(EE_BYTE_SCANCANCEL);
  scanmute = EEPROM.readByte(EE_BYTE_SCANMUTE);
  autosquelch = EEPROM.readByte(EE_BYTE_AUTOSQUELCH);
  longbandpress = EEPROM.readByte(EE_BYTE_LONGBANDPRESS);
  showclock = EEPROM.readByte(EE_BYTE_SHOWCLOCK);
  showlongps = EEPROM.readByte(EE_BYTE_SHOWLONGPS);
  memstartfreq = EEPROM.readUInt(EE_UINT16_MEMSTARTFREQ);
  memstopfreq = EEPROM.readUInt(EE_UINT16_MEMSTOPFREQ);
  memstartpos = EEPROM.readByte(EE_BYTE_MEMSTARTPOS);
  memstoppos = EEPROM.readByte(EE_BYTE_MEMSTOPPOS);
  mempionly = EEPROM.readByte(EE_BYTE_MEMPIONLY);
  memdoublepi = EEPROM.readByte(EE_BYTE_MEMDOUBLEPI);
  scanholdonsignal = EEPROM.readByte(EE_BYTE_WAITONLYONSIGNAL);
  TouchCalData[0] = EEPROM.readUInt(EE_UINT16_CALTOUCH1);
  TouchCalData[1] = EEPROM.readUInt(EE_UINT16_CALTOUCH2);
  TouchCalData[2] = EEPROM.readUInt(EE_UINT16_CALTOUCH3);
  TouchCalData[3] = EEPROM.readUInt(EE_UINT16_CALTOUCH4);
  TouchCalData[4] = EEPROM.readUInt(EE_UINT16_CALTOUCH5);
  invertdisplay = EEPROM.readByte(EE_BYTE_INVERTDISPLAY);
  NTPoffset = EEPROM.readByte(EE_BYTE_NTPOFFSET);
  autolog = EEPROM.readByte(EE_BYTE_AUTOLOG);
  autoDST = EEPROM.readByte(EE_BYTE_AUTODST);
  clockampm = EEPROM.readByte(EE_BYTE_CLOCKAMPM);
  logcounter = EEPROM.readUInt(EE_UINT16_LOGCOUNTER);
  radio.rds.PICTlock = EEPROM.readUInt(EE_UINT16_PICTLOCK);

#ifdef DYNAMIC_SPI_SPEED
  if (spispeed == SPI_SPEED_DEFAULT) {
    tft.setSPISpeed(SPI_FREQUENCY / 1000000);
  } else if (spispeed == 7) {
    setAutoSpeedSPI();
  } else {
    tft.setSPISpeed(spispeed * 10);
  }
#endif

  LWLowEdgeSet = FREQ_LW_LOW_EDGE_MIN;
  LWHighEdgeSet = FREQ_LW_HIGH_EDGE_MAX;
  MWLowEdgeSet = mwstepsize == false ? FREQ_MW_LOW_EDGE_MIN_9K : FREQ_MW_LOW_EDGE_MIN_10K;
  MWHighEdgeSet = mwstepsize == false ? FREQ_MW_HIGH_EDGE_MAX_9K : FREQ_MW_HIGH_EDGE_MAX_10K;
  SWLowEdgeSet = FREQ_SW_LOW_EDGE_MIN;
  SWHighEdgeSet = FREQ_SW_HIGH_EDGE_MAX;
  LowEdgeOIRTSet = FREQ_FM_OIRT_START;
  HighEdgeOIRTSet = FREQ_FM_OIRT_END;

  for (int i = 0; i < EE_PRESETS_CNT; i++) presets[i].band = EEPROM.readByte(i + EE_PRESETS_BAND_START);
  for (int i = 0; i < EE_PRESETS_CNT; i++) presets[i].frequency = EEPROM.readUInt((i * 4) + EE_PRESETS_FREQUENCY_START);
  for (int i = 0; i < EE_PRESETS_CNT; i++) presets[i].bw = EEPROM.readByte(i + EE_PRESET_BW_START);
  for (int i = 0; i < EE_PRESETS_CNT; i++) presets[i].ms = EEPROM.readByte(i + EE_PRESET_MS_START);

  for (int i = 0; i < EE_PRESETS_CNT; i++) {
    for (int y = 0; y < 9; y++) {
      presets[i].RDSPS[y] = EEPROM.readByte((i * 9) + y + EE_PRESETS_RDSPS_START);
    }
    for (int y = 0; y < 5; y++) {
      presets[i].RDSPI[y] = EEPROM.readByte((i * 5) + y + EE_PRESETS_RDSPI_START);
    }
  }

  if (USBmode) Serial.begin(19200); else Serial.begin(115200);

  if (iMSset && EQset) iMSEQ = 2;
  if (!iMSset && EQset) iMSEQ = 3;
  if (iMSset && !EQset) iMSEQ = 4;
  if (!iMSset && !EQset) iMSEQ = 1;

  switch (band) {
    case BAND_LW:
      frequency_LW = frequency_AM;
      if (stepsize > 3) stepsize = 3;
      break;
    case BAND_MW:
      frequency_MW = frequency_AM;
      if (stepsize > 3) stepsize = 3;
      break;
    case BAND_SW: frequency_SW = frequency_AM; break;
    case BAND_FM:
      if (frequency % 10 != 0) {
        if (fmdefaultstepsize == 1) Round100K(frequency); else Round50K(frequency);
      }
      break;
    case BAND_OIRT:
      if (frequency % FREQ_OIRT_STEP_30K != 2) {
        Round30K(frequency_OIRT);
      }
      break;
  }

  tft.init();
  tft.initDMA();

  doTheme();

  if (displayflip == 0) {
#ifdef ARS
    tft.setRotation(0);
#else
    tft.setRotation(3);
#endif
  } else {
#ifdef ARS
    tft.setRotation(2);
#else
    tft.setRotation(1);
#endif
  }

  tft.invertDisplay(!invertdisplay);

  pinMode(BANDBUTTON, INPUT);
  pinMode(MODEBUTTON, INPUT);
  pinMode(BWBUTTON, INPUT);
  pinMode(ROTARY_BUTTON, INPUT);
  pinMode(ROTARY_PIN_A, INPUT);
  pinMode(ROTARY_PIN_B, INPUT);
  pinMode (STANDBYLED, OUTPUT);
  pinMode(TOUCHIRQ, INPUT);
  pinMode(EXT_IRQ, INPUT_PULLUP);
  digitalWrite(STANDBYLED, HIGH);

  attachInterrupt(digitalPinToInterrupt(TOUCHIRQ), Touch_IRQ_Handler, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ROTARY_PIN_A), read_encoder, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ROTARY_PIN_B), read_encoder, CHANGE);

  tft.setSwapBytes(true);
  tft.fillScreen(BackgroundColor);

  SPIFFS.begin();
  if (!SPIFFS.exists("/logbook.csv")) handleCreateNewLogbook();

  FrequencySprite.createSprite(200, 50);
  FrequencySprite.setTextDatum(TR_DATUM);
  FrequencySprite.setSwapBytes(true);

  RDSSprite.createSprite(165, 19);
  RDSSprite.setTextDatum(TL_DATUM);

  PSSprite.createSprite(150, 32);
  PSSprite.setTextDatum(TL_DATUM);
  PSSprite.setSwapBytes(true);

  SquelchSprite.createSprite(24, 19);
  SquelchSprite.setTextDatum(TL_DATUM);
  SquelchSprite.setSwapBytes(true);

  FullLineSprite.createSprite(308, 19);
  FullLineSprite.setSwapBytes(true);

  OneBigLineSprite.createSprite(270, 30);
  OneBigLineSprite.setSwapBytes(true);

  SignalSprite.createSprite(80, 48);
  SignalSprite.setTextColor(PrimaryColor, PrimaryColorSmooth, false);
  SignalSprite.setTextDatum(TR_DATUM);
  SignalSprite.setSwapBytes(true);

  UpdateFonts(0);

  if (digitalRead(BWBUTTON) == LOW && digitalRead(ROTARY_BUTTON) == HIGH && digitalRead(MODEBUTTON) == HIGH && digitalRead(BANDBUTTON) == HIGH) {
    if (rotarymode == 0) rotarymode = 1; else rotarymode = 0;
    EEPROM.writeByte(EE_BYTE_ROTARYMODE, rotarymode);
    EEPROM.commit();
    analogWrite(CONTRASTPIN, map(ContrastSet, 0, 100, 15, 255));
    Infoboxprint(myLanguage[language][1]);
    tftPrint(0, myLanguage[language][2], 155, 130, ActiveColor, ActiveColorSmooth, 28);
    while (digitalRead(BWBUTTON) == LOW) delay(50);
  }

  if (digitalRead(BWBUTTON) == HIGH && digitalRead(ROTARY_BUTTON) == HIGH && digitalRead(MODEBUTTON) == LOW && digitalRead(BANDBUTTON) == HIGH) {
    if (displayflip == 0) {
      displayflip = 1;
#ifdef ARS
      tft.setRotation(2);
#else
      tft.setRotation(1);
#endif
    } else {
      displayflip = 0;
#ifdef ARS
      tft.setRotation(0);
#else
      tft.setRotation(3);
#endif
    }
    EEPROM.writeByte(EE_BYTE_DISPLAYFLIP, displayflip);
    EEPROM.commit();
    analogWrite(CONTRASTPIN, map(ContrastSet, 0, 100, 15, 255));
    Infoboxprint(myLanguage[language][3]);
    tftPrint(0, myLanguage[language][2], 155, 130, ActiveColor, ActiveColorSmooth, 28);
    while (digitalRead(MODEBUTTON) == LOW) delay(50);
  }

  if (digitalRead(BWBUTTON) == HIGH && digitalRead(ROTARY_BUTTON) == HIGH && digitalRead(MODEBUTTON) == HIGH && digitalRead(BANDBUTTON) == LOW) {
    analogWrite(SMETERPIN, 511);
    analogWrite(CONTRASTPIN, map(ContrastSet, 0, 100, 15, 255));
    Infoboxprint(myLanguage[language][4]);
    tftPrint(0, myLanguage[language][2], 155, 130, ActiveColor, ActiveColorSmooth, 28);
    while (digitalRead(BANDBUTTON) == LOW) delay(50);
    analogWrite(SMETERPIN, 0);
  }

  if (digitalRead(BWBUTTON) == HIGH && digitalRead(ROTARY_BUTTON) == LOW && digitalRead(MODEBUTTON) == HIGH && digitalRead(BANDBUTTON) == HIGH) {
    analogWrite(CONTRASTPIN, map(ContrastSet, 0, 100, 15, 255));
    if (optenc == 0) {
      optenc = 1;
      Infoboxprint(myLanguage[language][6]);
    } else {
      optenc = 0;
      Infoboxprint(myLanguage[language][7]);
    }
    EEPROM.writeByte(EE_BYTE_OPTENC, optenc);
    EEPROM.commit();
    tftPrint(0, myLanguage[language][2], 155, 130, ActiveColor, ActiveColorSmooth, 28);
    while (digitalRead(ROTARY_BUTTON) == LOW) delay(50);
  }

  if (digitalRead(BWBUTTON) == LOW && digitalRead(ROTARY_BUTTON) == LOW && digitalRead(MODEBUTTON) == HIGH && digitalRead(BANDBUTTON) == HIGH) {
    analogWrite(CONTRASTPIN, map(ContrastSet, 0, 100, 15, 255));
    DefaultSettings();
    Infoboxprint(myLanguage[language][66]);
    tftPrint(0, myLanguage[language][2], 155, 130, ActiveColor, ActiveColorSmooth, 28);
    while (digitalRead(ROTARY_BUTTON) == LOW && digitalRead(BWBUTTON) == LOW) delay(50);
    ESP.restart();
  }

  if (digitalRead(BWBUTTON) == LOW && digitalRead(ROTARY_BUTTON) == HIGH && digitalRead(MODEBUTTON) == LOW && digitalRead(BANDBUTTON) == HIGH) {
    analogWrite(CONTRASTPIN, map(ContrastSet, 0, 100, 15, 255));
    Infoboxprint(myLanguage[language][282]);
    tftPrint(0, myLanguage[language][283], 155, 100, ActiveColor, ActiveColorSmooth, 28);
    tft.calibrateTouch(TouchCalData, PrimaryColor, BackgroundColor, 30);
    EEPROM.writeUInt(EE_UINT16_CALTOUCH1, TouchCalData[0]);
    EEPROM.writeUInt(EE_UINT16_CALTOUCH2, TouchCalData[1]);
    EEPROM.writeUInt(EE_UINT16_CALTOUCH3, TouchCalData[2]);
    EEPROM.writeUInt(EE_UINT16_CALTOUCH4, TouchCalData[3]);
    EEPROM.writeUInt(EE_UINT16_CALTOUCH5, TouchCalData[4]);
    EEPROM.commit();
  }

  if (digitalRead(BWBUTTON) == LOW && digitalRead(ROTARY_BUTTON) == HIGH && digitalRead(MODEBUTTON) == HIGH && digitalRead(BANDBUTTON) == LOW) {
    analogWrite(CONTRASTPIN, map(ContrastSet, 0, 100, 15, 255));
    Infoboxprint(myLanguage[language][69]);
    tftPrint(0, myLanguage[language][2], 155, 130, ActiveColor, ActiveColorSmooth, 28);
    invertdisplay = !invertdisplay;
    tft.invertDisplay(!invertdisplay);
    while (digitalRead(BWBUTTON) == LOW && digitalRead(BANDBUTTON) == LOW) delay(50);
    EEPROM.writeByte(EE_BYTE_INVERTDISPLAY, invertdisplay);
    EEPROM.commit();
  }

  tft.setTouch(TouchCalData);

  tft.fillScreen(BackgroundColor);
  tftPrint(0, myLanguage[language][8], 160, 3, PrimaryColor, PrimaryColorSmooth, 28);
  tftPrint(0, "Software " + String(VERSION), 160, 152, PrimaryColor, PrimaryColorSmooth, 16);

  tft.fillRect(120, 230, 16, 6, GreyoutColor);
  tft.fillRect(152, 230, 16, 6, GreyoutColor);
  tft.fillRect(184, 230, 16, 6, GreyoutColor);

  tft.pushImage (78, 34, 163, 84, openradiologo);
  tft.drawBitmap(130, 124, TEFLogo, 59, 23, ActiveColor);

  for (int x = 0; x <= ContrastSet; x++) {
    analogWrite(CONTRASTPIN, map(x, 0, 100, 15, 255));
    delay(30);
  }

  tft.fillRect(120, 230, 16, 6, PrimaryColor);

  TEF = EEPROM.readByte(EE_BYTE_TEF);

  if (TEF != 102 && TEF != 205) SetTunerPatch();

  radio.init(TEF);
  uint16_t device;
  uint16_t hw;
  uint16_t sw;

  radio.getIdentification(device, hw, sw);
  if (TEF != (highByte(hw) * 100 + highByte(sw))) SetTunerPatch();

  if (lowByte(device) == 14) {
    fullsearchrds = false;
    fmsi = false;
    chipmodel = 0;
    tft.fillRect(152, 230, 16, 6, PrimaryColor);
    tftPrint(0, "TEF6686 Lithio", 160, 172, ActiveColor, ActiveColorSmooth, 28);
  } else if (lowByte(device) == 1) {
    fullsearchrds = true;
    chipmodel = 1;
    tft.fillRect(152, 230, 16, 6, PrimaryColor);
    tftPrint(0, "TEF6687 Lithio FMSI", 160, 172, ActiveColor, ActiveColorSmooth, 28);
  } else if (lowByte(device) == 9) {
    fullsearchrds = false;
    chipmodel = 2;
    fmsi = false;
    tft.fillRect(152, 230, 16, 6, PrimaryColor);
    tftPrint(0, "TEF6688 Lithio DR", 160, 172, ActiveColor, ActiveColorSmooth, 28);
  } else if (lowByte(device) == 3) {
    fullsearchrds = true;
    chipmodel = 3;
    tft.fillRect(152, 230, 16, 6, PrimaryColor);
    tftPrint(0, "TEF6689 Lithio FMSI DR", 160, 172, ActiveColor, ActiveColorSmooth, 28);
  } else {
    tftPrint(0, myLanguage[language][9], 160, 172, SignificantColor, SignificantColorSmooth, 28);
    tft.fillRect(152, 230, 16, 6, SignificantColor);
    while (true);
    for (;;);
  }
  tftPrint(0, "Patch: v" + String(TEF), 160, 202, ActiveColor, ActiveColorSmooth, 28);

  Wire.beginTransmission(0x20);
  Wire.write(0x06);
  Wire.write(0xFF);
  Wire.write(0xFF);
  Wire.endTransmission();

  if (analogRead(BATTERY_PIN) < 200) batterydetect = false;

  if (wifi) {
    tryWiFi();
    tft.fillRect(184, 230, 16, 6, PrimaryColor);
    delay(2000);
  } else {
    Server.end();
    Udp.stop(); WiFi.disconnect(true); WiFi.mode(WIFI_OFF);
    tft.fillRect(184, 230, 16, 6, SignificantColor);
  }
  delay(1500);

  radio.setVolume(VolSet);
  radio.setOffset(LevelOffset);
  radio.setAMOffset(AMLevelOffset);
  if (band > BAND_GAP && band != BAND_AIR) {
    radio.setAMCoChannel(amcodect, amcodectcount);
    radio.setAMAttenuation(amgain);
  }
  radio.setStereoLevel(StereoLevel);
  radio.setHighCutLevel(HighCutLevel);
  radio.setHighCutOffset(HighCutOffset);
  radio.clearRDS(fullsearchrds);
  radio.setMute();
  if (!StereoToggle) radio.setMono(true);
  radio.setSoftmuteFM(softmutefm);
  radio.setSoftmuteAM(softmuteam);
  radio.setAMNoiseBlanker(amnb);
  radio.setFMNoiseBlanker(fmnb);
  radio.setAudio(audiomode);
  radio.setDeemphasis(fmdeemphasis);
  radio.setAGC(fmagc);
  radio.setAMAGC(amagc);
  if (fmsi) radio.setFMSI(2); else radio.setFMSI(1);
  LowLevelInit = true;

  if (ConverterSet >= 200) {
    Wire.beginTransmission(0x12);
    Wire.write(ConverterSet >> 8);
    Wire.write(ConverterSet & (0xFF));
    Wire.endTransmission();
  }
  // === ПРИВЕТСТВЕННОЕ ОКНО КАСТОМНОГО МОДА MOD 27 ===
  tft.fillScreen(BackgroundColor);
  tft.drawRoundRect(2, 2, 316, 236, 6, 0xFEA0);
  tft.drawRoundRect(4, 4, 312, 232, 4, 0x9B20);

  tftPrint(0, "TEF6686 - PE5PVB v2.20", 160, 12, 0xFEA0, BackgroundColor, 16);
  tftPrint(0, tr3("МОДИФІКАЦІЯ - АВС", "MODIFICATIE - ABC", "MODIFICATION - ABC"), 160, 34, 0xFFDF, BackgroundColor, 16);

  int px = 40, py = 68;
  tft.fillCircle(px, py + 14, 15, ActiveColor);
  tft.fillCircle(px, py + 14, 9, 0xFEA0);
  tft.fillRect(px - 16, py + 14, 32, 17, BackgroundColor);
  tft.drawLine(px - 15, py + 14, px + 15, py + 14, PrimaryColor);
  tft.drawLine(px, py - 1, px - 5, py + 14, BackgroundColor);
  tft.drawLine(px, py - 1, px + 5, py + 14, BackgroundColor);
  tft.drawLine(px - 14, py + 14, px - 5, py + 34, PrimaryColor);
  tft.drawLine(px - 5,  py + 14, px - 2, py + 34, PrimaryColor);
  tft.drawLine(px + 5,  py + 14, px + 2, py + 34, PrimaryColor);
  tft.drawLine(px + 14, py + 14, px + 5, py + 34, PrimaryColor);
  tft.fillRect(px - 7, py + 34, 15, 11, 0xFEA0);
  tft.drawRect(px - 7, py + 34, 15, 11, PrimaryColor);
  tft.drawFastVLine(px, py + 34, 11, TFT_RED);
  tft.drawFastHLine(px - 7, py + 39, 15, TFT_RED);
  tft.drawCircle(px - 2, py + 32, 2, TFT_RED);
  tft.drawCircle(px + 2, py + 32, 2, TFT_RED);
  tftPrint(0, "MOD 27", px, py + 51, 0xFEA0, BackgroundColor, 16);

  tftPrint(0, tr3("DX - ЕКО 240/80 МГц", "DX - ECO 240/80 MHz", "DX - ECO 240/80 MHz"), 160, 86, 0xFEA0, BackgroundColor, 16);
  tftPrint(0, "FreeRTOS NOR Flash", 160, 118, ActiveColor, BackgroundColor, 16);
  

  int cx = 280, cy = 108;
  tft.drawCircle(cx, cy, 20, 0x9B20);
  tft.fillTriangle(cx, cy, cx - 14, cy - 14, cx - 4, cy, PrimaryColor);
  tft.fillTriangle(cx, cy, cx - 14, cy - 14, cx, cy - 4, 0xFEA0);
  tft.fillTriangle(cx, cy, cx + 14, cy - 14, cx, cy - 4, PrimaryColor);
  tft.fillTriangle(cx, cy, cx + 14, cy - 14, cx + 4, cy, 0xFEA0);
  tft.fillTriangle(cx, cy, cx + 14, cy + 14, cx + 4, cy, PrimaryColor);
  tft.fillTriangle(cx, cy, cx + 14, cy + 14, cx, cy + 4, 0xFEA0);
  tft.fillTriangle(cx, cy, cx - 14, cy + 14, cx, cy + 4, PrimaryColor);
  tft.fillTriangle(cx, cy, cx - 14, cy + 14, cx - 4, cy, 0xFEA0);
  tft.fillTriangle(cx, cy - 23, cx - 5, cy, cx, cy, TFT_RED);
  tft.fillTriangle(cx, cy - 23, cx + 5, cy, cx, cy, 0xFEA0);
  tft.fillTriangle(cx, cy + 23, cx - 5, cy, cx, cy, PrimaryColor);
  tft.fillTriangle(cx, cy + 23, cx + 5, cy, cx, cy, 0xFEA0);
  tft.fillTriangle(cx - 23, cy, cx, cy - 5, cx, cy, PrimaryColor);
  tft.fillTriangle(cx - 23, cy, cx, cy + 5, cx, cy, 0xFEA0);
  tft.fillTriangle(cx + 23, cy, cx, cy - 5, cx, cy, PrimaryColor);
  tft.fillTriangle(cx + 23, cy, cx, cy + 5, cx, cy, 0xFEA0);
  tft.fillCircle(cx, cy, 2, TFT_WHITE);
  tftPrint(0, "N", cx, cy - 39, TFT_RED, BackgroundColor, 16);

  tft.drawRoundRect(30, 178, 260, 16, 3, 0xFEA0);
  tft.fillRoundRect(33, 181, 254, 10, 2, 0xFEA0);
  char batBootStr[72];
  if (batPrevSec >= 60) {
    snprintf(batBootStr, sizeof(batBootStr), tr3("Минула робота АКБ: %lu год %02lu хв", "Vorige accutijd: %lu u %02lu m", "Last battery run: %lu h %02lu m"), batPrevSec / 3600UL, (batPrevSec % 3600UL) / 60UL);
  } else {
    snprintf(batBootStr, sizeof(batBootStr), tr3("Тест АКБ готовий - Запуск...", "Accutest gereed - Start...", "Battery test ready - Starting..."));
  }
  tftPrint(0, batBootStr, 160, 204, 0xFEA0, BackgroundColor, 16);

  PlayJumpSound();
  delay(700);
  tft.fillScreen(BackgroundColor);
  BuildDisplay();
  SelectBand();
  if (tunemode == TUNE_MEM) DoMemoryPosTune();

  setupmode = false;

  //if (edgebeep) radio.tone(50, -5, 2000);
  if (!usesquelch) radio.setUnMute();

  if (screensaverset) {
    ScreensaverTimerInit();
    ScreensaverTimerSet(screensaverOptions[screensaverset]);
  }

  tottimer = millis();
}

int16_t lastRetroX = -1;

int16_t calcRetroX() {
  if (band == BAND_LW) {
    long f = constrain((long)frequency_AM, 144L, 513L);
    return 6 + (int16_t)((f - 144L) * 307L / (513L - 144L));
  } else if (band == BAND_MW) {
    long f = constrain((long)frequency_AM, 522L, 1710L);
    return 6 + (int16_t)((f - 522L) * 307L / (1710L - 522L));
  } else if (band == BAND_SW) {
    long f = constrain((long)frequency_AM, 2300L, 27000L);
    return 6 + (int16_t)((f - 2300L) * 307L / (27000L - 2300L));
  }
  return -1;
}

void DrawRetroScale(bool fullRedraw = true) {
  if (band != BAND_SW && band != BAND_LW && band != BAND_MW) return;
  int16_t rx = calcRetroX();
  int16_t prevX = lastRetroX;
  if (fullRedraw || prevX < 0) {
    tft.fillRect(0, 179, 320, 61, BackgroundColor);
  } else if (rx != prevX) {
    if (rx > prevX) {
      int16_t x0 = max((int16_t)0, (int16_t)(prevX - 1));
      int16_t w0 = min((int16_t)(rx - prevX), (int16_t)(320 - x0));
      if (w0 > 0) tft.fillRect(x0, 180, w0, 59, BackgroundColor);
    } else {
      int16_t x0 = max((int16_t)0, (int16_t)(rx + 2));
      int16_t w0 = min((int16_t)(prevX - rx), (int16_t)(320 - x0));
      if (w0 > 0) tft.fillRect(x0, 180, w0, 59, BackgroundColor);
    }
  } else {
    int16_t x0 = max((int16_t)0, (int16_t)(lastRetroX - 6));
    int16_t w0 = min((int16_t)(320 - x0), (int16_t)13);
    tft.fillRect(x0, 178, w0, 62, BackgroundColor);
  }
  tft.drawLine(0, 179, 319, 179, FrameColor);

  if (band == BAND_SW) {
    tft.drawRect(2, 180, 116, 17, PrimaryColor);
    tftPrint(-1, (strcmp(myLanguage[language][0], "Українська") == 0 ? tr3("МАЯК 4996", "BAKEN 4996", "BEACON 4996") : (strcmp(myLanguage[language][0], "Nederlands") == 0 ? "BAKEN 4996" : "BCN 4996")), 16, 181, PrimaryColor, BackgroundColor, 16);
    tft.drawRect(122, 180, 197, 17, PrimaryColor);
    tftPrint(-1, (strcmp(myLanguage[language][0], "Українська") == 0 ? tr3("5900-6200 НІЧ", "5900-6200 NACHT", "5900-6200 NIGHT") : (strcmp(myLanguage[language][0], "Nederlands") == 0 ? "5900-6200 NACHT" : "5900-6200 NIGHT")), 156, 181, PrimaryColor, BackgroundColor, 16);

    tft.drawRect(2, 200, 116, 17, PrimaryColor);
    tftPrint(-1, (strcmp(myLanguage[language][0], "Українська") == 0 ? tr3("МАЯК 9996", "BAKEN 9996", "BEACON 9996") : (strcmp(myLanguage[language][0], "Nederlands") == 0 ? "BAKEN 9996" : "BCN 9996")), 16, 201, PrimaryColor, BackgroundColor, 16);
    tft.drawRect(122, 200, 134, 17, PrimaryColor);
    tftPrint(-1, "9400-9900 00-24", 126, 201, PrimaryColor, BackgroundColor, 16);
    tft.drawRect(260, 200, 59, 17, PrimaryColor);
    tftPrint(-1, "11800", 268, 201, PrimaryColor, BackgroundColor, 16);

    tft.drawRect(2, 220, 116, 19, PrimaryColor);
    tftPrint(-1, (strcmp(myLanguage[language][0], "Українська") == 0 ? tr3("МАЯК 14996", "BAKEN 14996", "BEACON 14996") : (strcmp(myLanguage[language][0], "Nederlands") == 0 ? "BAKEN 14996" : "BCN 14996")), 12, 221, PrimaryColor, BackgroundColor, 16);
    tft.drawRect(122, 220, 134, 19, PrimaryColor);
    tftPrint(-1, (strcmp(myLanguage[language][0], "Українська") == 0 ? tr3("15100-15800 ДЕНЬ", "15100-15800 DAG", "15100-15800 DAY") : (strcmp(myLanguage[language][0], "Nederlands") == 0 ? "15100-15800 DAG" : "15100-15800 DAY")), 126, 221, PrimaryColor, BackgroundColor, 16);
    tft.drawRect(260, 220, 59, 19, TFT_YELLOW);
    tftPrint(-1, (strcmp(myLanguage[language][0], "Українська") == 0 ? tr3("ДАЛІ >>", "VERDER >>", "NEXT >>") : (strcmp(myLanguage[language][0], "Nederlands") == 0 ? "VERDER>" : "NEXT >>")), 264, 221, TFT_YELLOW, BackgroundColor, 16);
  } else if (band == BAND_LW) {
    tft.drawRect(2, 180, 76, 17, PrimaryColor);
    tftPrint(-1, "RO 153", 14, 181, PrimaryColor, BackgroundColor, 16);
    tft.drawRect(81, 180, 76, 17, PrimaryColor);
    tftPrint(-1, "PL 225", 93, 181, PrimaryColor, BackgroundColor, 16);
    tft.drawRect(160, 180, 76, 17, PrimaryColor);
    tftPrint(-1, "NAV 490", 168, 181, PrimaryColor, BackgroundColor, 16);
    tft.drawRect(240, 180, 79, 17, PrimaryColor);
    tftPrint(-1, "NAV 518", 249, 181, PrimaryColor, BackgroundColor, 16);

    tftPrint(0, "ABC DX EDITION  •  SKYWAVE-DX", 160, 203, PrimaryColor, BackgroundColor, 16);
    tftPrint(0, (strcmp(myLanguage[language][0], "Українська") == 0 ? "144 - 513 kHz  •  ДОВГІ ХВИЛІ (LW)" : (strcmp(myLanguage[language][0], "Nederlands") == 0 ? "144 - 513 kHz  •  LANGE GOLF (LW)" : "144 - 513 kHz  •  LONG WAVE (LW)")), 160, 222, TFT_WHITE, BackgroundColor, 16);
  } else if (band == BAND_MW) {
    tft.drawRect(2, 180, 76, 17, PrimaryColor);
    tftPrint(-1, "RO 558", 14, 181, PrimaryColor, BackgroundColor, 16);
    tft.drawRect(81, 180, 76, 17, PrimaryColor);
    tftPrint(-1, "RO 630", 93, 181, PrimaryColor, BackgroundColor, 16);
    tft.drawRect(160, 180, 76, 17, PrimaryColor);
    tftPrint(-1, "CZ 639", 172, 181, PrimaryColor, BackgroundColor, 16);
    tft.drawRect(240, 180, 79, 17, PrimaryColor);
    tftPrint(-1, "RO 756", 253, 181, PrimaryColor, BackgroundColor, 16);

    tft.drawRect(2, 200, 76, 17, PrimaryColor);
    tftPrint(-1, "ES 774", 14, 201, PrimaryColor, BackgroundColor, 16);
    tft.drawRect(81, 200, 76, 17, PrimaryColor);
    tftPrint(-1, "RO 855", 93, 201, PrimaryColor, BackgroundColor, 16);
    tft.drawRect(160, 200, 76, 17, PrimaryColor);
    tftPrint(-1, "RO 909", 172, 201, PrimaryColor, BackgroundColor, 16);
    tft.drawRect(240, 200, 79, 17, PrimaryColor);
    tftPrint(-1, "MD 999", 253, 201, PrimaryColor, BackgroundColor, 16);

    tft.drawRect(2, 220, 76, 19, PrimaryColor);
    tftPrint(-1, "RO 1152", 10, 221, PrimaryColor, BackgroundColor, 16);
    tft.drawRect(81, 220, 76, 19, PrimaryColor);
    tftPrint(-1, "HU 1188", 89, 221, PrimaryColor, BackgroundColor, 16);
    tft.drawRect(160, 220, 76, 19, PrimaryColor);
    tftPrint(-1, "RO 1458", 168, 221, PrimaryColor, BackgroundColor, 16);
    tft.drawRect(240, 220, 79, 19, TFT_YELLOW);
    tftPrint(-1, (strcmp(myLanguage[language][0], "Українська") == 0 ? tr3("ДАЛІ >>", "VERDER >>", "NEXT >>") : (strcmp(myLanguage[language][0], "Nederlands") == 0 ? "VERDER>" : "NEXT >>")), 253, 221, TFT_YELLOW, BackgroundColor, 16);
  }

  lastRetroX = rx;
  if (rx >= 0) {
    tft.fillRect(rx - 1, 180, 3, 59, TFT_RED);
    tft.drawFastVLine(rx, 180, 59, TFT_YELLOW);
  }
}

bool cpuEco80 = false;
bool vfoDialActive = false;
bool vfoVolMode = false;
int16_t emgVolVal = 75;
int16_t vfoWheelAngle = 0;
uint32_t vfoLastSignalMs = 0;

void applyEmergencyVolume() {
  int8_t dbOffset = (emgVolVal <= 100) ? (int8_t)(((emgVolVal - 100) * 36) / 100) : (int8_t)(emgVolVal - 100);
  int16_t finalDb = (int16_t)VolSet + dbOffset;
  if (finalDb > 10) finalDb = 10;
  if (finalDb < -60) finalDb = -60;
  radio.setVolume((int8_t)finalDb);
}

void drawVfoSignalOnly() {
  tft.fillRect(216, 33, 80, 26, 0x1880);
  char sStr[24];
  snprintf(sStr, sizeof(sStr), "%d.%d dB", SStatus / 10, abs(SStatus % 10));
  tftPrint(1, sStr, 292, 39, 0x07E0, 0x1880, 16);
}

void drawVfoHeader() {
  tft.fillRect(24, 32, 192, 28, 0x1880);
  char fStr[32];
  if (band == BAND_FM) snprintf(fStr, sizeof(fStr), "%d.%02d MHz", frequency / 100, frequency % 100);
  else if (band == BAND_OIRT) snprintf(fStr, sizeof(fStr), "%d.%02d MHz", frequency_OIRT / 100, frequency_OIRT % 100);
  else snprintf(fStr, sizeof(fStr), "%u kHz", frequency_AM);
  tftPrint(-1, fStr, 30, 34, 0xFEA0, 0x1880, 28);
  drawVfoSignalOnly();
}

void drawVfoWheel() {
  int cx = 160, cy = 122, r = 46;
  tft.fillCircle(cx, cy, r + 2, 0x1040);
  if (!vfoVolMode) {
    tft.fillCircle(cx, cy, r, 0x2920);
    tft.drawCircle(cx, cy, r, 0xFEA0);
    tft.drawCircle(cx, cy, r - 1, 0xFEA0);
    tft.drawCircle(cx, cy, r - 4, 0x9B20);
    for (int a = 0; a < 360; a += 30) {
      float rad = (a + vfoWheelAngle) * 0.0174533f;
      tft.drawLine(cx + cosf(rad) * (r - 10), cy + sinf(rad) * (r - 10), cx + cosf(rad) * (r - 4), cy + sinf(rad) * (r - 4), 0xCE59);
    }
    float mRad = (vfoWheelAngle - 90) * 0.0174533f;
    int mx = cx + cosf(mRad) * (r - 15), my = cy + sinf(mRad) * (r - 15);
    tft.fillCircle(mx, my, 5, 0xFFE0); tft.drawCircle(mx, my, 5, TFT_WHITE);
    tft.fillCircle(cx, cy, 18, 0x1880); tft.drawCircle(cx, cy, 18, 0x05FF);
    tftPrint(0, "VOL", cx, cy - 7, 0x05FF, 0x1880, 16);
  } else {
    bool isBoost = (emgVolVal > 100);
    uint16_t rimCol = isBoost ? TFT_RED : 0x05FF;
    uint16_t diskBg = isBoost ? 0x3000 : 0x0192;
    tft.fillCircle(cx, cy, r, diskBg);
    tft.drawCircle(cx, cy, r, rimCol); tft.drawCircle(cx, cy, r - 1, rimCol); tft.drawCircle(cx, cy, r - 2, rimCol);
    tft.drawCircle(cx, cy, r - 5, isBoost ? 0xF800 : 0x07FF);
    if (!isBoost) {
      char vBuf[12]; snprintf(vBuf, sizeof(vBuf), "%d%%", emgVolVal);
      tftPrint(0, vBuf, cx, cy - 16, TFT_WHITE, diskBg, 28);
      tftPrint(0, tr3("ЗВУК", "GELUID", "VOL"), cx, cy + 14, 0x07FF, diskBg, 16);
    } else {
      tftPrint(0, "100%", cx, cy - 28, 0xFFE0, diskBg, 16);
      char bBuf[12]; snprintf(bBuf, sizeof(bBuf), "+%d", emgVolVal - 100);
      tftPrint(0, bBuf, cx, cy - 11, TFT_RED, diskBg, 28);
      tftPrint(0, "dB", cx, cy + 18, TFT_WHITE, diskBg, 16);
    }
  }
}
void drawVfoDial() {
  const uint16_t DV_BG = 0x1040, DV_GOLD = 0xFEA0, DV_BRONZE = 0x9B20, DV_CYAN = 0x05FF;
  tft.fillRect(0, 0, 320, 240, DV_BG);
  tft.drawRoundRect(0, 0, 320, 240, 6, DV_GOLD);
  tft.drawRoundRect(2, 2, 316, 236, 4, DV_BRONZE);
  tft.fillCircle(6, 6, 2, DV_GOLD); tft.fillCircle(313, 6, 2, DV_GOLD);
  tft.fillCircle(6, 233, 2, DV_GOLD); tft.fillCircle(313, 233, 2, DV_GOLD);
  if (!vfoVolMode) tftPrint(0, tr3("ПРОГРАМНИЙ ВАЛКОДЕР", "VIRTUELE AFSTEMKNOP", "VIRTUAL VFO DIAL"), 160, 8, DV_GOLD, DV_BG, 16);
  else tftPrint(0, tr3("ЦИФРОВА ГУЧНІСТЬ", "DIGITAAL VOLUME", "DIGITAL VOLUME"), 160, 8, (emgVolVal > 100) ? TFT_RED : DV_CYAN, DV_BG, 16);
  tft.fillRoundRect(12, 28, 296, 34, 5, 0x1880); tft.drawRoundRect(12, 28, 296, 34, 5, DV_GOLD);
  drawVfoHeader();
  tft.fillRoundRect(12, 74, 90, 42, 6, 0x0190); tft.drawRoundRect(12, 74, 90, 42, 6, DV_CYAN); tftPrint(0, "<< -10", 57, 87, DV_CYAN, 0x0190, 16);
  tft.fillRoundRect(12, 124, 90, 42, 6, 0x0190); tft.drawRoundRect(12, 124, 90, 42, 6, DV_CYAN); tftPrint(0, "< -1", 57, 137, TFT_WHITE, 0x0190, 16);
  tft.fillRoundRect(218, 74, 90, 42, 6, 0x0240); tft.drawRoundRect(218, 74, 90, 42, 6, 0x07E0); tftPrint(0, "+10 >>", 263, 87, 0x07E0, 0x0240, 16);
  tft.fillRoundRect(218, 124, 90, 42, 6, 0x0240); tft.drawRoundRect(218, 124, 90, 42, 6, 0x07E0); tftPrint(0, "+1 >", 263, 137, TFT_WHITE, 0x0240, 16);
  drawVfoWheel();
  tft.fillRoundRect(12, 182, 102, 42, 6, 0x2920); tft.drawRoundRect(12, 182, 102, 42, 6, DV_GOLD); tftPrint(0, tr3("ЧАСТОТА", "FREQ", "FREQ"), 63, 195, DV_GOLD, 0x2920, 16);
  uint16_t midBg = vfoVolMode ? 0x0192 : 0x1880; uint16_t midBrd = vfoVolMode ? DV_CYAN : DV_GOLD;
  tft.fillRoundRect(122, 182, 96, 42, 6, midBg); tft.drawRoundRect(122, 182, 96, 42, 6, midBrd);
  tftPrint(0, vfoVolMode ? "NORM" : tr3("КРОК", "STAP", "STEP"), 170, 195, vfoVolMode ? TFT_WHITE : DV_CYAN, midBg, 16);
  tft.fillRoundRect(226, 182, 82, 42, 6, 0x0260); tft.drawRoundRect(226, 182, 82, 42, 6, 0x07E0); tftPrint(0, "OK", 267, 195, TFT_WHITE, 0x0260, 16);
}
void toggleVfoVolMode() { vfoVolMode = !vfoVolMode; drawVfoDial(); }
void openVfoDial() { vfoDialActive = true; vfoVolMode = false; drawVfoDial(); }
void closeVfoDial() { vfoDialActive = false; vfoVolMode = false; tft.fillScreen(BackgroundColor); lastDrawnBand = 255; BuildDisplay(); SelectBand(); ShowFreq(0); ScreensaverTimerRestart(); }

void stepVfoDial(int steps) {
  tottimer = millis();
  if (screensavertriggered) WakeToSleep(false);
  if (steps == 0) return;
  if (vfoVolMode) {
    bool wasBoost = (emgVolVal > 100);
    if (emgVolVal >= 100 && steps > 0) emgVolVal += (steps >= 10) ? 1 : steps;
    else if (emgVolVal > 100 && steps < 0) emgVolVal += (steps <= -10) ? -1 : steps;
    else { emgVolVal += steps; if (emgVolVal > 100 && steps >= 10) emgVolVal = 100; }
    if (emgVolVal < 0) emgVolVal = 0;
    if (emgVolVal > 110) emgVolVal = 110;
    applyEmergencyVolume();
    bool nowBoost = (emgVolVal > 100);
    if (wasBoost != nowBoost) {
      tft.fillRect(36, 6, 248, 20, 0x1040);
      tftPrint(0, tr3("ЦИФРОВА ГУЧНІСТЬ", "DIGITAAL VOLUME", "DIGITAL VOLUME"), 160, 8, nowBoost ? TFT_RED : 0x05FF, 0x1040, 16);
    }
    drawVfoWheel();
    ScreensaverTimerRestart();
    return;
  }
  uint8_t prevMode = tunemode; tunemode = TUNE_MAN;
  for (int i = 0; i < abs(steps); i++) { if (steps > 0) TuneUp(); else TuneDown(); }
  tunemode = prevMode;
  vfoWheelAngle = (vfoWheelAngle + steps * 18 + 3600) % 360;
  StoreFrequency();
  if (XDRGTKUSB || XDRGTKTCP) {
    if (band == BAND_FM) DataPrint("M0\nT" + String(frequency * 10) + "\n");
    else if (band == BAND_OIRT) DataPrint("M0\nT" + String(frequency_OIRT * 10) + "\n");
    else DataPrint("M1\nT" + String(frequency_AM) + "\n");
  }
  drawVfoHeader(); drawVfoWheel(); ScreensaverTimerRestart();
}
bool bandPopupActive = false;
uint8_t bandPopupIdx = 0;
extern bool pinLockActive;
extern bool freqPadActive;
void drawBookOrEcoIcon(bool eco) {
  if (menu || BWtune || fmListOpen || advancedRDS || afscreen || keypadtimer || freqPadActive || pinLockActive || bandPopupActive || vfoDialActive) return;
  uint16_t tx = (band < BAND_GAP) ? 305 : 102;
  uint16_t ty = (band < BAND_GAP) ? 222 : 161;
  tft.fillRect(tx - 1, ty, 13, 15, BackgroundColor);
  if (eco) {
    tft.drawRoundRect(tx, ty + 2, 11, 11, 3, TFT_GREEN);
    tft.drawLine(tx + 6, ty + 4, tx + 3, ty + 7, TFT_GREEN);
    tft.drawLine(tx + 3, ty + 7, tx + 7, ty + 7, TFT_GREEN);
    tft.drawLine(tx + 7, ty + 7, tx + 4, ty + 10, TFT_GREEN);
  } else {
    tft.drawRect(tx, ty + 2, 11, 11, TFT_YELLOW);
    tft.drawLine(tx + 5, ty + 2, tx + 5, ty + 12, TFT_YELLOW);
    tft.drawLine(tx + 2, ty + 5, tx + 3, ty + 5, TFT_YELLOW);
    tft.drawLine(tx + 2, ty + 8, tx + 3, ty + 8, TFT_YELLOW);
    tft.drawLine(tx + 7, ty + 5, tx + 8, ty + 5, TFT_YELLOW);
    tft.drawLine(tx + 7, ty + 8, tx + 8, ty + 8, TFT_YELLOW);
  }
}

void loop() {
  // === ФОНОВИЙ ЛІЧИЛЬНИК ЧАСУ РОБОТИ АКБ (збереження в NVS раз на 60 с + живі секунди) ===
  static uint32_t lastBatUiTickMs = 0;
  batCurSec = (millis() - batTestStartMs) / 1000UL;
  if (millis() - batLastSaveMs >= 60000UL) {
    saveBatteryTimerNow();
  }
  if (fmListOpen && fmListPage == PAGE_DAVINCI && batPopupOpen && (millis() - lastBatUiTickMs >= 1000UL)) {
    lastBatUiTickMs = millis();
    char bLive[64];
    snprintf(bLive, sizeof(bLive), tr3("Зараз працює: %lu год %02lu хв %02lu с   ", "Actieve tijd: %lu u %02lu m %02lu s   ", "Current run: %lu h %02lu m %02lu s   "), batCurSec / 3600UL, (batCurSec % 3600UL) / 60UL, batCurSec % 60UL);
    tft.fillRect(22, 62, 284, 20, 0x1880); tftPrint(-1, bLive, 24, 64, 0xFFDF, 0x1880, 16);
  }
  // === АДАПТИВНИЙ РОЗУМНИЙ ЕКО-ДИСПЕТЧЕР (240 МГц під навантаженням <-> 80 МГц у спокої) ===
  static uint32_t lastUserActMs = 0;
  static bool ecoDrawnSync = false;

  bool canShowEco = (!menu && !BWtune && !fmListOpen && !advancedRDS && !afscreen && !keypadtimer && !freqPadActive && !pinLockActive && !bandPopupActive && !vfoDialActive);
  if (canShowEco && !ecoDrawnSync) {
    drawBookOrEcoIcon(cpuEco80);
    ecoDrawnSync = true;
  } else if (!canShowEco) {
    ecoDrawnSync = false;
  }

  // Перевіряємо, чи потрібні системі ресурси 240 МГц прямо зараз
  bool busyNow = (rotary != 0 || seek || scandxmode ||
                  digitalRead(BANDBUTTON) == LOW || digitalRead(ROTARY_BUTTON) == LOW ||
                  digitalRead(MODEBUTTON) == LOW || digitalRead(BWBUTTON) == LOW ||
                  (fmListOpen && ((fmListPage >= 1 && fmListPage <= 4) || fmListPage == PAGE_MYFM_START + 4 + getActiveFmPages() || fmListPage == PAGE_MYFM_START + getActiveFmPages())));

  if (millis() < 2500UL || busyNow) {
    lastUserActMs = millis();
    if (cpuEco80) {
      setCpuFrequencyMhz(240);
      cpuEco80 = false;
      drawBookOrEcoIcon(false);
    }
  } else if (!cpuEco80 && (millis() - lastUserActMs >= 1200UL)) {
    setCpuFrequencyMhz(80);
    cpuEco80 = true;
    drawBookOrEcoIcon(true);
  }
  if (fmListOpen && fmListPage == (PAGE_MYFM_START + 4 + getActiveFmPages()) && sbState == 1) AnimateSeaVictory();    


  if (wifi && !menu) {
    webserver.handleClient();

    if (millis() >= udplogtimer + 500) {
      sendUDPlog();
      udplogtimer = millis();
    }

    if (millis() >= NTPtimer + 1800000) {
      NTPupdate();
      NTPtimer = millis();
    }
  }

  if (hardwaremodel == PORTABLE_TOUCH_ILI9341 && touch_detect) {
    if (tft.getTouchRawZ() > 100) {  // Check if the touch is active
      uint16_t x, y;
      tft.getTouch(&x, &y);
      if (x > 0 || y > 0) {
        if (!firstTouchHandled) {
          // Handle the initial touch event immediately
          doTouchEvent(x, y);
          firstTouchHandled = true;  // Mark the first touch as handled
          lastTouchTime = millis(); // Start tracking the time for the delay
        } else if (touchrepeat) {
          // Check if the initial 0.5-second delay has passed
          if (vfoDialActive || millis() - lastTouchTime >= 500) {
            // Repeat the touch action continuously without delay
            doTouchEvent(x, y);
          }
        }
      }
    } else {
      // Touch has been released
      firstTouchHandled = false;  // Reset the first touch flag
      touch_detect = false;       // Reset the touch detection flag
    }
  }
  extern void handlePinEncoder(int dir, bool pressBtn, bool backBtn, bool exitBtn);
  extern void handleFreqPadEncoder(int dir, bool pressBtn, bool backBtn, bool exitBtn);

  if (fmListOpen) {
    if (fmListPage == 1) DrawLavaScreen(false);
    else if (fmListPage == 2 && lcdTestMode == 0) DrawLcdTestScreen(false);
    else if (fmListPage == 3) DrawPlasmaBallScreen(false);
    else if (fmListPage == 4) {
      if (band < BAND_GAP) radio.getStatus(SStatus, USN, WAM, OStatus, BW, MStatus, CN);
      else radio.getStatusAM(SStatus, USN, WAM, OStatus, BW, MStatus, CN);
      DrawMusicVizScreen(false);
    }
uint8_t totP = getTotalBookPages();
    uint8_t fmP = getActiveFmPages();
    uint8_t radarP = PAGE_MYFM_START + fmP;
    uint8_t morseP = PAGE_MYFM_START + 3 + fmP;
    uint8_t seaP = PAGE_MYFM_START + 4 + fmP;
    bool isListPage = (fmListPage >= 5 && fmListPage <= 9);
    bool isMyFmPage = (fmListPage >= PAGE_MYFM_START && fmListPage < (PAGE_MYFM_START + fmP));

    if (rotary != 0) {
      int dir = rotary; rotary = 0; userFmClearMode = false;
      if (fmListPage == radarP && radarScanned && (bookSelIdx >= 0 || fromDavinci)) {
        radarCursor = (dir < 0) ? ((radarCursor == 0) ? 82 : radarCursor - 1) : ((radarCursor + 1) % 83);
      } else if (fmListPage == seaP && sbView == 1 && sbState == 0) {
        int pos = (sbCurR * 10 + sbCurC + dir + 100) % 100;
        sbCurR = pos / 10; sbCurC = pos % 10;
      } else if (fmListPage == PAGE_DAVINCI && batPopupOpen) {
      batBtnIdx = (batBtnIdx == 0) ? 1 : 0;
      DrawFmList();
    } else if (fmListPage == PAGE_DAVINCI && bookSelIdx >= 0 && !batPopupOpen && balunView == 0 && dxCalcView == 0 && batReserveMsg == 0) {
        int nextIdx = bookSelIdx + dir; if (nextIdx >= 6) { davinciSubPage = (davinciSubPage == 0) ? 1 : 0; bookSelIdx = 0; } else if (nextIdx < 0) { davinciSubPage = (davinciSubPage == 0) ? 1 : 0; bookSelIdx = 5; } else { bookSelIdx = nextIdx; }
      } else if ((isListPage || isMyFmPage || fmListPage == morseP) && bookSelIdx >= 0) {
        uint8_t maxItems = (fmListPage == PAGE_DAVINCI) ? 6 : ((fmListPage == morseP) ? 36 : (isMyFmPage ? 12 : ((fmListPage <= 4) ? 16 : 8)));
        bookSelIdx = (bookSelIdx + dir + maxItems) % maxItems;
      } else {
        if (fromDavinci && fmListPage != PAGE_DAVINCI) { if (fmListPage == PAGE_CALENDAR) calMonth = (dir < 0) ? ((calMonth == 0) ? 23 : calMonth - 1) : ((calMonth + 1) % 24); else if (fmListPage == PAGE_MYFM_START + 1 + fmP) fmListPage = PAGE_MYFM_START + 2 + fmP; else if (fmListPage == PAGE_MYFM_START + 2 + fmP) fmListPage = PAGE_MYFM_START + 1 + fmP; else if (isMyFmPage) { bookSelIdx = 0; } else if (fmListPage == morseP) { bookSelIdx = 0; }       } else if (fmListPage == PAGE_DAVINCI && (batPopupOpen || balunView > 0 || dxCalcView > 0 || batReserveMsg > 0)) {
        if (balunView > 0) balunView = (balunView == 1) ? 2 : 1;
        else if (dxCalcView > 0) dxCalcView = (dxCalcView == 1) ? 2 : 1;
      } else if (fromDavinci && fmListPage != PAGE_DAVINCI) {
        if (fmListPage == PAGE_CALENDAR) {
          calMonth = (dir < 0) ? ((calMonth == 0) ? 23 : calMonth - 1) : ((calMonth + 1) % 24);
        } else if (fmListPage == PAGE_MYFM_START + 1 + fmP) {
          fmListPage = PAGE_MYFM_START + 2 + fmP;
        } else if (fmListPage == PAGE_MYFM_START + 2 + fmP) {
          fmListPage = PAGE_MYFM_START + 1 + fmP;
        } else if (isMyFmPage) {
          bookSelIdx = (dir < 0) ? 11 : 0;
        } else if (fmListPage == morseP) {
          bookSelIdx = (dir < 0) ? 35 : 0;
        }
      } else {
        bookSelIdx = -1;
        fmListPage = (dir < 0) ? ((fmListPage == 0) ? (totP - 1) : fmListPage - 1) : ((fmListPage + 1) % totP);
      }
      }
      DrawFmList();
    }

    if (digitalRead(BWBUTTON) == LOW) {
      uint32_t bwT = millis();
      bool longBw = false;
      while (digitalRead(BWBUTTON) == LOW) {
        if ((isMyFmPage || fmListPage == radarP || fmListPage == seaP) && !longBw && (millis() - bwT >= 600)) {
          longBw = true;
          if (fmListPage == seaP) { sbNewGame(); PlaySeaSound(0); } else if (fmListPage == radarP) { radarScanned = false; bookSelIdx = -1; } else { userFmClearMode = !userFmClearMode; if (userFmClearMode && bookSelIdx < 0) bookSelIdx = 0; }
          DrawFmList();
        }
        delay(20);
      }
      if (!longBw) {
        if (fmListPage == 2) { lcdTestMode = (lcdTestMode + 1) % 7; DrawLcdTestScreen(true); return; } else if (fmListPage == radarP) { bookSelIdx = (bookSelIdx < 0) ? 0 : -1; DrawFmList(); } else if (fmListPage == PAGE_CALENDAR) { calMonth = (calMonth + 1) % 24; DrawFmList(); } else if (fmListPage == PAGE_MYFM_START + 1 + fmP) { fmListPage = PAGE_MYFM_START + 2 + fmP; DrawFmList(); } else if (fmListPage == PAGE_MYFM_START + 2 + fmP) { fmListPage = PAGE_MYFM_START + 1 + fmP; DrawFmList(); }
        if (fmListPage == seaP && sbState == 0) { sbView = sbView ? 0 : 1; DrawFmList(); } else {
          bookSelIdx = (bookSelIdx < 0) ? 0 : -1;
          if (bookSelIdx < 0) userFmClearMode = false;
          DrawFmList();
        }
      }
    }

    if (digitalRead(ROTARY_BUTTON) == LOW) {
      if (fmListPage == radarP && radarScanned && (bookSelIdx >= 0 || fromDavinci)) {
        uint16_t f = 8750 + radarCursor * 25;
        fromDavinci = false; fmListOpen = false; fmListFromMenu = false; bookSelIdx = -1;
        menu = false; menuopen = false; BWtune = false; advancedRDS = false; afscreen = false;
        lastDrawnBand = 255; tft.fillScreen(BackgroundColor); UpdateFonts(0);
        band = BAND_FM; frequency = f;
        if (fmdefaultstepsize == 1) Round100K(frequency); else Round50K(frequency);
        BuildDisplay(); SelectBand(); radio.SetFreq(frequency); ShowFreq(0);
      } else if (fmListPage == seaP) {
        if (sbState != 0) {
          sbNewGame(); PlaySeaSound(0); DrawFmList();
        } else if (sbView == 1 && (sbEn[sbCurR][sbCurC] == 0 || sbEn[sbCurR][sbCurC] == 1)) {
          if (sbEn[sbCurR][sbCurC] == 1) {
            sbEn[sbCurR][sbCurC] = 3;
            bool sunk = sbShipSunk(sbEn, sbCurR, sbCurC);
            if (sbAllSunk(sbEn)) { sbState = 1; DrawFmList(); PlaySeaSound(3); }
            else { sbMsg = sunk ? 2 : 1; DrawFmList(); PlaySeaSound(sunk ? 2 : 1); }
          } else {
            sbEn[sbCurR][sbCurC] = 2; sbMsg = 3; sbView = 0; DrawFmList(); delay(450); sbBotTurn(); DrawSeaBattlePage();
            if (sbState == 2) PlaySeaSound(4);
            else { delay(1100); sbView = 1; DrawFmList(); }
          }
        }
      } else if (fmListPage == morseP && bookSelIdx >= 0) {
        const char mChars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
        bool wasM = radio.mute; if (!wasM) radio.setMute();
        PlayMorseChar(mChars[bookSelIdx]);
        if (!wasM) radio.setUnMute();
      } else if (fmListPage == PAGE_DAVINCI && (bookSelIdx >= 0 || batPopupOpen || dxCalcView > 0 || balunView > 0 || batReserveMsg > 0)) {
        if (batPopupOpen) { if (batBtnIdx == 0) { uint32_t holdB = millis(); while (digitalRead(ROTARY_BUTTON) == LOW && (millis() - holdB < 1300)) delay(25); resetBatteryTestNow(); if (millis() - holdB >= 1300) { batPrevSec = 0; batBestSec = 0; Preferences bp; bp.begin("abc_bat", false); bp.putUInt("prev", 0); bp.putUInt("best", 0); bp.end(); radio.tone(600, -3, 180); delay(200); radio.tone(420, -3, 250); delay(260); } batBtnIdx = 1; } else { batPopupOpen = false; } }
        else if (dxCalcView > 0) dxCalcView = (dxCalcView == 1) ? 2 : 0;
        else if (balunView > 0) balunView = (balunView == 1) ? 2 : 0;
        else if (batReserveMsg > 0) batReserveMsg = 0;
        else if (davinciSubPage == 0 && bookSelIdx == 0) { batBtnIdx = 1; batPopupOpen = true; }
        else if (davinciSubPage == 0 && bookSelIdx == 1) balunView = 1;
        else if (davinciSubPage == 0 && bookSelIdx == 2) dxCalcView = 1;
        else if (davinciSubPage == 0 && bookSelIdx == 3) { fromDavinci = true; fmListPage = PAGE_MYFM_START + getActiveFmPages(); bookSelIdx = -1; }
        else if (davinciSubPage == 0 && bookSelIdx == 4) { fromDavinci = true; fmListPage = PAGE_MYFM_START + 4 + getActiveFmPages(); bookSelIdx = -1; }
        else if (davinciSubPage == 0 && bookSelIdx == 5) { fromDavinci = true; fmListPage = PAGE_MYFM_START; bookSelIdx = -1; }
        else if (davinciSubPage == 1 && bookSelIdx == 0) { fromDavinci = true; fmListPage = PAGE_MYFM_START + 3 + getActiveFmPages(); bookSelIdx = -1; }
        else if (davinciSubPage == 1 && bookSelIdx == 1) { fromDavinci = true; fmListPage = PAGE_CALENDAR; bookSelIdx = -1; }
        else if (davinciSubPage == 1 && bookSelIdx == 2) { fromDavinci = true; fmListPage = PAGE_MYFM_START + 1 + getActiveFmPages(); bookSelIdx = -1; }
        else if (davinciSubPage == 1 && bookSelIdx == 3) batReserveMsg = 100; else batReserveMsg = (davinciSubPage * 6) + bookSelIdx + 1;
        DrawFmList();
      } else if (isListPage && bookSelIdx >= 0) {
        uint8_t listIdx = fmListPage - 5;
        uint8_t idx = (listIdx < 4) ? (listIdx * 16 + bookSelIdx) : (64 + (listIdx - 4) * 8 + bookSelIdx);
        uint16_t f = fmStations[idx].freq;
        if (f > 0) {
          fmListOpen = false; fmListFromMenu = false; bookSelIdx = -1; lastDrawnBand = 255; tft.fillScreen(BackgroundColor);
          if (false) {}
          else {
            if (f < 520) { band = BAND_LW; frequency_LW = f; }
            else if (f <= 1710) { band = BAND_MW; frequency_MW = f; }
            else { band = BAND_SW; frequency_SW = f; }
            frequency_AM = f; BuildDisplay(); SelectBand(); radio.SetFreqAM(f);
          }
          ShowFreq(0);
        }
      } else if (isMyFmPage && bookSelIdx >= 0) {
        uint8_t slot = (fmListPage - PAGE_MYFM_START) * 12 + bookSelIdx;
        loadUserFmFreqs();
        if (userFmClearMode) {
          saveUserFmFreq(slot, 0);
          announceFmSlotCleared();
          userFmClearMode = false;
          DrawFmList();
        } else if (userFmFreq[slot] == 0 && band == BAND_FM) {
          saveUserFmFreq(slot, frequency); announceFmSlotSaved(frequency); DrawFmList();
        } else if (userFmFreq[slot] > 0) {
          uint16_t chosenFm = userFmFreq[slot];
          fmListOpen = false; fmListFromMenu = false; bookSelIdx = -1; lastDrawnBand = 255; tft.fillScreen(BackgroundColor);
          band = BAND_FM; frequency = chosenFm; BuildDisplay(); SelectBand(); frequency = chosenFm; radio.SetFreq(frequency); ShowFreq(0);
        }
      } else {
        bookSelIdx = -1;
        fmListPage = (fmListPage + 1) % totP;
        DrawFmList();
      }
      while (digitalRead(ROTARY_BUTTON) == LOW) delay(30);
    }

    if (digitalRead(MODEBUTTON) == LOW || digitalRead(BANDBUTTON) == LOW) {
      if (fromDavinci && fmListPage != PAGE_DAVINCI) {
        fromDavinci = false; fmListPage = PAGE_DAVINCI; bookSelIdx = -1; DrawFmList();
        while (digitalRead(MODEBUTTON) == LOW || digitalRead(BANDBUTTON) == LOW) delay(30);
        return;
      }
      if (fmListPage == PAGE_DAVINCI && (batPopupOpen || balunView > 0 || dxCalcView > 0 || batReserveMsg > 0)) {
        batPopupOpen = false; batReserveMsg = 0; balunView = 0; dxCalcView = 0; bookSelIdx = -1; DrawFmList();
        while (digitalRead(MODEBUTTON) == LOW || digitalRead(BANDBUTTON) == LOW) delay(30);
        return;
      }
      userFmClearMode = false; tornadoCleanCount++; fmListOpen = false; bookSelIdx = -1; lastDrawnBand = 255; tft.fillScreen(BackgroundColor);
      if (fmListFromMenu) {
        fmListFromMenu = false; menu = true; menuopen = false; PSSprite.unloadFont(); PSSprite.loadFont(FONT16); BuildMenu();
      } else {
        BuildDisplay(); SelectBand(); ShowFreq(0);
      }
      while (digitalRead(MODEBUTTON) == LOW || digitalRead(BANDBUTTON) == LOW) delay(30);
      return;
    }
    if (screensaverset && screensaver_IRQ) {
      screensaver_IRQ = OFF;
      if (!screensavertriggered && (millis() - tottimer >= 180000UL)) WakeToSleep(true);
      else if (!screensavertriggered) ScreensaverTimerRestart();
    }
    return;
  }

  if (vfoDialActive) {
    if (band < BAND_GAP) radio.getStatus(SStatus, USN, WAM, OStatus, BW, MStatus, CN);
    else radio.getStatusAM(SStatus, USN, WAM, OStatus, BW, MStatus, CN);
    doSquelch();
    if (millis() - vfoLastSignalMs >= 250UL) {
      vfoLastSignalMs = millis();
      drawVfoSignalOnly();
    }
    if (rotary != 0) {
      tottimer = millis();
      int dir = rotary; rotary = 0;
      if (screensavertriggered) WakeToSleep(false);
      stepVfoDial(-dir);
    }
    if (digitalRead(MODEBUTTON) == LOW || digitalRead(BANDBUTTON) == LOW || digitalRead(ROTARY_BUTTON) == LOW) {
      tottimer = millis();
      while (digitalRead(MODEBUTTON) == LOW || digitalRead(BANDBUTTON) == LOW || digitalRead(ROTARY_BUTTON) == LOW) delay(30);
      if (screensavertriggered) WakeToSleep(false);
      closeVfoDial();
      return;
    }
    if (screensaverset && screensaver_IRQ) {
      screensaver_IRQ = OFF;
      if (!screensavertriggered) WakeToSleep(true);
    }
    return;
  }

  if (bandPopupActive) {
    if (screensaverset && screensaver_IRQ) { screensaver_IRQ = OFF; if (!screensavertriggered) WakeToSleep(true); }
    if (rotary != 0) {
      int dir = rotary; rotary = 0;
      bandPopupIdx = (bandPopupIdx + dir + 5) % 5;
      drawBandPopup();
    }
    if (digitalRead(ROTARY_BUTTON) == LOW || digitalRead(BANDBUTTON) == LOW) {
      while (digitalRead(ROTARY_BUTTON) == LOW || digitalRead(BANDBUTTON) == LOW) delay(30);
      applyBandPopupSelection(bandPopupIdx);
      return;
    }
    if (digitalRead(MODEBUTTON) == LOW || digitalRead(BWBUTTON) == LOW) {
      while (digitalRead(MODEBUTTON) == LOW || digitalRead(BWBUTTON) == LOW) delay(30);
      bandPopupActive = false;
      tft.fillScreen(BackgroundColor);
      lastDrawnBand = 255;
      BuildDisplay(); SelectBand(); ShowFreq(0);
      return;
    }
    return;
  }

  if (pinLockActive) {
    if (screensaverset && screensaver_IRQ) { screensaver_IRQ = OFF; if (!screensavertriggered) WakeToSleep(true); }
    if (hardwaremodel != PORTABLE_TOUCH_ILI9341) {
      int rDir = rotary; rotary = 0;
      bool pBtn = (digitalRead(ROTARY_BUTTON) == LOW);
      bool bBtn = (digitalRead(BWBUTTON) == LOW);
      bool eBtn = (digitalRead(MODEBUTTON) == LOW || digitalRead(BANDBUTTON) == LOW);
      if (rDir != 0 || pBtn || bBtn || eBtn) {
        handlePinEncoder(rDir, pBtn, bBtn, eBtn);
        while (digitalRead(ROTARY_BUTTON) == LOW || digitalRead(BWBUTTON) == LOW || digitalRead(MODEBUTTON) == LOW || digitalRead(BANDBUTTON) == LOW) delay(30);
      }
    }
    return;
  }
  if (freqPadActive) {
    if (screensaverset && screensaver_IRQ) { screensaver_IRQ = OFF; if (!screensavertriggered) WakeToSleep(true); }
    if (hardwaremodel != PORTABLE_TOUCH_ILI9341) {
      int rDir = rotary; rotary = 0;
      bool pBtn = (digitalRead(ROTARY_BUTTON) == LOW);
      bool bBtn = (digitalRead(BWBUTTON) == LOW);
      bool eBtn = (digitalRead(MODEBUTTON) == LOW || digitalRead(BANDBUTTON) == LOW);
      if (rDir != 0 || pBtn || bBtn || eBtn) {
        handleFreqPadEncoder(rDir, pBtn, bBtn, eBtn);
        while (digitalRead(ROTARY_BUTTON) == LOW || digitalRead(BWBUTTON) == LOW || digitalRead(MODEBUTTON) == LOW || digitalRead(BANDBUTTON) == LOW) delay(30);
      }
    }
    return;
  }

      
          extern uint8_t lastDrawnBand;
  if (!menu && !BWtune && !fmListOpen && !pinLockActive && !freqPadActive && !bandPopupActive && !vfoDialActive && !advancedRDS && !afscreen) {
    if (band != lastDrawnBand) {
      lastDrawnBand = band;
      if (band > BAND_GAP) {
        tft.drawLine(0, 180, 320, 180, FrameColor);
        tft.drawRoundRect(2, 158, 88, 20, 3, ActiveColor);
        tft.drawRoundRect(94, 158, 28, 20, 3, PrimaryColor);
        tftPrint(0, "NOR FLASH", 46, 160, ActiveColor, BackgroundColor, 16);
        drawBookOrEcoIcon(cpuEco80);
        DrawRetroScale();
      }
    }
  } else {
    lastDrawnBand = 255;
  }


  Communication();

  if (tot != 0) {
    unsigned long totprobe = tot * 60000;
    if (millis() >= tottimer + totprobe) deepSleep();
  }

  if (freq_in != 0 && millis() >= keypadtimer + 2000) {
    freq_in = 0;
    ShowFreq(0);
  }

    if (scandxmode) {
    if (initdxscan) stopScanFlag = false;
    if (rotary != 0 || stopScanFlag) {
      rotary = 0;
      rotarycounter = 0;
      stopScanFlag = false;
      scandxmode = false;
      radio.setUnMute();
      SQ = false;
      if (!screenmute) tft.drawBitmap(249, 4, Speaker, 28, 24, GreyoutColor);
      ShowTuneMode();
      return;
    }

    unsigned long waitTime = (scanhold == 0) ? 500 : (scanhold * 1000);
    if (!scanholdflag) scanholdflag = (USN < fmscansens * 30) && (WAM < 230) && (OStatus < 80) && (OStatus > -80);
    bool bypassMillisCheck = scanholdonsignal && !scanholdflag;
    bool shouldScan = bypassMillisCheck || (!bypassMillisCheck && (millis() >= scantimer + waitTime));

    if (shouldScan) {
      if (scanmute && scanholdonsignal) {
        radio.setMute();
        if (!screenmute) tft.drawBitmap(249, 4, Speaker, 28, 24, PrimaryColor);
        SQ = true;
      }
      scanholdflag = false;
      if (scanmem) {
        memorypos++;
        if (memorypos > scanstop) memorypos = scanstart;
        while (IsStationEmpty() || (presets[memorypos].band != BAND_FM && presets[memorypos].band != BAND_OIRT)) {
          memorypos++;
          if (memorypos > scanstop) {
            memorypos = scanstart;
            break;
          }
        }
        doLog();
        DoMemoryPosTune();
        radio.clearRDS(fullsearchrds);
        autologged = false;
        ShowMemoryPos();
      } else {
        doLog();
        TuneUp();
        autologged = false;
        ShowFreq(0);
        if (XDRGTKUSB || XDRGTKTCP) DataPrint("T" + String((frequency + ConverterSet * 100) * 10) + "\n");
      }
      scantimer = millis();
      initdxscan = false;
    } else {
      if (scanmute && scanholdonsignal) {
        radio.setUnMute();
        SQ = false;
        if (!screenmute) tft.drawBitmap(249, 4, Speaker, 28, 24, GreyoutColor);
      }
    }

    if (millis() >= flashingtimer + 500) {
      flashing = !flashing;
      if (flashing) {
        tft.fillRoundRect(2, 80, 40, 18, 2, SecondaryColor);
        tftPrint(0, "MEM", 22, 82, BackgroundColor, SecondaryColor, 16);
      } else {
        tft.fillRoundRect(2, 80, 40, 18, 2, GreyoutColor);
        tftPrint(0, "MEM", 22, 82, BackgroundColor, GreyoutColor, 16);
      }
      flashingtimer = millis();
    }

        if (!scanholdflag) {
      for (uint8_t d = 0; d < 10; d++) {
        if (stopScanFlag || rotary != 0) { cancelDXScan(); return; }
        delay(10);
      }
    }

    radio.getStatus(SStatus, USN, WAM, OStatus, BW, MStatus, CN);

    if (RabbitearsUser.length() && RabbitearsPassword.length() && radio.rds.region != 0 && radio.rds.correctPI != 0 && frequency >= 8810 && frequency <= 10790 && !(frequency % 10) && ((frequency / 10) % 2)) {
      byte i = (frequency / 10 - 881) / 2;
      if (!rabbitearspi[i]) {
        rabbitearspi[i] = radio.rds.correctPI;

        const time_t epoch = rtc.getEpoch() + rtc.offset;
        strftime(rabbitearstime[i], 21, "%FT%TZ", localtime(&epoch));
      }
    }

    if (!initdxscan) {
      switch (scancancel) {
        case CORRECTPI:
          if (RDSstatus && radio.rds.correctPI != 0) cancelDXScan();
          break;
        case SIGNAL:
          if ((USN < fmscansens * 30) && (WAM < 230) && (OStatus < 80 && OStatus > -80) && (Squelch < SStatus || Squelch == 920)) cancelDXScan();
          break;
      }
    }
  }

  if (millis() >= tuningtimer + 200) rdsflagreset = false;

  if (millis() >= tuningtimer + 2000) {
    if (store) {
      StoreFrequency();
      store = false;
    }
  }

  if (!BWtune && !menu && !afscreen && !scandxmode) {
    if (af != 0 && dropout && millis() >= aftimer + 1000) {
      aftimer = millis();
      if (radio.af_counter == 0) {
        if (findMemoryAF && radio.rds.correctPI != 0 && tunemode == TUNE_MEM && (USN > 250 || WAM > 250)) {
          radio.setMute();
          tft.drawBitmap(249, 4, Speaker, 28, 24, PrimaryColor);
          SQ = true;
          if (!screenmute) {
            if (advancedRDS) {
              tft.drawRoundRect(10, 30, 300, 170, 2, ActiveColor);
              tft.fillRoundRect(12, 32, 296, 166, 2, BackgroundColor);
              tftPrint(0, myLanguage[language][34], 160, 100, ActiveColor, ActiveColorSmooth, 28);
            } else {
              ShowFreq(1);
            }
          }

          bool foundmemaf = false;
          for (int x = 8750; x <= 10800; x += 10) {
            if (rotary != 0 || digitalRead(BANDBUTTON) == LOW || digitalRead(MODEBUTTON) == LOW || digitalRead(BWBUTTON) == LOW || digitalRead(ROTARY_BUTTON) == LOW) break;
            radio.SetFreq(x);
            unsigned long millisold = millis();
            while (millis() - millisold < 187) {
              if (!screenmute && !advancedRDS) ShowModLevel();
            }
            if (radio.rds.correctPI == radio.getBlockA()) {
              frequency = x;
              foundmemaf = true;
              break;
            }
          }

          if (!foundmemaf) {
            frequency = freqold;
            radio.SetFreq(frequency);
          }

          if (!screenmute) {
            if (advancedRDS) {
              leave = true;
              BuildAdvancedRDS();
              freq_in = 0;
            } else {
              ShowFreq(0);
            }
          }

          radio.setUnMute();
          SQ = false;
          tft.drawBitmap(249, 4, Speaker, 28, 24, GreyoutColor);
        }
        findMemoryAF = false;
      } else {
        frequency = radio.TestAF();
      }
      if (freqold != frequency) {
        ShowFreq(0);
        dropout = true;
        if (radio.afmethodB) {
          afmethodBold = true;
          radio.clearRDS(fullsearchrds);
        }
      }
      if (XDRGTKUSB || XDRGTKTCP) DataPrint("T" + String((frequency + ConverterSet * 100) * 10) + "\n");
      if (screenmute) {
        freqold = frequency;
        dropout = false;
      }
      store = true;
    }

    if (band == BAND_FM && af != 0 && radio.rds.correctPI != 0) {
      if ((aftest && millis() >= aftimer + 3000) || ((USN > 250 || WAM > 250) && millis() >= aftimer + 1000)) {
        aftimer = millis();
        aftest = false;
        frequency = radio.TestAF();
        if (freqold != frequency) {
          ShowFreq(0);
          dropout = true;
          if (radio.afmethodB) {
            afmethodBold = true;
            radio.clearRDS(fullsearchrds);
          }
          if (XDRGTKUSB || XDRGTKTCP) DataPrint("T" + String((frequency + ConverterSet * 100) * 10) + "\n");
          if (screenmute) {
            freqold = frequency;
            dropout = false;
          }
          store = true;
        }
      }

      if (band == BAND_FM && millis() >= aftimer + 10000) {
        aftimer = millis();
        if (USN > 150 || WAM > 150) {
          frequency = radio.TestAF();
          if (freqold != frequency) {
            ShowFreq(0);
            dropout = true;
            if (radio.afmethodB) {
              afmethodBold = true;
              radio.clearRDS(fullsearchrds);
            }
            if (XDRGTKUSB || XDRGTKTCP) DataPrint("T" + String((frequency + ConverterSet * 100) * 10) + "\n");
            store = true;
            if (screenmute) {
              freqold = frequency;
              dropout = false;
            }
          }
        }
      }
    }
  }

  if (seek) Seek(direction);

  if ((SStatus / 10 > LowLevelSet) && !LowLevelInit && !BWtune && !menu && band < BAND_GAP) {
    if (!screenmute && !advancedRDS && !afscreen) {
      if (showmodulation) {
        tftPrint(-1, "10", 24, 144, ActiveColor, ActiveColorSmooth, 16);
        tftPrint(-1, "30", 54, 144, ActiveColor, ActiveColorSmooth, 16);
        tftPrint(-1, "50", 84, 144, ActiveColor, ActiveColorSmooth, 16);
        tftPrint(-1, "70", 114, 144, ActiveColor, ActiveColorSmooth, 16);
        tftPrint(-1, "100", 160, 144, ActiveColor, ActiveColorSmooth, 16);
        tftPrint(0, "M", 7, 128, ActiveColor, ActiveColorSmooth, 16);
        for (byte segments = 0; segments < 94; segments++) {
          if (segments > 54) {
            if (((segments - 53) % 10) == 0) tft.fillRect(16 + (2 * segments), 141, 2, 2, BarSignificantColor);
          } else {
            if (((segments + 1) % 6) == 0) tft.fillRect(16 + (2 * segments), 141, 2, 2, ModBarInsignificantColor);
          }
        }
      }
      if (radio.rds.region == 0) {
        tftPrint(-1, "PI:", 212, 193, ActiveColor, ActiveColorSmooth, 16);
      } else {
        tftPrint(-1, "PI:", 212, 184, ActiveColor, ActiveColorSmooth, 16);
        tftPrint(-1, "ID:", 212, 201, ActiveColor, ActiveColorSmooth, 16);
      }
      tftPrint(-1, "PS:", 3, 193, ActiveColor, ActiveColorSmooth, 16);
      tftPrint(-1, "RT:", 3, 221, ActiveColor, ActiveColorSmooth, 16);
      tftPrint(-1, "PTY:", 3, 163, ActiveColor, ActiveColorSmooth, 16);
      if (!showmodulation) tft.drawLine(16, 143, 203, 143, GreyoutColor); else tft.drawLine(16, 143, 203, 143, ActiveColor);
    }
    LowLevelInit = true;
  }

  if ((SStatus / 10 <= LowLevelSet) && band < BAND_GAP) {
    if (LowLevelInit && !BWtune && !menu) {
      if (!screenmute && !afscreen && !advancedRDS) {
        for (byte segments = 0; segments < 94; segments++) {
          if (segments > 54) {
            if (((segments - 53) % 10) == 0) tft.fillRect(16 + (2 * segments), 141, 2, 2, GreyoutColor);
          } else {
            if (((segments + 1) % 6) == 0) tft.fillRect(16 + (2 * segments), 141, 2, 2, GreyoutColor);
          }
        }
        if (showmodulation) {
          tftPrint(-1, "10", 24, 144, GreyoutColor, BackgroundColor, 16);
          tftPrint(-1, "30", 54, 144, GreyoutColor, BackgroundColor, 16);
          tftPrint(-1, "50", 84, 144, GreyoutColor, BackgroundColor, 16);
          tftPrint(-1, "70", 114, 144, GreyoutColor, BackgroundColor, 16);
          tftPrint(-1, "100", 160, 144, GreyoutColor, BackgroundColor, 16);
          tftPrint(0, "M", 7, 128, GreyoutColor, BackgroundColor, 16);
          tft.fillRect(16, 133, 187, 6, GreyoutColor);
        }
        if (radio.rds.region == 0) {
          tftPrint(-1, "PI:", 212, 193, GreyoutColor, BackgroundColor, 16);
        } else {
          tftPrint(-1, "PI:", 212, 184, GreyoutColor, BackgroundColor, 16);
          tftPrint(-1, "ID:", 212, 201, GreyoutColor, BackgroundColor, 16);
        }
        tftPrint(-1, "PS:", 3, 193, GreyoutColor, BackgroundColor, 16);
        tftPrint(-1, "RT:", 3, 221, GreyoutColor, BackgroundColor, 16);
        tftPrint(-1, "PTY:", 3, 163, GreyoutColor, BackgroundColor, 16);
        tft.drawLine(16, 143, 203, 143, GreyoutColor);
        tft.drawBitmap(68, 5, RDSLogo, 35, 22, GreyoutColor);
      }
      LowLevelInit = false;
    }

    if (!BWtune && !menu && (screenmute || radio.rds.correctPI != 0)) readRds();
    if (millis() >= lowsignaltimer + 300) {
      lowsignaltimer = millis();
      if (af || (!screenmute || (screenmute && (XDRGTKTCP || XDRGTKUSB)))) {
        if (band < BAND_GAP) {
          radio.getStatus(SStatus, USN, WAM, OStatus, BW, MStatus, CN);
        } else {
          radio.getStatusAM(SStatus, USN, WAM, OStatus, BW, MStatus, CN);
        }
      }
      if (!BWtune && !menu) {
        doSquelch();
        GetData();
      }
    }

  } else {
    if (af || (!screenmute || (screenmute && (XDRGTKTCP || XDRGTKUSB)))) {
      if (band < BAND_GAP) {
        radio.getStatus(SStatus, USN, WAM, OStatus, BW, MStatus, CN);
      } else {
        radio.getStatusAM(SStatus, USN, WAM, OStatus, BW, MStatus, CN);
      }
    }
    if (!BWtune && !menu) {
      doSquelch();
      if (millis() >= tuningtimer + 200) readRds();
      GetData();
      if (!screenmute && !afscreen && !advancedRDS) ShowModLevel();
    }
  }

  if (rotary == -1) {
    tottimer = millis();
    if (screensavertriggered) {
      if (!touchrotating) {
        rotary = 0;
        WakeToSleep(REVERSE);
      } else {
        if (BWtune) doBWtuneUp(); else KeyUp();
      }
    } else {
      if (BWtune) doBWtuneUp(); else KeyUp();
      if (rotaryaccelerate && rotarycounter > 2 && !BWtune && !menu) {
        for (int i = 0; i < rotarycounteraccelerator; i++) KeyUp();
        rotarycounter = 0;
      }
      if (screensaverset && !BWtune && !menu && !screensavertriggered) ScreensaverTimerRestart();
    }
  }

  if (rotary == 1) {
    tottimer = millis();
    if (screensavertriggered) {
      if (!touchrotating) {
        rotary = 0;
        WakeToSleep(REVERSE);
      } else {
        if (BWtune) doBWtuneDown(); else KeyDown();
      }
    } else {
      if (BWtune) doBWtuneDown(); else KeyDown();
      if (rotaryaccelerate && rotarycounter > 2 && !BWtune && !menu) {
        for (int i = 0; i < rotarycounteraccelerator; i++) KeyDown();
        rotarycounter = 0;
      }
      if (screensaverset && !BWtune && !menu && !screensavertriggered) ScreensaverTimerRestart();
    }
  }

  if (digitalRead(BANDBUTTON) == LOW) {
    tottimer = millis();
    if (screensavertriggered) {
      WakeToSleep(REVERSE);
      while (digitalRead(BANDBUTTON) == LOW);
    } else {
      BANDBUTTONPress();
    }
  }

  if (digitalRead(ROTARY_BUTTON) == LOW) {
    tottimer = millis();
    if (screensavertriggered) {
      WakeToSleep(REVERSE);
      while (digitalRead(ROTARY_BUTTON) == LOW);
    } else {
      if (!afscreen) ButtonPress();
    }
  }

  if (digitalRead(MODEBUTTON) == LOW) {
    tottimer = millis();
    if (screensavertriggered) {
      WakeToSleep(REVERSE);
      while (digitalRead(MODEBUTTON) == LOW);
    } else {
      if (!screenmute) ModeButtonPress();
    }
  }

  if (digitalRead(BWBUTTON) == LOW && !BWtune) {
    tottimer = millis();
    if (screensavertriggered) {
      WakeToSleep(REVERSE);
      while (digitalRead(BWBUTTON) == LOW);
    } else {
      if (!screenmute && !afscreen) BWButtonPress();
    }
  }

  if (digitalRead(EXT_IRQ) == LOW) {
    if (screensavertriggered) WakeToSleep(REVERSE);
    int num;
    num = GetNum();
    if (num != -1)
    {
      if (!screenmute && !BWtune && !menu && !advancedRDS && !afscreen)
      {
        NumpadProcess(num);
      }
    }
  }

    if (screensaverset) {
    if (screensaver_IRQ) {
      screensaver_IRQ = OFF;
      if (!screensavertriggered && !BWtune && !menu) {
        if (fmListOpen && (millis() - tottimer < 180000UL)) {
          ScreensaverTimerRestart();
        } else {
          WakeToSleep(true);
        }
      } else if (!screensavertriggered) {
        ScreensaverTimerRestart();
      }
    }
  }
}

void GetData() {
  if (!afscreen && !fmListOpen && !vfoDialActive && !bandPopupActive) ShowSignalLevel();
    if (!BWtune && !menu && !fmListOpen && !vfoDialActive && !bandPopupActive && band < BAND_GAP) showPS();

  if (band < BAND_GAP && !BWtune && !menu && !fmListOpen && !vfoDialActive && !bandPopupActive) {
    if (advancedRDS && !afscreen && !screenmute) ShowAdvancedRDS();
    if (afscreen && !screenmute) ShowAFEON();
    if (!afscreen) {
      if (!screenmute) ShowErrors();
      showPTY();
      showECC();
      showRadioText();
      if (millis() >= tuningtimer + 200) doAF();
    }
    showPI();
  }

  ShowStereoStatus();

  if (!screenmute) {
    showCT();
    ShowRSSI();
    ShowOffset();
    ShowBW();
    updateCodetect();
    if (millis() >= tuningtimer + 200 && !wifi) ShowBattery();
  }
}

void WakeToSleep(bool yes) {
  if (yes) {
    screensavertriggered = true;
    switch (poweroptions) {
      case LCD_OFF:
        MuteScreen(1);
        StoreFrequency();
        break;
      case LCD_BRIGHTNESS_1_PERCENT:
        analogWrite(CONTRASTPIN, map(ContrastSet / 100, 0, 100, 15, 255));
        break;
      case LCD_BRIGHTNESS_A_QUARTER:
        analogWrite(CONTRASTPIN, map(ContrastSet / 4, 0, 100, 15, 255));
        break;
      case LCD_BRIGHTNESS_HALF:
        analogWrite(CONTRASTPIN, map(ContrastSet / 2, 0, 100, 15, 255));
        break;
    }
  } else {
    switch (poweroptions) {
      case LCD_OFF:
        MuteScreen(0);
        screensavertriggered = false;
        screensaver_IRQ = OFF;
        ScreensaverTimerReopen();
        break;
      case LCD_BRIGHTNESS_1_PERCENT:
      case LCD_BRIGHTNESS_A_QUARTER:
      case LCD_BRIGHTNESS_HALF:
        MuteScreen(0);
        screensavertriggered = false;
        screensaver_IRQ = OFF;
        ScreensaverTimerReopen();
        break;
    }
    analogWrite(CONTRASTPIN, map(ContrastSet, 0, 100, 15, 255));
  }
}

void ScreensaverTimerInit() {
  timScreensaver = timerBegin(0, 80, true);
  timerAttachInterrupt(timScreensaver, ScreensaverInterrupt, true);
}

void ScreensaverTimerSet(byte value) {
  if (timScreensaver == NULL) {
    ScreensaverTimerInit();
    ScreensaverTimerSet(screensaverOptions[screensaverset]);
  }

  if (value == OFF) {
    if (screensaverset) timerStop(timScreensaver);
  } else {
    timerStop(timScreensaver);
    timerAlarmWrite(timScreensaver, value * TIMER_SCREENSAVER_BASE, true);
    timerStart(timScreensaver);
    timerAlarmEnable(timScreensaver);
  }
}

void ScreensaverTimerRestart() {
  if (timScreensaver == NULL) {
    ScreensaverTimerInit();
    ScreensaverTimerSet(screensaverOptions[screensaverset]);
  }
  timerRestart(timScreensaver);
}

void ScreensaverTimerReopen() {
  ScreensaverTimerSet(OFF);
  ScreensaverTimerSet(screensaverOptions[screensaverset]);
  ScreensaverTimerRestart();
}

void ScreensaverInterrupt()
{
  screensaver_IRQ = ON;
}

void CheckBandForbiddenFM () {
  switch (band) {
    case BAND_FM:
      if (bandFM == FM_BAND_OIRT) bandforbidden = 1; else bandforbidden = 0;
      break;
    case BAND_OIRT:
      if (bandFM == FM_BAND_FM) bandforbidden = 1; else bandforbidden = 0;
      break;
  }
}

void doBandSelectionFM() {
  if (band > BAND_GAP) return;

  switch (bandFM) {
    case FM_BAND_ALL:
      break;
    case FM_BAND_OIRT:
      if (band == BAND_FM) {
        band = BAND_OIRT;
        if (frequency_OIRT > FREQ_FM_OIRT_END) {
          frequency_OIRT = FREQ_FM_OIRT_START;
          if (edgebeep) EdgeBeeper();
        } else if (frequency_OIRT < FREQ_FM_OIRT_START) {
          frequency_OIRT = FREQ_FM_OIRT_END;
          if (edgebeep) EdgeBeeper();
        }
        SelectBand();
      }
      break;
    case FM_BAND_FM:
      if (band == BAND_OIRT) {
        band = BAND_FM;
        if (frequency > HighEdgeSet * 10) {
          frequency = LowEdgeSet * 10;
          if (edgebeep) EdgeBeeper();
        } else if (frequency < LowEdgeSet * 10) {
          frequency = HighEdgeSet * 10;
          if (edgebeep) EdgeBeeper();
        }
        SelectBand();
      }
      break;
    case FM_BAND_NONE:
      ToggleBand(band);
      SelectBand();
      break;
  }
}

void CheckBandForbiddenAM() {
#ifdef HAS_AIR_BAND
  switch (band) {
    case BAND_LW:
      if (bandAM == AM_BAND_MW_SW_AIR || bandAM == AM_BAND_MW_SW || bandAM == AM_BAND_MW_AIR || bandAM == AM_BAND_SW_AIR || bandAM == AM_BAND_MW || bandAM == AM_BAND_SW || bandAM == AM_BAND_AIR)
        bandforbidden = 1;
      else
        bandforbidden = 0;
      break;
    case BAND_MW:
      if (bandAM == AM_BAND_LW_SW_AIR || bandAM == AM_BAND_LW_SW || bandAM == AM_BAND_LW_AIR || bandAM == AM_BAND_SW_AIR || bandAM == AM_BAND_LW || bandAM == AM_BAND_SW || bandAM == AM_BAND_AIR)
        bandforbidden = 1;
      else
        bandforbidden = 0;
      break;
    case BAND_SW:
      if (bandAM == AM_BAND_LW_MW_AIR || bandAM == AM_BAND_LW_MW || bandAM == AM_BAND_LW_AIR || bandAM == AM_BAND_MW_AIR || bandAM == AM_BAND_LW || bandAM == AM_BAND_MW || bandAM == AM_BAND_AIR)
        bandforbidden = 1;
      else
        bandforbidden = 0;
      break;
    case BAND_AIR:
      if (bandAM == AM_BAND_LW_MW_SW || bandAM == AM_BAND_LW_MW || bandAM == AM_BAND_LW_SW || bandAM == AM_BAND_MW_SW || bandAM == AM_BAND_LW || bandAM == AM_BAND_MW || bandAM == AM_BAND_SW)
        bandforbidden = 1;
      else
        bandforbidden = 0;
      break;
  }
#else
  switch (band) {
    case BAND_LW:
      if (bandAM == AM_BAND_MW_SW || bandAM == AM_BAND_MW || bandAM == AM_BAND_SW) bandforbidden = 1;
      else bandforbidden = 0;
      break;
    case BAND_MW:
      if (bandAM == AM_BAND_LW_SW || bandAM == AM_BAND_LW || bandAM == AM_BAND_SW) bandforbidden = 1;
      else bandforbidden = 0;
      break;
    case BAND_SW:
      if (bandAM == AM_BAND_LW_MW || bandAM == AM_BAND_LW || bandAM == AM_BAND_MW) bandforbidden = 1;
      else bandforbidden = 0;
      break;
  }
#endif
}

void doBandSelectionAM() {
  if (band < BAND_GAP) return;

#ifdef HAS_AIR_BAND  // has air band
  switch (bandAM) {
    case AM_BAND_ALL:
      break;
    case AM_BAND_LW_MW_SW:
      if (band == BAND_AIR) {
        band = BAND_LW;
        SelectBand();
      }
      break;
    case AM_BAND_LW_MW_AIR:
      if (band == BAND_SW) {
        band = BAND_LW;
        SelectBand();
      }
      break;
    case AM_BAND_LW_SW_AIR:
      if (band == BAND_MW) {
        band = BAND_LW;
        SelectBand();
      }
      break;
    case AM_BAND_MW_SW_AIR:
      if (band == BAND_LW) {
        band = BAND_MW;
        SelectBand();
      }
      break;
    case AM_BAND_LW_MW:
      if (band == BAND_SW || band == BAND_AIR) {
        band = BAND_LW;
        SelectBand();
      }
      break;
    case AM_BAND_LW_SW:
      if (band == BAND_MW || band == BAND_AIR) {
        band = BAND_LW;
        SelectBand();
      }
      break;
    case AM_BAND_LW_AIR:
      if (band == BAND_MW || band == BAND_SW) {
        band = BAND_LW;
        SelectBand();
      }
      break;
    case AM_BAND_MW_SW:
      if (band == BAND_LW || band == BAND_AIR) {
        band = BAND_MW;
        SelectBand();
      }
      break;
    case AM_BAND_MW_AIR:
      if (band == BAND_LW || band == BAND_SW) {
        band = BAND_MW;
        SelectBand();
      }
      break;
    case AM_BAND_SW_AIR:
      if (band == BAND_LW || band == BAND_MW) {
        band = BAND_SW;
        SelectBand();
      }
      break;
    case AM_BAND_LW:
      if (band != BAND_LW) {
        band = BAND_LW;
        SelectBand();
      }
      break;
    case AM_BAND_MW:
      if (band != BAND_MW) {
        band = BAND_MW;
        SelectBand();
      }
      break;
    case AM_BAND_SW:
      if (band != BAND_SW) {
        band = BAND_SW;
        SelectBand();
      }
      break;
    case AM_BAND_AIR:
      if (band != BAND_AIR) {
        band = BAND_AIR;
        SelectBand();
      }
      break;
  }
#else  // has no air band
  switch (bandAM) {
    case AM_BAND_ALL:
      break;
    case AM_BAND_LW_MW:
      if (band == BAND_SW) {
        band = BAND_LW;
        SelectBand();
      }
      break;
    case AM_BAND_LW_SW:
      if (band == BAND_MW) {
        band = BAND_LW;
        SelectBand();
      }
      break;
    case AM_BAND_MW_SW:
      if (band == BAND_LW) {
        band = BAND_MW;
        SelectBand();
      }
      break;
    case AM_BAND_LW:
      if (band != BAND_LW) {
        band = BAND_LW;
        SelectBand();
      }
      break;
    case AM_BAND_MW:
      if (band != BAND_MW) {
        band = BAND_MW;
        SelectBand();
      }
      break;
    case AM_BAND_SW:
      if (band != BAND_SW) {
        band = BAND_SW;
        SelectBand();
      }
      break;
    case AM_BAND_NONE:
      ToggleBand(band);
      SelectBand();
      break;
  }
#endif
}

void AMjumptoFM() {
  if (bandFM != FM_BAND_NONE) {
    if (bandFM == FM_BAND_FM) band = BAND_FM; else band = BAND_OIRT;
  } else {
    FMjumptoAM();
  }
}

void FMjumptoAM() {
#ifdef HAS_AIR_BAND
  if (bandAM == AM_BAND_ALL || bandAM == AM_BAND_LW_MW_AIR || bandAM == AM_BAND_LW_SW_AIR || bandAM == AM_BAND_LW_MW || bandAM == AM_BAND_LW_SW || bandAM == AM_BAND_LW_AIR || bandAM == AM_BAND_LW) {
    band = BAND_LW;
    if (stepsize > 3) stepsize = 3;
  } else if (bandAM == AM_BAND_MW_SW || bandAM == AM_BAND_MW_AIR || bandAM == AM_BAND_MW) {
    band = BAND_MW;
  } else if (bandAM == AM_BAND_SW_AIR || bandAM == AM_BAND_SW) {
    band = BAND_SW;
  } else if (bandAM == AM_BAND_AIR) {
    band = BAND_AIR;
  }
#else
  if (bandAM == AM_BAND_ALL || bandAM == AM_BAND_LW_MW || bandAM == AM_BAND_LW_SW || bandAM == AM_BAND_LW) {
    band = BAND_LW;
    if (stepsize > 3) stepsize = 3;
  } else if (bandAM == AM_BAND_MW_SW || bandAM == AM_BAND_MW) {
    band = BAND_MW;
  } else if (bandAM == AM_BAND_SW) {
    band = BAND_SW;
  }
#endif
}

void ToggleBand(byte nowBand) {
  switch (nowBand) {
#ifdef HAS_AIR_BAND
    case BAND_LW:
      if (bandAM == AM_BAND_LW_MW_SW || bandAM == AM_BAND_LW_MW_AIR || bandAM == AM_BAND_LW_MW || bandAM == AM_BAND_ALL) {
        band = BAND_MW;
      } else if (bandAM == AM_BAND_LW_SW_AIR || bandAM == AM_BAND_LW_SW) {
        band = BAND_SW;
      } else if (bandAM == AM_BAND_LW_MW_AIR || bandAM == AM_BAND_LW_SW_AIR || bandAM == AM_BAND_LW_AIR) {
        band = BAND_AIR;
      } else if (bandAM == AM_BAND_LW || bandAM == AM_BAND_NONE) {
        AMjumptoFM();
      }
      break;
    case BAND_MW:
      if (bandAM == AM_BAND_LW_MW_SW || bandAM == AM_BAND_MW_SW_AIR || bandAM == AM_BAND_MW_SW || bandAM == AM_BAND_ALL) {
        band = BAND_SW;
      } else if (bandAM == AM_BAND_LW_MW_AIR || bandAM == AM_BAND_MW_AIR) {
        band = BAND_AIR;
      } else if (bandAM == AM_BAND_MW || bandAM == AM_BAND_NONE) {
        AMjumptoFM();
      }
      break;
    case BAND_SW:
      if (bandAM == AM_BAND_LW_SW_AIR || bandAM == AM_BAND_MW_SW_AIR || bandAM == AM_BAND_SW_AIR || bandAM == AM_BAND_ALL) {
        band = BAND_AIR;
      } else if (bandAM == AM_BAND_LW_MW_SW || bandAM == AM_BAND_LW_SW || bandAM == AM_BAND_MW_SW || bandAM == AM_BAND_SW || bandAM == AM_BAND_NONE) {
        AMjumptoFM();
      }
      break;
    case BAND_AIR:
      AMjumptoFM();
      break;
#else  // has no air band
    case BAND_LW:
      if (bandAM == AM_BAND_LW_MW || bandAM == AM_BAND_ALL) {
        band = BAND_MW;
      } else if (bandAM == AM_BAND_LW_SW) {
        band = BAND_SW;
      } else if (bandAM == AM_BAND_LW || bandAM == AM_BAND_NONE) {
        AMjumptoFM();
      }
      break;
    case BAND_MW:
      if (bandAM == AM_BAND_MW_SW || bandAM == AM_BAND_ALL) {
        band = BAND_SW;
      } else if (bandAM == AM_BAND_LW_MW) {
        if (bandFM != FM_BAND_NONE) {
          if (bandFM == FM_BAND_FM) band = BAND_FM; else band = BAND_OIRT;
        } else {
          band = BAND_LW;
        }
      } else if (bandAM == AM_BAND_MW || bandAM == AM_BAND_NONE) {
        AMjumptoFM();
      }
      break;
    case BAND_SW:
      if (bandFM != FM_BAND_NONE) {
        if (bandFM == FM_BAND_FM) band = BAND_FM;
        else band = BAND_OIRT;
      } else { // FM be disabled
        if (bandAM == AM_BAND_LW_SW || bandAM == AM_BAND_ALL) {
          band = BAND_LW;
        } else if (bandAM == AM_BAND_MW_SW) {
          band = BAND_MW;
        } else if (bandAM == AM_BAND_SW || bandAM == AM_BAND_NONE) {
          AMjumptoFM();
        }
      }
      break;
#endif
    case BAND_OIRT:
      if (bandFM == FM_BAND_ALL || bandFM == FM_BAND_FM) {
        band = BAND_FM;
      } else if (bandFM == FM_BAND_OIRT) {
        if (bandAM != AM_BAND_NONE) {
          FMjumptoAM();
        } else {
          // do nothing
        }
      }
      break;
    case BAND_FM:
      if (bandAM != AM_BAND_NONE) {
        FMjumptoAM();
      } else {
        if (bandFM == FM_BAND_OIRT || bandFM == FM_BAND_ALL) {
          band = BAND_OIRT;
        } else if (bandFM == FM_BAND_FM) {
          // do nothing
        }
      }
      break;
  }
}

void BANDBUTTONPress() {
  if (seek) radio.setUnMute();
  seek = false;
  if (scandxmode) {
    ShowFreq(5);
    ShowFreq(0);
  } else {
    if (memorystore) {
      EEPROM.writeByte(memorypos + EE_PRESETS_BAND_START, BAND_FM);
      EEPROM.writeUInt((memorypos * 4) + EE_PRESETS_FREQUENCY_START, EE_PRESETS_FREQUENCY);
      EEPROM.commit();
      presets[memorypos].band = BAND_FM;
      presets[memorypos].frequency = EE_PRESETS_FREQUENCY;
      memorystore = false;
      ShowTuneMode();
      if (memoryposstatus == MEM_DARK || memoryposstatus == MEM_EXIST) {
        memoryposstatus = MEM_NORMAL;
        ShowMemoryPos();
      }
    } else {
      if (!usesquelch) radio.setUnMute();
      unsigned long counterold = millis();
      unsigned long counter = millis();
      if (!BWtune && !menu) {
        while (digitalRead(BANDBUTTON) == LOW && counter - counterold <= 1000) counter = millis();

        if (counter - counterold < 1000) {
          if (afscreen) {
            leave = true;
            BuildAdvancedRDS();
            freq_in = 0;
          } else if (advancedRDS) {
            leave = true;
            BuildDisplay();
            freq_in = 0;
            SelectBand();
            ScreensaverTimerReopen();
          } else {
            doBandToggle();
          }
        } else {
          if (band < BAND_GAP) {
            if (advancedRDS && !seek) {
              BuildAFScreen();
              freq_in = 0;
            } else {
              BuildAdvancedRDS();
              freq_in = 0;
            }
          } else {
            WakeToSleep(true);
          }
          while (digitalRead(BANDBUTTON) == LOW && counter - counterold <= 2500) counter = millis();
          if (counter - counterold > 2499) {
            switch (longbandpress) {
              case STANDBY:
                deepSleep();
                break;

              case SCREENOFF:
                screensavertriggered = true;
                MuteScreen(1);
                break;
            }
          }
        }
      }
    }
  }
  while (digitalRead(BANDBUTTON) == LOW) delay(50);
  delay(100);
}

void StoreFrequency() {
  switch (band) {
    case BAND_LW: freqold = frequency_LW; frequency_AM = frequency_LW; break;
    case BAND_MW: freqold = frequency_MW; frequency_AM = frequency_MW; break;
    case BAND_SW: freqold = frequency_SW; frequency_AM = frequency_SW; break;
#ifdef HAS_AIR_BAND
    case BAND_AIR: freqold = frequency_AIR; frequency_AM = frequency_AIR; break;
#endif
  }
  EEPROM.writeUInt(EE_UINT16_FREQUENCY_FM, frequency);
  EEPROM.writeUInt(EE_UINT16_FREQUENCY_OIRT, frequency_OIRT);
  EEPROM.writeUInt(EE_UINT16_FREQUENCY_AM, frequency_AM);
  EEPROM.writeByte(EE_BYTE_BAND, band);
  EEPROM.writeUInt(EE_UINT16_FREQUENCY_LW, frequency_LW);
  EEPROM.writeUInt(EE_UINT16_FREQUENCY_MW, frequency_MW);
  EEPROM.writeUInt(EE_UINT16_FREQUENCY_SW, frequency_SW);
#ifdef HAS_AIR_BAND
  EEPROM.writeUInt(EE_UINT16_FREQUENCY_AIR, frequency_AIR);
#endif
  EEPROM.commit();
}

void LimitAMFrequency() {//todo air
  switch (band) {
    case BAND_LW:
      frequency_AM = frequency_LW;
      if (frequency_AM > LWHighEdgeSet || frequency_AM < LWLowEdgeSet) {
        frequency_AM = LWLowEdgeSet;
      }
      break;
    case BAND_MW:
      frequency_AM = frequency_MW;
      if (frequency_AM > MWHighEdgeSet || frequency_AM < MWLowEdgeSet) {
        frequency_AM = MWLowEdgeSet;
      }
      break;
    case BAND_SW:
      frequency_AM = frequency_SW;
      if (frequency_AM > SWHighEdgeSet || frequency_AM < SWLowEdgeSet) {
        frequency_AM = SWLowEdgeSet;
      }
      break;
  }
}

void DivdeSWMIBand() {
  if (frequency_AM >= FREQ_SW_160M_START && frequency_AM <= FREQ_SW_160M_END) {
    SWMIBandPos = SW_MI_BAND_160M;
    frequency_MIBand_160M = frequency_AM;
    SWMIBandstring = (String) "" + SWMIBandPos + " m";
  } else if (frequency_AM >= FREQ_SW_120M_START && frequency_AM <= FREQ_SW_120M_END) {
    SWMIBandPos = SW_MI_BAND_120M;
    frequency_MIBand_120M = frequency_AM;
    SWMIBandstring = (String) "" + SWMIBandPos + " m";
  } else if (frequency_AM >= FREQ_SW_90M_START && frequency_AM <= FREQ_SW_90M_END) {
    SWMIBandPos = SW_MI_BAND_90M;
    frequency_MIBand_90M = frequency_AM;
    SWMIBandstring = (String) "" + SWMIBandPos + " m";
  } else if (frequency_AM >= FREQ_SW_75M_START && frequency_AM <= FREQ_SW_75M_END) {
    SWMIBandPos = SW_MI_BAND_75M;
    frequency_MIBand_75M = frequency_AM;
    SWMIBandstring = (String) "" + SWMIBandPos + " m";
  } else if (frequency_AM >= FREQ_SW_60M_START && frequency_AM <= FREQ_SW_60M_END) {
    SWMIBandPos = SW_MI_BAND_60M;
    frequency_MIBand_60M = frequency_AM;
    SWMIBandstring = (String) "" + SWMIBandPos + " m";
  } else if (frequency_AM >= FREQ_SW_49M_START && frequency_AM <= FREQ_SW_49M_END) {
    SWMIBandPos = SW_MI_BAND_49M;
    frequency_MIBand_49M = frequency_AM;
    SWMIBandstring = (String) "" + SWMIBandPos + " m";
  } else if (frequency_AM >= FREQ_SW_41M_START && frequency_AM <= FREQ_SW_41M_END) {
    SWMIBandPos = SW_MI_BAND_41M;
    frequency_MIBand_41M = frequency_AM;
    SWMIBandstring = (String) "" + SWMIBandPos + " m";
  } else if (frequency_AM >= FREQ_SW_31M_START && frequency_AM <= FREQ_SW_31M_END) {
    SWMIBandPos = SW_MI_BAND_31M;
    frequency_MIBand_31M = frequency_AM;
    SWMIBandstring = (String) "" + SWMIBandPos + " m";
  } else if (frequency_AM >= FREQ_SW_25M_START && frequency_AM <= FREQ_SW_25M_END) {
    SWMIBandPos = SW_MI_BAND_25M;
    frequency_MIBand_25M = frequency_AM;
    SWMIBandstring = (String) "" + SWMIBandPos + " m";
  } else if (frequency_AM >= FREQ_SW_22M_START && frequency_AM <= FREQ_SW_22M_END) {
    SWMIBandPos = SW_MI_BAND_22M;
    frequency_MIBand_22M = frequency_AM;
    SWMIBandstring = (String) "" + SWMIBandPos + " m";
  } else if (frequency_AM >= FREQ_SW_19M_START && frequency_AM <= FREQ_SW_19M_END) {
    SWMIBandPos = SW_MI_BAND_19M;
    frequency_MIBand_19M = frequency_AM;
    SWMIBandstring = (String) "" + SWMIBandPos + " m";
  } else if (frequency_AM >= FREQ_SW_16M_START && frequency_AM <= FREQ_SW_16M_END) {
    SWMIBandPos = SW_MI_BAND_16M;
    frequency_MIBand_16M = frequency_AM;
    SWMIBandstring = (String) "" + SWMIBandPos + " m";
  } else if (frequency_AM >= FREQ_SW_15M_START && frequency_AM <= FREQ_SW_15M_END) {
    SWMIBandPos = SW_MI_BAND_15M;
    frequency_MIBand_15M = frequency_AM;
    SWMIBandstring = (String) "" + SWMIBandPos + " m";
  } else if (frequency_AM >= FREQ_SW_13M_START && frequency_AM <= FREQ_SW_13M_END) {
    SWMIBandPos = SW_MI_BAND_13M;
    frequency_MIBand_13M = frequency_AM;
    SWMIBandstring = (String) "" + SWMIBandPos + " m";
  } else if (frequency_AM >= FREQ_SW_11M_START && frequency_AM <= FREQ_SW_11M_END) {
    SWMIBandPos = SW_MI_BAND_11M;
    frequency_MIBand_11M = frequency_AM;
    SWMIBandstring = (String) "" + SWMIBandPos + " m";
  } else {
    if (SWMIBandPos > SW_MI_BAND_GAP) {
      SWMIBandPosold = SWMIBandPos;
      SWMIBandstringold = (String) "" + SWMIBandPosold + " m";
    }
    SWMIBandPos = SW_MI_BAND_GAP;
  }

}

void ToggleSWMIBand(bool frequencyup) {
  switch (SWMIBandPosold) {
    case SW_MI_BAND_GAP:
      if (frequencyup) {
        SWMIBandPos = SW_MI_BAND_160M;
        SWMIBandPosold = SWMIBandPos;
        frequency_AM = FREQ_SW_160M_START;
      } else {
        SWMIBandPos = SW_MI_BAND_11M;
        SWMIBandPosold = SWMIBandPos;
        frequency_AM = FREQ_SW_11M_END;
      }
      radio.SetFreqAM(frequency_AM);
      frequency_SW = frequency_AM;
      break;
    case SW_MI_BAND_11M:
      if (frequencyup) {
        SWMIBandstringold = (String) "" + SWMIBandPosold + " m";
        SWMIBandPos = SW_MI_BAND_160M;
        SWMIBandPosold = SWMIBandPos;
        SWMIBandstring = (String) "" + SWMIBandPos + " m";
        frequency_AM = frequency_MIBand_160M == 0 ? FREQ_SW_160M_START : frequency_MIBand_160M;
      } else {
        SWMIBandstringold = (String) "" + SWMIBandPosold + " m";
        SWMIBandPos = SW_MI_BAND_13M;
        SWMIBandPosold = SWMIBandPos;
        SWMIBandstring = (String) "" + SWMIBandPos + " m";
        frequency_AM = frequency_MIBand_13M == 0 ? FREQ_SW_13M_END : frequency_MIBand_13M;
      }
      radio.SetFreqAM(frequency_AM);
      frequency_SW = frequency_AM;
      break;
    case SW_MI_BAND_13M:
      if (frequencyup) {
        SWMIBandstringold = (String) "" + SWMIBandPosold + " m";
        SWMIBandPos = SW_MI_BAND_11M;
        SWMIBandPosold = SWMIBandPos;
        SWMIBandstring = (String) "" + SWMIBandPos + " m";
        frequency_AM = frequency_MIBand_11M == 0 ? FREQ_SW_11M_START : frequency_MIBand_11M;
      } else {
        SWMIBandstringold = (String) "" + SWMIBandPosold + " m";
        SWMIBandPos = SW_MI_BAND_15M;
        SWMIBandPosold = SWMIBandPos;
        SWMIBandstring = (String) "" + SWMIBandPos + " m";
        frequency_AM = frequency_MIBand_15M == 0 ? FREQ_SW_15M_END : frequency_MIBand_15M;
      }
      radio.SetFreqAM(frequency_AM);
      frequency_SW = frequency_AM;
      break;
    case SW_MI_BAND_15M:
      if (frequencyup) {
        SWMIBandstringold = (String) "" + SWMIBandPosold + " m";
        SWMIBandPos = SW_MI_BAND_13M;
        SWMIBandPosold = SWMIBandPos;
        SWMIBandstring = (String) "" + SWMIBandPos + " m";
        frequency_AM = frequency_MIBand_13M == 0 ? FREQ_SW_13M_START : frequency_MIBand_13M;
      } else {
        SWMIBandstringold = (String) "" + SWMIBandPosold + " m";
        SWMIBandPos = SW_MI_BAND_16M;
        SWMIBandPosold = SWMIBandPos;
        SWMIBandstring = (String) "" + SWMIBandPos + " m";
        frequency_AM = frequency_MIBand_16M == 0 ? FREQ_SW_16M_END : frequency_MIBand_16M;
      }
      radio.SetFreqAM(frequency_AM);
      frequency_SW = frequency_AM;
      break;
    case SW_MI_BAND_16M:
      if (frequencyup) {
        SWMIBandstringold = (String) "" + SWMIBandPosold + " m";
        SWMIBandPos = SW_MI_BAND_15M;
        SWMIBandPosold = SWMIBandPos;
        SWMIBandstring = (String) "" + SWMIBandPos + " m";
        frequency_AM = frequency_MIBand_15M == 0 ? FREQ_SW_15M_START : frequency_MIBand_15M;
      } else {
        SWMIBandstringold = (String) "" + SWMIBandPosold + " m";
        SWMIBandPos = SW_MI_BAND_19M;
        SWMIBandPosold = SWMIBandPos;
        SWMIBandstring = (String) "" + SWMIBandPos + " m";
        frequency_AM = frequency_MIBand_19M == 0 ? FREQ_SW_19M_END : frequency_MIBand_19M;
      }
      radio.SetFreqAM(frequency_AM);
      frequency_SW = frequency_AM;
      break;
    case SW_MI_BAND_19M:
      if (frequencyup) {
        SWMIBandstringold = (String) "" + SWMIBandPosold + " m";
        SWMIBandPos = SW_MI_BAND_16M;
        SWMIBandPosold = SWMIBandPos;
        SWMIBandstring = (String) "" + SWMIBandPos + " m";
        frequency_AM = frequency_MIBand_16M == 0 ? FREQ_SW_16M_START : frequency_MIBand_16M;
      } else {
        SWMIBandstringold = (String) "" + SWMIBandPosold + " m";
        SWMIBandPos = SW_MI_BAND_22M;
        SWMIBandPosold = SWMIBandPos;
        SWMIBandstring = (String) "" + SWMIBandPos + " m";
        frequency_AM = frequency_MIBand_22M == 0 ? FREQ_SW_22M_END : frequency_MIBand_22M;
      }
      radio.SetFreqAM(frequency_AM);
      frequency_SW = frequency_AM;
      break;
    case SW_MI_BAND_22M:
      if (frequencyup) {
        SWMIBandstringold = (String) "" + SWMIBandPosold + " m";
        SWMIBandPos = SW_MI_BAND_19M;
        SWMIBandPosold = SWMIBandPos;
        SWMIBandstring = (String) "" + SWMIBandPos + " m";
        frequency_AM = frequency_MIBand_19M == 0 ? FREQ_SW_19M_START : frequency_MIBand_19M;
      } else {
        SWMIBandstringold = (String) "" + SWMIBandPosold + " m";
        SWMIBandPos = SW_MI_BAND_25M;
        SWMIBandPosold = SWMIBandPos;
        SWMIBandstring = (String) "" + SWMIBandPos + " m";
        frequency_AM = frequency_MIBand_25M == 0 ? FREQ_SW_25M_END : frequency_MIBand_25M;
      }
      radio.SetFreqAM(frequency_AM);
      frequency_SW = frequency_AM;
      break;
    case SW_MI_BAND_25M:
      if (frequencyup) {
        SWMIBandstringold = (String) "" + SWMIBandPosold + " m";
        SWMIBandPos = SW_MI_BAND_22M;
        SWMIBandPosold = SWMIBandPos;
        SWMIBandstring = (String) "" + SWMIBandPos + " m";
        frequency_AM = frequency_MIBand_22M == 0 ? FREQ_SW_22M_START : frequency_MIBand_22M;
      } else {
        SWMIBandstringold = (String) "" + SWMIBandPosold + " m";
        SWMIBandPos = SW_MI_BAND_31M;
        SWMIBandPosold = SWMIBandPos;
        SWMIBandstring = (String) "" + SWMIBandPos + " m";
        frequency_AM = frequency_MIBand_31M == 0 ? FREQ_SW_31M_END : frequency_MIBand_31M;
      }
      radio.SetFreqAM(frequency_AM);
      frequency_SW = frequency_AM;
      break;
    case SW_MI_BAND_31M:
      if (frequencyup) {
        SWMIBandstringold = (String) "" + SWMIBandPosold + " m";
        SWMIBandPos = SW_MI_BAND_25M;
        SWMIBandPosold = SWMIBandPos;
        SWMIBandstring = (String) "" + SWMIBandPos + " m";
        frequency_AM = frequency_MIBand_25M == 0 ? FREQ_SW_25M_START : frequency_MIBand_25M;
      } else {
        SWMIBandstringold = (String) "" + SWMIBandPosold + " m";
        SWMIBandPos = SW_MI_BAND_41M;
        SWMIBandPosold = SWMIBandPos;
        SWMIBandstring = (String) "" + SWMIBandPos + " m";
        frequency_AM = frequency_MIBand_41M == 0 ? FREQ_SW_41M_END : frequency_MIBand_41M;
      }
      radio.SetFreqAM(frequency_AM);
      frequency_SW = frequency_AM;
      break;
    case SW_MI_BAND_41M:
      if (frequencyup) {
        SWMIBandstringold = (String) "" + SWMIBandPosold + " m";
        SWMIBandPos = SW_MI_BAND_31M;
        SWMIBandPosold = SWMIBandPos;
        SWMIBandstring = (String) "" + SWMIBandPos + " m";
        frequency_AM = frequency_MIBand_31M == 0 ? FREQ_SW_31M_START : frequency_MIBand_31M;
      } else {
        SWMIBandstringold = (String) "" + SWMIBandPosold + " m";
        SWMIBandPos = SW_MI_BAND_49M;
        SWMIBandPosold = SWMIBandPos;
        SWMIBandstring = (String) "" + SWMIBandPos + " m";
        frequency_AM = frequency_MIBand_49M == 0 ? FREQ_SW_49M_END : frequency_MIBand_49M;
      }
      radio.SetFreqAM(frequency_AM);
      frequency_SW = frequency_AM;
      break;
    case SW_MI_BAND_49M:
      if (frequencyup) {
        SWMIBandstringold = (String) "" + SWMIBandPosold + " m";
        SWMIBandPos = SW_MI_BAND_41M;
        SWMIBandPosold = SWMIBandPos;
        SWMIBandstring = (String) "" + SWMIBandPos + " m";
        frequency_AM = frequency_MIBand_41M == 0 ? FREQ_SW_41M_START : frequency_MIBand_41M;
      } else {
        SWMIBandstringold = (String) "" + SWMIBandPosold + " m";
        SWMIBandPos = SW_MI_BAND_60M;
        SWMIBandPosold = SWMIBandPos;
        SWMIBandstring = (String) "" + SWMIBandPos + " m";
        frequency_AM = frequency_MIBand_60M == 0 ? FREQ_SW_60M_END : frequency_MIBand_60M;
      }
      radio.SetFreqAM(frequency_AM);
      frequency_SW = frequency_AM;
      break;
    case SW_MI_BAND_60M:
      if (frequencyup) {
        SWMIBandstringold = (String) "" + SWMIBandPosold + " m";
        SWMIBandPos = SW_MI_BAND_49M;
        SWMIBandPosold = SWMIBandPos;
        SWMIBandstring = (String) "" + SWMIBandPos + " m";
        frequency_AM = frequency_MIBand_49M == 0 ? FREQ_SW_49M_START : frequency_MIBand_49M;
      } else {
        SWMIBandstringold = (String) "" + SWMIBandPosold + " m";
        SWMIBandPos = SW_MI_BAND_75M;
        SWMIBandPosold = SWMIBandPos;
        SWMIBandstring = (String) "" + SWMIBandPos + " m";
        frequency_AM = frequency_MIBand_75M == 0 ? FREQ_SW_75M_END : frequency_MIBand_75M;
      }
      radio.SetFreqAM(frequency_AM);
      frequency_SW = frequency_AM;
      break;
    case SW_MI_BAND_75M:
      if (frequencyup) {
        SWMIBandstringold = (String) "" + SWMIBandPosold + " m";
        SWMIBandPos = SW_MI_BAND_60M;
        SWMIBandPosold = SWMIBandPos;
        SWMIBandstring = (String) "" + SWMIBandPos + " m";
        frequency_AM = frequency_MIBand_60M == 0 ? FREQ_SW_60M_START : frequency_MIBand_60M;
      } else {
        SWMIBandstringold = (String) "" + SWMIBandPosold + " m";
        SWMIBandPos = SW_MI_BAND_90M;
        SWMIBandPosold = SWMIBandPos;
        SWMIBandstring = (String) "" + SWMIBandPos + " m";
        frequency_AM = frequency_MIBand_90M == 0 ? FREQ_SW_90M_END : frequency_MIBand_90M;
      }
      radio.SetFreqAM(frequency_AM);
      frequency_SW = frequency_AM;
      break;
    case SW_MI_BAND_90M:
      if (frequencyup) {
        SWMIBandstringold = (String) "" + SWMIBandPosold + " m";
        SWMIBandPos = SW_MI_BAND_75M;
        SWMIBandPosold = SWMIBandPos;
        SWMIBandstring = (String) "" + SWMIBandPos + " m";
        frequency_AM = frequency_MIBand_75M == 0 ? FREQ_SW_75M_START : frequency_MIBand_75M;
      } else {
        SWMIBandstringold = (String) "" + SWMIBandPosold + " m";
        SWMIBandPos = SW_MI_BAND_120M;
        SWMIBandPosold = SWMIBandPos;
        SWMIBandstring = (String) "" + SWMIBandPos + " m";
        frequency_AM = frequency_MIBand_120M == 0 ? FREQ_SW_120M_END : frequency_MIBand_120M;
      }
      radio.SetFreqAM(frequency_AM);
      frequency_SW = frequency_AM;
      break;
    case SW_MI_BAND_120M:
      if (frequencyup) {
        SWMIBandstringold = (String) "" + SWMIBandPosold + " m";
        SWMIBandPos = SW_MI_BAND_90M;
        SWMIBandPosold = SWMIBandPos;
        SWMIBandstring = (String) "" + SWMIBandPos + " m";
        frequency_AM = frequency_MIBand_90M == 0 ? FREQ_SW_90M_START : frequency_MIBand_90M;
      } else {
        SWMIBandstringold = (String) "" + SWMIBandPosold + " m";
        SWMIBandPos = SW_MI_BAND_160M;
        SWMIBandPosold = SWMIBandPos;
        SWMIBandstring = (String) "" + SWMIBandPos + " m";
        frequency_AM = frequency_MIBand_160M == 0 ? FREQ_SW_160M_END : frequency_MIBand_160M;
      }
      radio.SetFreqAM(frequency_AM);
      frequency_SW = frequency_AM;
      break;
    case SW_MI_BAND_160M:
      if (frequencyup) {
        SWMIBandstringold = (String) "" + SWMIBandPosold + " m";
        SWMIBandPos = SW_MI_BAND_120M;
        SWMIBandPosold = SWMIBandPos;
        SWMIBandstring = (String) "" + SWMIBandPos + " m";
        frequency_AM = frequency_MIBand_120M == 0 ? FREQ_SW_120M_START : frequency_MIBand_120M;
      } else {
        SWMIBandstringold = (String) "" + SWMIBandPosold + " m";
        SWMIBandPos = SW_MI_BAND_11M;
        SWMIBandPosold = SWMIBandPos;
        SWMIBandstring = (String) "" + SWMIBandPos + " m";
        frequency_AM = frequency_MIBand_11M == 0 ? FREQ_SW_49M_END : frequency_MIBand_11M;
      }
      radio.SetFreqAM(frequency_AM);
      frequency_SW = frequency_AM;
      break;
  }
}
void SelectBand() {
  if (afscreen || advancedRDS) {
    BuildDisplay();
    freq_in = 0;
  }

  if (band > BAND_GAP) {
    if (!screenmute) tft.drawBitmap(249, 4, Speaker, 28, 24, GreyoutColor);
    if (tunemode == TUNE_MI_BAND && band != BAND_SW) tunemode = TUNE_MAN;
    BWreset = true;
    BWset = BWsetAM;
    switch (band) {
      case BAND_LW: freqold = frequency_LW; frequency_AM = frequency_LW; break;
      case BAND_MW: freqold = frequency_MW; frequency_AM = frequency_MW; break;
      case BAND_SW: freqold = frequency_SW; frequency_AM = frequency_SW; break;
#ifdef HAS_AIR_BAND
      case BAND_AIR: freqold = frequency_AIR; frequency_AM = frequency_AIR; break;
#endif
    }
    LimitAMFrequency();
    if (!externaltune && tunemode != TUNE_MEM) CheckBandForbiddenAM();
#ifdef HAS_AIR_BAND
    if (band == BAND_AIR) {
      radio.SetFreqAIR(10700);
    } else {
      radio.SetFreqAM(frequency_AM);
    }
#else
    radio.SetFreqAM(frequency_AM);
#endif
    radio.setAMAttenuation(amgain);
    radio.setAMCoChannel(amcodect, amcodectcount);
    doBW();
    if (!screenmute) {
          // RDS labels not drawn on AM bands (LW/MW/SW)
      tft.drawBitmap(68, 5, RDSLogo, 35, 22, GreyoutColor);
      tft.fillRoundRect(249, 57, 30, 18, 2, GreyoutColor);
      tftPrint(0, "iMS", 265, 59, BackgroundColor, GreyoutColor, 16);
      tft.fillRoundRect(287, 57, 30, 18, 2, GreyoutColor);
      tftPrint(0, "EQ", 301, 59, BackgroundColor, GreyoutColor, 16);
      tftReplace(-1, "MHz", "kHz", 258, 76, ActiveColor, ActiveColorSmooth, BackgroundColor, 28);
      // todo
      // if (band == AM_BAND_AIR) tftPrint(-1, "MHz", 258, 76, ActiveColor, ActiveColorSmooth, 28);
      // else tftPrint(-1, "KHz", 258, 76, ActiveColor, ActiveColorSmooth, 28);
    }    
	

  } else {
    if (tunemode == TUNE_MI_BAND) tunemode = TUNE_MAN;

    if (!leave) {
      radio.power(0);
      delay(50);
      if (band == BAND_FM) radio.SetFreq(frequency);
      if (band == BAND_OIRT) radio.SetFreq(frequency_OIRT);
    }

    BWreset = true;
    BWset = BWsetFM;
    freqold = frequency_AM;
    if (!externaltune && tunemode != TUNE_MEM) CheckBandForbiddenFM();
    doBW();
    if (radio.rds.region == 0) {
      tftPrint(-1, "PI:", 212, 193, ActiveColor, ActiveColorSmooth, 16);
    } else {
      tftPrint(-1, "PI:", 212, 184, ActiveColor, ActiveColorSmooth, 16);
      tftPrint(-1, "ID:", 212, 201, ActiveColor, ActiveColorSmooth, 16);
    }
    tftPrint(-1, "PS:", 3, 193, ActiveColor, ActiveColorSmooth, 16);
    tftPrint(-1, "RT:", 3, 221, ActiveColor, ActiveColorSmooth, 16);
    tftPrint(-1, "PTY:", 3, 163, ActiveColor, ActiveColorSmooth, 16);

    tftReplace(-1, "kHz", "MHz", 258, 76, ActiveColor, ActiveColorSmooth, BackgroundColor, 28);
  }

      if (!leave) radio.clearRDS(fullsearchrds);
  if (!screenmute && !afscreen && !advancedRDS) {
    BuildDisplay();
    lastDrawnBand = 255;
}
  ShowFreq(0);
  if (!screenmute) {
    tft.fillRect(113, 38, 124, 4, BackgroundColor);
    ShowErrors();
    if (band < BAND_GAP) {
      if (radio.rds.region == 0) {
        tftPrint(-1, "PI:", 212, 193, ActiveColor, ActiveColorSmooth, 16);
      } else {
        tftPrint(-1, "PI:", 212, 184, ActiveColor, ActiveColorSmooth, 16);
        tftPrint(-1, "ID:", 212, 201, ActiveColor, ActiveColorSmooth, 16);
      }
      tftPrint(-1, "PS:", 3, 193, ActiveColor, ActiveColorSmooth, 16);
      tftPrint(-1, "RT:", 3, 221, ActiveColor, ActiveColorSmooth, 16);
      tftPrint(-1, "PTY:", 3, 163, ActiveColor, ActiveColorSmooth, 16);
      showPTY();
      showRadioText();
      showPI();
    }
    updateiMS();
    updateEQ();
    ShowTuneMode();
    ShowStepSize();


    tftPrint(-1, myLanguage[language][102], 70, 32, BackgroundColor, BackgroundColor, 16);
    tftPrint(-1, myLanguage[language][103], 70, 32, BackgroundColor, BackgroundColor, 16);
    tftPrint(-1, myLanguage[language][104], 70, 32, BackgroundColor, BackgroundColor, 16);
    tftPrint(-1, myLanguage[language][105], 70, 32, BackgroundColor, BackgroundColor, 16);
    tftPrint(-1, myLanguage[language][106], 70, 32, BackgroundColor, BackgroundColor, 16);

#ifdef HAS_AIR_BAND
    tftPrint(-1, myLanguage[language][223], 70, 32, BackgroundColor, BackgroundColor, 16);
#endif

    switch (band) {
      case BAND_LW: tftPrint(-1, myLanguage[language][102], 70, 32, (bandforbidden ? GreyoutColor : PrimaryColor), (bandforbidden ? BackgroundColor : PrimaryColorSmooth), 16); break;
      case BAND_MW: tftPrint(-1, myLanguage[language][103], 70, 32, (bandforbidden ? GreyoutColor : PrimaryColor), (bandforbidden ? BackgroundColor : PrimaryColorSmooth), 16); break;
      case BAND_SW: tftPrint(-1, myLanguage[language][104], 70, 32, (bandforbidden ? GreyoutColor : PrimaryColor), (bandforbidden ? BackgroundColor : PrimaryColorSmooth), 16); break;
      case BAND_FM: tftPrint(-1, myLanguage[language][105], 70, 32, (bandforbidden ? GreyoutColor : PrimaryColor), (bandforbidden ? BackgroundColor : PrimaryColorSmooth), 16); break;
      case BAND_OIRT: tftPrint(-1, myLanguage[language][106], 70, 32, (bandforbidden ? GreyoutColor : PrimaryColor), (bandforbidden ? BackgroundColor : PrimaryColorSmooth), 16); break;

#ifdef HAS_AIR_BAND
      case BAND_AIR: tftPrint(-1, myLanguage[language][223], 70, 32, (bandforbidden ? GreyoutColor : PrimaryColor), (bandforbidden ? BackgroundColor : PrimaryColorSmooth), 16); break;
#endif
    }
  }
  leave = false;
}

void BWButtonPress() {
  if (seek) radio.setUnMute();
  seek = false;
  if (scandxmode) {
    unsigned long counterold = millis();
    unsigned long counter = millis();
    while (digitalRead(BWBUTTON) == LOW && counter - counterold <= 1000) counter = millis();

    if (counter - counterold < 1000) {
      ShowFreq(5);
      ShowFreq(0);
    } else {
      cancelDXScan();
    }
  } else {
    if (!usesquelch) radio.setUnMute();
    if (!BWtune && !menu) {
      if (!screenmute) tft.drawBitmap(249, 4, Speaker, 28, 24, GreyoutColor);
      unsigned long counterold = millis();
      unsigned long counter = millis();
      while (digitalRead(BWBUTTON) == LOW && counter - counterold <= 1000) counter = millis();

      if (counter - counterold < 1000) {
        BuildBWSelector();
        freq_in = 0;
        BWtune = true;
        BWtemp = BWset;
      } else {
        if (band == BAND_FM || band == BAND_OIRT) {
          doStereoToggle();
        } else {
          BuildBWSelector();
          freq_in = 0;
          BWtune = true;
        }
      }
    }
  }
  while (digitalRead(BWBUTTON) == LOW) delay(50);
  delay(100);
}

void doStereoToggle() {
  if (StereoToggle) {
    if (!screenmute) {
      tft.drawBitmap(32, 5, Stereo, 32, 22, BackgroundColor);
      tft.drawBitmap(38, 5, Mono, 22, 22, SecondaryColor);
    }
    radio.setMono(true);
    StereoToggle = false;
  } else {
    if (!screenmute) {
      tft.drawBitmap(38, 5, Mono, 22, 22, BackgroundColor);
      tft.drawBitmap(32, 5, Stereo, 32, 22, GreyoutColor);
    }
    radio.setMono(false);
    Stereostatusold = false;
    StereoToggle = true;
  }
  EEPROM.writeByte(EE_BYTE_STEREO, StereoToggle);
  EEPROM.commit();
}

void ModeButtonPress() {
  if (seek) radio.setUnMute();
  seek = false;
  if (scandxmode) {
    ShowFreq(5);
    ShowFreq(0);
  } else {
    if (!usesquelch) radio.setUnMute();
    if (advancedRDS) {
      BuildDisplay();
      freq_in = 0;
      SelectBand();
      ScreensaverTimerReopen();
    } else if (afscreen) {
      if (afpagenr == 1) afpagenr = 2; else if (afpagenr == 2 && afpage) afpagenr = 3; else afpagenr = 1;
      BuildAFScreen();
      freq_in = 0;
    } else {
      if (!BWtune && !menu) {
        if (!screenmute) {
          tft.drawBitmap(249, 4, Speaker, 28, 24, GreyoutColor);
        }
        memorystore = false;
        unsigned long counterold = millis();
        unsigned long counter = millis();
        while (digitalRead(MODEBUTTON) == LOW && counter - counterold <= 1000) counter = millis();

        if (counter - counterold <= 1000) {
          doTuneMode();
        } else {
              if (!BWtune && !menu) {
      menuoption = ITEM1;
      menupage = INDEX;
      menuitem = 0;
#ifdef DYNAMIC_SPI_SPEED
      if (spispeed == 7) tft.setSPISpeed(40);
#endif
                                PSSprite.unloadFont();
          PSSprite.loadFont(FONT16);
          menu = true; menuopen = false; extern void openPinScreen();
          openPinScreen();
          freq_in = 0;
          if (screensaverset) ScreensaverTimerReopen();

    }

        }
      } else {
        if (menuopen && !submenu) {
          ButtonPress();
        } else if (!submenu) {
          OStatusold = 1000;
          Stereostatusold = false;
          SStatusold = 2000;
          BWOld = 0;
          radio.clearRDS(fullsearchrds);
          RDSstatus = false;
          if (frequency % 10 != 0) {
            if (fmdefaultstepsize == 1) Round100K(frequency); else Round50K(frequency);
            EEPROM.writeUInt(EE_UINT16_FREQUENCY_FM, frequency);
          }
          CheckBandForbiddenFM();
          CheckBandForbiddenAM();
          if (!usesquelch) radio.setUnMute();
          MWLowEdgeSet = mwstepsize == false ? FREQ_MW_LOW_EDGE_MIN_9K : FREQ_MW_LOW_EDGE_MIN_10K;
          MWHighEdgeSet = mwstepsize == false ? FREQ_MW_HIGH_EDGE_MAX_9K : FREQ_MW_HIGH_EDGE_MAX_10K;
          doBandSelectionFM();
          doBandSelectionAM();
          ScreensaverTimerSet(screensaverOptions[screensaverset]);
          if (screensaverset) ScreensaverTimerRestart();
          endMenu();
        } else {
          if (submenu) {
            if (menuopen) {
              if (menupage == CONNECTIVITY && menuoption == ITEM2) { if (!wifi) { Server.end(); Udp.stop(); WiFi.disconnect(true); WiFi.mode(WIFI_OFF); } else {
                tryWiFi();
                delay(2000);
              } }
              if (menupage == DISPLAYSETTINGS && menuoption == ITEM5) {
                doTheme();
              }
              menuopen = false;
            }
            submenu = false;
            menuoption = ITEM1;
            menupage = INDEX;
            menuitem = 0;
            PSSprite.unloadFont();
            if (language == LANGUAGE_CHS) PSSprite.loadFont(FONT16); else PSSprite.loadFont(FONT16);
            BuildMenu();
            freq_in = 0;
          }
        }
      }
    }
  }
  while (digitalRead(MODEBUTTON) == LOW) delay(50);
  delay(100);
}

void ShowStepSize() {
  if (!advancedRDS) {
    tft.fillRect(191, 38, 15, 4, GreyoutColor);
    tft.fillRect(222, 38, 15, 4, GreyoutColor);
    if (band < BAND_GAP) tft.fillRect(113, 38, 15, 4, GreyoutColor); else if (band != BAND_LW && band != BAND_MW) tft.fillRect(129, 38, 15, 4, GreyoutColor);
    if (band < BAND_GAP) tft.fillRect(144, 38, 15, 4, GreyoutColor); else tft.fillRect(159, 38, 15, 4, GreyoutColor);
    if (stepsize == 1) tft.fillRect(222, 38, 15, 4, InsignificantColor);
    if (stepsize == 2) tft.fillRect(191, 38, 15, 4, InsignificantColor);
    if (stepsize == 3) {
      if (band < BAND_GAP) tft.fillRect(144, 38, 15, 4, InsignificantColor); else tft.fillRect(159, 38, 15, 4, InsignificantColor);
    }
    if (stepsize == 4) {
      if (band < BAND_GAP) tft.fillRect(113, 38, 15, 4, InsignificantColor); else tft.fillRect(129, 38, 15, 4, InsignificantColor);
    }
  }
}

void Round30K(unsigned int freq) {
  if (freq % FREQ_OIRT_STEP_30K == 1) {
    frequency_OIRT = (freq + 1);
  } else if (freq % FREQ_OIRT_STEP_30K == 0) {
    frequency_OIRT = (freq - 1);
  }
}

void Round50K(unsigned int freq) {
  if (freq % 10 < 3) {
    frequency = (freq - freq % 10);
  } else if (freq % 10 > 2 && freq % 10 < 8) {
    frequency = (freq - (freq % 10 - 5));
  } else if (freq % 10 > 7) {
    frequency = (freq - (freq % 10) + 10);
  }
}

void Round100K(unsigned int freq) {
  if (freq % 10 < 5) {
    frequency = (freq - freq % 10);
  } else {
    frequency = (freq - (freq % 10) + 10);
  }
}

void Round200K(unsigned int freq) {
  frequency = (freq / 10) * 10;

  if (freq % 10 >= 5) frequency += 10;
  if ((frequency / 100) % 2 == 0) frequency += 10;
  if (frequency > 10800) frequency = 10790;
  if (frequency % 20 == 0 && (frequency / 10) % 2 == 0) frequency -= 10;
}

void Round5K(unsigned int freqAM) {
  if (freqAM % 10 < 3) {
    frequency_AM = (freqAM - freqAM % 10);
  } else if (freqAM % 10 > 2 && freqAM % 10 < 8) {
    frequency_AM = (freqAM - (freqAM % 10 - 5));
  } else if (freqAM % 10 > 7) {
    frequency_AM = (freqAM - (freqAM % 10) + 10);
  }
}

void RoundStep() {//todo air
  if (band == BAND_FM) {
    unsigned int freq = frequency;
    switch (fmdefaultstepsize) {
      case 0: Round50K(freq); break;
      case 1: Round100K(freq); break;
      case 2: Round200K(freq); break;
    }
    radio.SetFreq(frequency);
  } else if (band == BAND_OIRT) {
    Round30K(frequency_OIRT);
    radio.SetFreq(frequency_OIRT);
  } else {
    if (band == BAND_LW) {
      unsigned int freq = frequency_AM / (mwstepsize == false ? FREQ_MW_STEP_9K : FREQ_MW_STEP_10K);
      frequency_AM = freq * (mwstepsize == false ? FREQ_MW_STEP_9K : FREQ_MW_STEP_10K);
      frequency_LW = frequency_AM;
      radio.SetFreqAM(frequency_AM);
    } else if (band == BAND_MW) {
      unsigned int freq = frequency_AM / (mwstepsize == false ? FREQ_MW_STEP_9K : FREQ_MW_STEP_10K);
      frequency_AM = freq * (mwstepsize == false ? FREQ_MW_STEP_9K : FREQ_MW_STEP_10K);
      frequency_MW = frequency_AM;
      radio.SetFreqAM(frequency_AM);
    } else if (band == BAND_SW) {
      Round5K(frequency_AM);
      frequency_SW = frequency_AM;
      radio.SetFreqAM(frequency_AM);
    }
  }

  StoreFrequency();

  while (digitalRead(ROTARY_BUTTON) == LOW) delay(50);
}

void ButtonPress() {
  if (seek) radio.setUnMute();
  seek = false;
  if (scandxmode) {
    ShowFreq(5);
    ShowFreq(0);
  } else {
    if (!usesquelch) radio.setUnMute();
    if (advancedRDS) {
      BuildDisplay();
      freq_in = 0;
      SelectBand();
    }
    if (!BWtune && !menu) {
      if (tunemode == TUNE_MEM) {
        if (!memorystore) {
          memorystore = true;
          if (!IsStationEmpty()) memoryposstatus = MEM_EXIST;
          else memoryposstatus = MEM_NORMAL;
          ShowMemoryPos();

          ShowTuneMode();
        } else {
          memorystore = false;
          StoreMemoryPos(memorypos);

          ShowTuneMode();
          if (memoryposstatus == MEM_DARK || memoryposstatus == MEM_EXIST) {
            memoryposstatus = MEM_NORMAL;
            ShowMemoryPos();
          }
        }
      } else {
        if (!screenmute) tft.drawBitmap(249, 4, Speaker, 28, 24, GreyoutColor);
        unsigned long counterold = millis();
        unsigned long counter = millis();
        while (digitalRead(ROTARY_BUTTON) == LOW && counter - counterold <= 1000) counter = millis();

        if (counter - counterold < 1000) {
          if (tunemode == TUNE_MAN) {
            stepsize++;
            if (band == BAND_SW || band < BAND_GAP) {
              if (stepsize > 4) stepsize = 0;
            } else {
              if (stepsize > 3) stepsize = 0;
            }

            if (!screenmute) ShowStepSize();

            EEPROM.writeByte(EE_BYTE_STEPSIZE, stepsize);
            EEPROM.commit();
            if (stepsize == 0) {
              RoundStep();
              ShowFreq(0);
            }
          }
        } else {
          if (band < BAND_GAP) {
            switch (addRowToCSV()) {
              case 0: ShowFreq(2); break;
              case 1: ShowFreq(3); break;
              case 2: ShowFreq(4); break;
            }
            delay(200);
            if (edgebeep) EdgeBeeper();
            while (digitalRead(ROTARY_BUTTON) == LOW) delay(50);
            ShowFreq(0);
          } else {
            if (band == BAND_SW && tunemode != TUNE_MEM) {
              nowToggleSWMIBand = !nowToggleSWMIBand;
              tunemode = TUNE_MAN;
              EEPROM.writeByte(EE_BYTE_BANDAUTOSW, nowToggleSWMIBand);
              EEPROM.commit();
              if (!screenmute) {
                tftPrint(0, "AUTO", 22, 60, BackgroundColor, BackgroundColor, 16);
                tftPrint(0, "BAND", 22, 60, BackgroundColor, BackgroundColor, 16);
              }
              doTuneMode();
              ShowTuneMode();
              PlayMorseChar('E');
            }
          }
        }
      }
      if (screensaverset) {
        ScreensaverTimerRestart();
      }
    } else {
      if (menu) DoMenu();
      if (BWtune) {
        if (BWsettemp == 18 || BWsettemp == 19) {
          if (BWsettemp == 18) iMSset = !iMSset;
          if (BWsettemp == 19) EQset = !EQset;
          if (!iMSset && !EQset) iMSEQ = 0;
          if (iMSset && EQset) iMSEQ = 2;
          if (!iMSset && EQset) iMSEQ = 3;
          if (iMSset && !EQset) iMSEQ = 4;
          EEPROM.writeByte(EE_BYTE_IMSSET, iMSset);
          EEPROM.writeByte(EE_BYTE_EQSET, EQset);
          EEPROM.commit();
          updateiMS();
          updateEQ();
          if (XDRGTKUSB || XDRGTKTCP) DataPrint("G" + String(!EQset) + String(!iMSset) + "\n");
          showBWSelector();
          if (band < BAND_GAP) {
            drawButton((BWsettemp == 20 ? "OK" : BWButtonLabelsFM[BWsettemp - 1]), BWsettemp - 1, (BWset == BWsettemp || (BWsettemp == 17 && BWset == 0) || (BWsettemp == 18 && !iMSset) || (BWsettemp == 19 && !EQset) ? true : false), true);
          } else {
            drawButton((BWsettemp == 20 ? "OK" : BWButtonLabelsAM[BWsettemp - 1]), BWsettemp - 1, (BWset == BWsettemp || (BWsettemp == 17 && BWset == 0) || (BWsettemp == 18 && !iMSset) || (BWsettemp == 19 && !EQset) ? true : false), true);
          }
        } else if (BWsettemp == 20) {
          BuildDisplay();
          freq_in = 0;
          SelectBand();
        } else {
          doBW();
          showBWSelector();
          if (band < BAND_GAP) {
            drawButton((BWsettemp == 20 ? "OK" : BWButtonLabelsFM[BWsettemp - 1]), BWsettemp - 1, (BWset == BWsettemp || (BWsettemp == 17 && BWset == 0) || (BWsettemp == 18 && !iMSset) || (BWsettemp == 19 && !EQset) ? true : false), true);
          } else {
            drawButton((BWsettemp == 20 ? "OK" : BWButtonLabelsAM[BWsettemp - 1]), BWsettemp - 1, (BWset == BWsettemp || (BWsettemp == 17 && BWset == 0) || (BWsettemp == 18 && !iMSset) || (BWsettemp == 19 && !EQset) ? true : false), true);
          }
        }
      }
    }
  }
  while (digitalRead(ROTARY_BUTTON) == LOW) delay(50);
}

void KeyUp() {
  rotary = 0;
  if (scandxmode) {
    ShowFreq(1);
    ShowFreq(0);
  } else {
    if (!afscreen) {
      if (!BWtune && !menu) {
        switch (tunemode) {
          case TUNE_MAN:
            TuneUp();
            break;

          case TUNE_AUTO:
            direction = true;
            seek = true;
            seekinit = true;
            rotarycounter = 0;
            Seek(direction);
            break;

          case TUNE_MEM:
            memorypos++;
            if (memorypos > EE_PRESETS_CNT - 1) memorypos = 0;
            if (!memorystore) {
              while (IsStationEmpty()) {
                memorypos++;
                if (memorypos > EE_PRESETS_CNT - 1) {
                  memorypos = 0;
                  break;
                }
              }
            }
            if (!memorystore) {
              DoMemoryPosTune();
            } else {
              if (!IsStationEmpty()) memoryposstatus = MEM_EXIST; else memoryposstatus = MEM_DARK;
            }
            ShowMemoryPos();
            EEPROM.writeByte(EE_BYTE_MEMORYPOS, memorypos);
            EEPROM.commit();
            break;

          case TUNE_MI_BAND:
            if (showSWMIBand) {
              if (displayflip) {
                ToggleSWMIBand(true);
              } else {
                ToggleSWMIBand(REVERSE);
              }
            }
            break;
        }
      }
      if (XDRGTKUSB || XDRGTKTCP) {
        if (band == BAND_FM) DataPrint("M0\nT" + String((frequency * 10)) + "\n"); else if (band == BAND_OIRT) DataPrint("M0\nT" + String((frequency_OIRT * 10)) + "\n"); else DataPrint("M1\nT" + String(frequency_AM) + "\n");
      }
            if (!menu) {
        if (!memorystore) {
          if (memtune) radio.clearRDS(fullsearchrds);
          memtune = false;
          ShowFreq(0);
          store = true;
        }
      } else {
        MenuUpDown(true);
      }
    }
  }
}

void KeyDown() {
  rotary = 0;
  if (scandxmode) {
    ShowFreq(1);
    ShowFreq(0);
  } else {
    if (!afscreen) {
      if (!BWtune && !menu) {
        switch (tunemode) {
          case TUNE_MAN:
            TuneDown();
            break;

          case TUNE_AUTO:
            direction = false;
            seek = true;
            seekinit = true;
            rotarycounter = 0;
            Seek(direction);
            break;

          case TUNE_MEM:
            memorypos--;
            if (memorypos > EE_PRESETS_CNT - 1) memorypos = EE_PRESETS_CNT - 1;
            if (!memorystore) {
              while (IsStationEmpty()) {
                memorypos--;
                if (memorypos > EE_PRESETS_CNT - 1) {
                  memorypos = EE_PRESETS_CNT - 1;
                  break;
                }
              }
            }
            if (!memorystore) {
              DoMemoryPosTune();
            } else {
              if (!IsStationEmpty()) memoryposstatus = MEM_EXIST; else memoryposstatus = MEM_DARK;
            }
            ShowMemoryPos();
            EEPROM.writeByte(EE_BYTE_MEMORYPOS, memorypos);
            EEPROM.commit();
            break;

          case TUNE_MI_BAND:
            if (showSWMIBand) {
              if (displayflip) {
                ToggleSWMIBand(REVERSE);
              } else {
                ToggleSWMIBand(true);
              }
            }
            break;
        }
      }
      if (XDRGTKUSB || XDRGTKTCP) {
        if (band == BAND_FM) DataPrint("M0\nT" + String((frequency * 10)) + "\n"); else if (band == BAND_OIRT) DataPrint("M0\nT" + String((frequency_OIRT * 10)) + "\n"); else DataPrint("M1\nT" + String(frequency_AM) + "\n");
      }
            if (!menu) {
        if (!memorystore) {
          if (memtune) radio.clearRDS(fullsearchrds);
          memtune = false;
          ShowFreq(0);
          store = true;
        }
      } else {
        MenuUpDown(false);
      }
    }
  }
}

bool IsStationEmpty() {
  if (presets[memorypos].band == BAND_FM && presets[memorypos].frequency == EE_PRESETS_FREQUENCY) {
    return true;
  }
  return false;
}

bool IsFrequencyUsed(unsigned int freq) {
  bool result = false;
  for (byte x = scanstart; x <= scanstop; x++) {
    if ((presets[x].band == BAND_FM || presets[x].band == BAND_OIRT) && presets[x].frequency == freq) {
      result = true;
      break;
    }
  }
  return result;
}

void ShowMemoryPos() {
  if (tunemode == TUNE_MEM) {
    int memposcolor = 0;
    int memposcolorsmooth = 0;

    if (!memorystore) {
      if (IsStationEmpty()) memoryposstatus = MEM_DARK; else memoryposstatus = MEM_NORMAL;
    }

    switch (memoryposstatus) {
      case MEM_DARK:
        memposcolor = InsignificantColor;
        memposcolorsmooth = InsignificantColorSmooth;
        break;

      case MEM_NORMAL:
        memposcolor = PrimaryColor;
        memposcolorsmooth = PrimaryColorSmooth;
        break;

      case MEM_EXIST:
        memposcolor = SignificantColor;
        memposcolorsmooth = SignificantColorSmooth;
        break;
    }
    if (advancedRDS) {
      tftReplace(-1, String(memoryposold + 1), String(memorypos + 1), 215, 36, SecondaryColor, SecondaryColorSmooth, BackgroundColor, 16);
    } else {
      tftReplace(-1, String(memoryposold + 1), String(memorypos + 1), 50, 32, memposcolor, memposcolorsmooth, BackgroundColor, 16);
    }
    memoryposold = memorypos;
  } else {
    if (advancedRDS) {
      tftPrint(-1, String(memorypos + 1), 215, 36, BackgroundColor, BackgroundColor, 16);
    } else {
      tftPrint(-1, String(memorypos + 1), 50, 32, BackgroundColor, BackgroundColor, 16);
    }
  }
}

void DoMemoryPosTune() {
#ifdef DYNAMIC_SPI_SPEED
  if (spispeed == 7) tft.setSPISpeed(50);
#endif
  radio.clearRDS(fullsearchrds);

  // Process empty stations
  if (IsStationEmpty()) {
    memoryposstatus = MEM_DARK;
    return;
  } else {
    memoryposstatus = MEM_NORMAL;
  }

  if (band != presets[memorypos].band) {
    band = presets[memorypos].band;
    SelectBand();
  } else {
    band = presets[memorypos].band;
  }

  switch (band) {
    case BAND_FM:
      frequency = presets[memorypos].frequency;
      radio.SetFreq(frequency);
      break;
    case BAND_OIRT:
      frequency_OIRT = presets[memorypos].frequency;
      radio.SetFreq(frequency_OIRT);
      break;
    case BAND_LW:
      frequency_LW = presets[memorypos].frequency;
      radio.SetFreqAM(frequency_LW);
      break;
    case BAND_MW:
      frequency_MW = presets[memorypos].frequency;
      radio.SetFreqAM(frequency_MW);
      break;
    case BAND_SW:
      frequency_SW = presets[memorypos].frequency;
      radio.SetFreqAM(frequency_SW);
      break;
#ifdef HAS_AIR_BAND
    case BAND_AIR:
      frequency_AIR = presets[memorypos].frequency;
      // radio.SetFreq(frequency_AIR); // todo
      radio.SetFreqAM(10700); // todo
      break;
#endif
  }

  if (band == BAND_FM || band == BAND_OIRT) {
    StereoToggle = presets[memorypos].ms;
    if (!StereoToggle) {
      Stereostatusold = false;
      tft.drawBitmap(32, 5, Stereo, 32, 22, BackgroundColor);
      tft.drawBitmap(38, 5, Mono, 22, 22, SecondaryColor);
    } else {
      Stereostatusold = false;
      tft.drawBitmap(38, 5, Mono, 22, 22, BackgroundColor);
      tft.drawBitmap(32, 5, Stereo, 32, 22, GreyoutColor);
    }
  }

  if (RDSSPYUSB) Serial.print("G:\r\nRESET-------\r\n\r\n");
  if (RDSSPYTCP) RemoteClient.print("G:\r\nRESET-------\r\n\r\n");
  if (XDRGTKUSB || XDRGTKTCP) DataPrint("T" + String((frequency + ConverterSet * 100) * 10) + "\n");

  String stationText = "";
  if (presets[memorypos].RDSPS[0] != '\0') {
    for (byte i = 0; i < 9; i++) stationText += presets[memorypos].RDSPS[i];
  }

  if (presets[memorypos].RDSPI[0] != '\0') {
    for (byte i = 0; i < 4; i++) {
      radio.rds.picode[i] = presets[memorypos].RDSPI[i];
    }
    radio.rds.picode[4] = ' ';
    radio.rds.picode[5] = ' ';
    radio.rds.picode[6] = '\0';
    radio.rds.correctPI = (uint16_t)strtol(radio.rds.picode, NULL, 16);
  } else {
    for (byte i = 0; i < 6; i++) {
      radio.rds.picode[i] = '\0';
    }
  }

  radio.rds.stationName = stationText;

  BWset = presets[memorypos].bw;
  doBW();
  memtune = true;
  memreset = true;
  rdsflagreset = false;
  findMemoryAF = true;
  ShowFreq(0);
}

void ShowFreq(int mode) {
  if (!setupmode && !fmListOpen && (band == BAND_LW || band == BAND_MW || band == BAND_SW)) {
    int16_t nx = calcRetroX();
    if (nx != lastRetroX) DrawRetroScale(false);
  }
  if (!setupmode) {
    if (band != BAND_FM && band != BAND_OIRT) {
      if (freqold < 2000 && frequency_AM >= 2000 && stepsize == 0) if (frequency_AM != 27000 && freqold != 144) radio.SetFreqAM(2000);
      if (freqold >= 2000 && frequency_AM < 2000 && stepsize == 0) if (frequency_AM != 144 && freqold != 27000) radio.SetFreqAM(1998);
    }
  }

  if (band > BAND_GAP) {
    switch (band) {
      case BAND_LW: frequency_AM = frequency_LW; break;
      case BAND_MW: frequency_AM = frequency_MW; break;
      case BAND_SW: frequency_AM = frequency_SW; break;
#ifdef HAS_AIR_BAND
      case BAND_AIR: frequency_AM = frequency_AIR; break; // todo air
#endif
    }

    if (!screenmute) {
      FrequencySprite.fillSprite(BackgroundColor);

      switch (freqfont) {
        case 0: FrequencySprite.loadFont(FREQFONT0); break;
        case 1: FrequencySprite.loadFont(FREQFONT1); break;
        case 2: FrequencySprite.loadFont(FREQFONT2); break;
        case 3: FrequencySprite.loadFont(FREQFONT3); break;
        case 4: FrequencySprite.loadFont(FREQFONT4); break;
        case 5: FrequencySprite.loadFont(FREQFONT5); break;
      }

      FrequencySprite.setTextDatum(TR_DATUM);
      FrequencySprite.setTextColor(FreqColor, FreqColorSmooth, false);
      if (band == BAND_AIR) {
        FrequencySprite.drawString(String(frequency_AM / 1000) + "." + String(frequency_AM % 1000) + " ", 218, -6);
      } else {
        FrequencySprite.drawString(String(frequency_AM) + " ", 218, -6);
      }
      FrequencySprite.unloadFont();
      FrequencySprite.setTextColor(PrimaryColor, PrimaryColorSmooth, false);
      FrequencySprite.setTextDatum(TL_DATUM);
      FrequencySprite.loadFont(FONT16);

      if (band == BAND_SW && showSWMIBand) {
      DivdeSWMIBand();
      updateSWMIBand();
      }

      FrequencySprite.unloadFont();
      FrequencySprite.pushSprite(46, 46);
    }

    freqold = frequency_AM;
  } else {
    unsigned int freq = 0;
    if (band == BAND_FM) freq = frequency + ConverterSet * 100;
    if (band == BAND_OIRT) freq = frequency_OIRT;

    if (!screenmute) {
      if (advancedRDS) {
        for (int i = 0; i < 33; i++) tft.fillCircle((6 * i) + 10, 133, 2, GreyoutColor);
        tftReplace(1, String(freqold / 100) + "." + (freqold % 100 < 10 ? "0" : "") + String(freqold % 100), String(freq / 100) + "." + (freq % 100 < 10 ? "0" : "") + String(freq % 100), 273, 35, PrimaryColor, PrimaryColorSmooth, BackgroundColor, 16);
        freqold = freq;
      } else if (afscreen) {
        tftReplace(1, String(freqold / 100) + "." + (freqold % 100 < 10 ? "0" : "") + String(freqold % 100) + " MHz", String(freq / 100) + "." + (freq % 100 < 10 ? "0" : "") + String(freq % 100), 290, 201, BWAutoColor, BWAutoColorSmooth, BackgroundColor, 16);
        freqold = freq;
      } else {
        switch (freqfont) {
          case 0: FrequencySprite.loadFont(FREQFONT0); break;
          case 1: FrequencySprite.loadFont(FREQFONT1); break;
          case 2: FrequencySprite.loadFont(FREQFONT2); break;
          case 3: FrequencySprite.loadFont(FREQFONT3); break;
          case 4: FrequencySprite.loadFont(FREQFONT4); break;
          case 5: FrequencySprite.loadFont(FREQFONT5); break;
        }

        FrequencySprite.fillSprite(BackgroundColor);

        if (mode == 0) {
          FrequencySprite.setTextDatum(TR_DATUM);
          FrequencySprite.setTextColor(FreqColor, FreqColorSmooth, false);
        } else {
          FrequencySprite.unloadFont();
          FrequencySprite.setTextColor(ActiveColor, ActiveColorSmooth, false);
          FrequencySprite.setTextDatum(TC_DATUM);
          if (language == LANGUAGE_CHS) FrequencySprite.loadFont(FONT16); else FrequencySprite.loadFont(FONT16);
        }

        switch (mode) {
          case 0:
            FrequencySprite.drawString(String(freq / 100) + "." + (freq % 100 < 10 ? "0" : "") + String(freq % 100) + " ", 218, -6);
            freqold = freq;
            break;

          case 1: Infoboxprint(myLanguage[language][34]); break;
          case 2: Infoboxprint(myLanguage[language][290]); break;
          case 3: Infoboxprint(myLanguage[language][291]); break;
          case 4: Infoboxprint(myLanguage[language][295]); break;
          case 5: Infoboxprint(myLanguage[language][284]); break;
        }

        FrequencySprite.pushSprite(46, 46);
        FrequencySprite.unloadFont();
        if (mode == 5) delay(1000);
      }
    }
  }

  if (spispeed == 7) setAutoSpeedSPI();
  rdsreset = true;
  licold = 254;
  ECCold = 253;
  afmethodBold = false;
  aid_counterold = 0;
  dropout = false;

  if (wifi) {
    Udp.beginPacket(remoteip, 9030);
    if (band == BAND_FM) {
      Udp.print("from=TEF_tuner_" + String(stationlistid, DEC) + ";freq=" + String(frequency) + "0000");
    } else if (band == BAND_OIRT) {
      Udp.print("from=TEF_tuner_" + String(stationlistid, DEC) + ";freq=" + String(frequency_OIRT) + "0000");
    } else {
      Udp.print("from=TEF_tuner_" + String(stationlistid, DEC) + ";freq=" + String(frequency_AM) + "000");
    }
    Udp.endPacket();
  }
  tuningtimer = millis();

  if (band < BAND_GAP && !screenmute && !afscreen && !advancedRDS && !fmListOpen && !vfoDialActive && !bandPopupActive && !menu && !BWtune) {
    tft.drawRoundRect(192, 219, 108, 20, 3, ActiveColor);
    tft.drawRoundRect(302, 219, 16, 20, 3, PrimaryColor);
    tftPrint(0, "NOR FLASH", 246, 221, ActiveColor, BackgroundColor, 16);
    drawBookOrEcoIcon(cpuEco80);
  }
  if (band < BAND_GAP && !rdsflagreset && !screenmute && !afscreen) {
    ShowRDSLogo(false);
    if (!advancedRDS) {
      FullLineSprite.fillSprite(BackgroundColor);
      FullLineSprite.drawLine(152, 0, 152, 19, FrameColor);
      FullLineSprite.pushSprite(36, 220);
      tft.drawRoundRect(192, 219, 108, 20, 3, ActiveColor);
      tft.drawRoundRect(302, 219, 16, 20, 3, PrimaryColor);
      tftPrint(0, "NOR FLASH", 246, 221, ActiveColor, BackgroundColor, 16);
      drawBookOrEcoIcon(cpuEco80);
    } else {
      RDSSprite.fillSprite(BackgroundColor);
      RDSSprite.pushSprite(36, 220);
      tft.fillCircle(203, 223, 2, GreyoutColor);
      tft.fillCircle(203, 234, 2, GreyoutColor);
    }
    rdsflagreset = true;
  }
}

void ShowSignalLevel() {
  SAvg = (((SAvg * 9) + 5) / 10) + SStatus;
  SAvg2 = (((SAvg2 * 9) + 5) / 10) + CN;
  SAvg4 = (((SAvg4 * 9) + 5) / 10) + WAM;
  SAvg5 = (((SAvg5 * 9) + 5) / 10) + USN;

  float sval = 0;
  int16_t smeter = 0;

  if (SStatus > 0) {
    if (SStatus < 1000) {
      sval = 51 * ((pow(10, (((float)SStatus) / 1000))) - 1);
      smeter = int16_t(sval);
    } else {
      smeter = 511;
    }
  }

  smeter = int16_t(sval);
  SStatus = SAvg / 10;
  CN = SAvg2 / 10;
  MP = SAvg4 / 10;
  US = SAvg5 / 10;

  if (!screenmute) {
    if (millis() >= SNRupdatetimer + TIMER_SNR_TIMER) {
      SNRupdatetimer = millis();
      if (!advancedRDS) {
        if (CN > (CNold + 1) || CN < (CNold - 1)) {
          if (CNold == 0) tftPrint(1, "--", 234, 165, BackgroundColor, BackgroundColor, 16); else tftPrint(1, String(CNold), 234, 165, BackgroundColor, BackgroundColor, 16);
          if (tuned) {
            if (CN == 0) tftPrint(1, "--", 234, 165, PrimaryColor, PrimaryColorSmooth, 16); else tftPrint(1, String(CN), 234, 165, PrimaryColor, PrimaryColorSmooth, 16);
            CNold = CN;
          } else {
            tftPrint(1, "--", 234, 165, PrimaryColor, PrimaryColorSmooth, 16);
            CNold = 0;
          }
        }
        byte MPprint;
        MPprint = constrain(map(MP, 0, 1000, 0, 99), 0, 99);

        if (MPprint != MPold) {
          tftReplace(1, String(MPold), (band < BAND_GAP ? String(MPprint) : "--"), 299, 165, PrimaryColor, PrimaryColorSmooth, BackgroundColor, 16);
          MPold = MPprint;
        }

        byte USprint;
        USprint = constrain(map(US, 0, 1000, 0, 99), 0, 99);

        if (USprint != USold) {
          tftReplace(1, String(USold), (band < BAND_GAP ? String(USprint) : "--"), 299, 147, PrimaryColor, PrimaryColorSmooth, BackgroundColor, 16);
          USold = USprint;
        }
      }
    }

    if (!menu) analogWrite(SMETERPIN, smeter);

    int SStatusprint = 0;
    if (unit == 0) SStatusprint = SStatus;
    if (unit == 1) SStatusprint = ((SStatus * 100) + 10875) / 100;
    if (unit == 2) SStatusprint = round((float(SStatus) / 10.0 - 10.0 * log10(75) - 90.0) * 10.0);

    static int DisplayedSignalSegments = 0;

    if (SStatusprint > (SStatusold + 3) || SStatusprint < (SStatusold - 3)) {
      if (advancedRDS) {
        tftReplace(1, String(SStatusold / 10) + "." + String(abs(SStatusold % 10)),
                   String(SStatusprint / 10) + "." + String(abs(SStatusprint % 10)),
                   273, 51, PrimaryColor, PrimaryColorSmooth, BackgroundColor, 16);
      } else {
        if (SStatusold / 10 != SStatusprint / 10) {
          tftReplace(1, String(SStatusold / 10), String(SStatusprint / 10),
                     280, 104, FreqColor, FreqColorSmooth, BackgroundColor, 48);
        }
        tftReplace(-1, "." + String(abs(SStatusold % 10)),
                   "." + String(abs(SStatusprint % 10)),
                   285, 102, FreqColor, FreqColorSmooth, BackgroundColor, 28);

        // Calculate segments for signal meter
        if (band < BAND_GAP) {
          DisplayedSignalSegments = constrain(map(SStatus / 10, 0, 70, 0, 100), 0, 87);
        } else {
          DisplayedSignalSegments = constrain((SStatus + 200) / 10, 0, 87);
        }

        // Convert colors from RGB565 to HSV
        HSV hsv1 = RGB565toHSV(BarInsignificantColor);
        HSV hsv2 = RGB565toHSV(BarSignificantColor);

        int gradientStart = (87 * 25) / 100;  // Adjusted for 87 segments
        int gradientEnd = (87 * 60) / 100;    // Adjusted for 87 segments

        // Draw solid color for first 25%
        for (int i = 0; i < min(DisplayedSignalSegments, gradientStart); i++) {
          tft.fillRect(16 + 2 * i, 105, 2, 6, BarInsignificantColor);
        }

        // Apply gradient from 25% to 60%
        if (DisplayedSignalSegments > gradientStart) {
          for (int i = gradientStart; i < min(DisplayedSignalSegments, gradientEnd); i++) {
            // Interpolate HSV values
            float h = map(i, gradientStart, gradientEnd, hsv1.h, hsv2.h);
            float s = map(i, gradientStart, gradientEnd, hsv1.s * 100, hsv2.s * 100) / 100.0;
            float v = map(i, gradientStart, gradientEnd, hsv1.v * 100, hsv2.v * 100) / 100.0;

            // Convert interpolated HSV back to RGB565
            uint16_t gradientColor = HSVtoRGB565(h, s, v);

            tft.fillRect(16 + 2 * i, 105, 2, 6, gradientColor);
          }
        }

        // Draw solid end color for segments beyond 60%
        if (DisplayedSignalSegments > gradientEnd) {
          for (int i = gradientEnd; i < DisplayedSignalSegments; i++) {
            tft.fillRect(16 + 2 * i, 105, 2, 6, BarSignificantColor);
          }
        }

        // Grey out unused segments
        int greyStart = 16 + 2 * DisplayedSignalSegments;
        int greyWidth = 2 * (87 - DisplayedSignalSegments);  // Adjusted for 87 total segments
        tft.fillRect(greyStart, 105, greyWidth, 6, GreyoutColor);
      }

      SStatusold = SStatusprint;
    }
  }
  if (wifi && millis() >= udptimer + 2000) {
    udptimer = millis();
    Udp.beginPacket(remoteip, 9030);
    Udp.print("from=TEF_tuner_" + String(stationlistid, DEC) + ";RcvLevel=" + String(SStatus / 10));
    Udp.endPacket();
  }
}

void ShowRDSLogo(bool RDSstatus) {
  if (!screenmute) {
    if (RDSstatus != RDSstatusold) {
      if (RDSstatus) {
        tft.drawBitmap(68, 5, RDSLogo, 35, 22, RDSColor);
      } else {
        tft.drawBitmap(68, 5, RDSLogo, 35, 22, GreyoutColor);
      }
    }
    RDSstatusold = RDSstatus;
  }
}

void ShowStereoStatus() {
  if (StereoToggle) {
    if (band < BAND_GAP) Stereostatus = radio.getStereoStatus(); else Stereostatus = false;
    if (Stereostatus != Stereostatusold) {
      if (Stereostatus && !screenmute) {
        tft.drawBitmap(32, 5, Stereo, 32, 22, StereoColor);
      } else {
        if (!screenmute) {
          tft.drawBitmap(32, 5, Stereo, 32, 22, GreyoutColor);
        }
      }
      Stereostatusold = Stereostatus;
    }
  }
}

void ShowOffset() {
  if (OStatus != OStatusold) {
    if (millis() >= offsetupdatetimer + TIMER_OFFSET_TIMER) {
      offsetupdatetimer = millis();
    } else {
      return;
    }

    int baseX = 13; // Left boundary
    int baseY = 2; // Top boundary
    int width = 4; // Max width
    int height = 26; // Max height

    int centerX = baseX + width / 2;    // Center dot X
    int centerY = baseY + height / 2;   // Center dot Y

    // **Move arrows 3px further from the dot**
    int arrowGap = 3; // Space between dot and arrows
    int arrowWidth = 9; // Arrow stretch size
    int leftArrowBaseX = centerX - arrowWidth - arrowGap;  // Shift left arrow further left
    int rightArrowBaseX = centerX + arrowWidth + arrowGap; // Shift right arrow further right

    int arrowBaseYTop = baseY + 1; // Adjusted top Y position
    int arrowBaseYBottom = baseY + height - 1;

    if (band < BAND_GAP) {
      if (OStatus < -250) {
        // Left arrow active (▶)
        tft.fillTriangle(leftArrowBaseX, arrowBaseYTop, centerX - arrowGap, centerY, leftArrowBaseX, arrowBaseYBottom, GreyoutColor);
        // Center dot
        tft.fillCircle(centerX, centerY, 3, GreyoutColor);
        // Right arrow dimmed (◀)
        tft.fillTriangle(rightArrowBaseX, arrowBaseYTop, centerX + arrowGap, centerY, rightArrowBaseX, arrowBaseYBottom, SignificantColor);
        tuned = false;
      } else if (USN < 250 && WAM < 250 && OStatus > -250 && OStatus < 250 && !SQ) {
        // Both arrows dimmed
        tft.fillTriangle(leftArrowBaseX, arrowBaseYTop, centerX - arrowGap, centerY, leftArrowBaseX, arrowBaseYBottom, GreyoutColor);
        tft.fillTriangle(rightArrowBaseX, arrowBaseYTop, centerX + arrowGap, centerY, rightArrowBaseX, arrowBaseYBottom, GreyoutColor);
        // Center dot active
        tft.fillCircle(centerX, centerY, 3, InsignificantColor);
        tuned = true;
      } else if (OStatus > 250) {
        // Right arrow active (◀)
        tft.fillTriangle(rightArrowBaseX, arrowBaseYTop, centerX + arrowGap, centerY, rightArrowBaseX, arrowBaseYBottom, GreyoutColor);
        // Center dot dimmed
        tft.fillCircle(centerX, centerY, 3, GreyoutColor);
        // Left arrow dimmed (▶)
        tft.fillTriangle(leftArrowBaseX, arrowBaseYTop, centerX - arrowGap, centerY, leftArrowBaseX, arrowBaseYBottom, SignificantColor);
        tuned = false;
      } else {
        // Everything dimmed
        tft.fillTriangle(leftArrowBaseX, arrowBaseYTop, centerX - arrowGap, centerY, leftArrowBaseX, arrowBaseYBottom, GreyoutColor);
        tft.fillTriangle(rightArrowBaseX, arrowBaseYTop, centerX + arrowGap, centerY, rightArrowBaseX, arrowBaseYBottom, GreyoutColor);
        tft.fillCircle(centerX, centerY, 3, GreyoutColor);
        tuned = false;
      }
    } else {
      if (OStatus <= -2) {
        // Left arrow active (▶)
        tft.fillTriangle(leftArrowBaseX, arrowBaseYTop, centerX - arrowGap, centerY, leftArrowBaseX, arrowBaseYBottom, GreyoutColor);
        tft.fillCircle(centerX, centerY, 3, GreyoutColor);
        // Right arrow dimmed (◀)
        tft.fillTriangle(rightArrowBaseX, arrowBaseYTop, centerX + arrowGap, centerY, rightArrowBaseX, arrowBaseYBottom, SignificantColor);
        tuned = false;
      } else if (OStatus > -2 && OStatus < 2 && !SQ) {
        tft.fillTriangle(leftArrowBaseX, arrowBaseYTop, centerX - arrowGap, centerY, leftArrowBaseX, arrowBaseYBottom, GreyoutColor);
        tft.fillTriangle(rightArrowBaseX, arrowBaseYTop, centerX + arrowGap, centerY, rightArrowBaseX, arrowBaseYBottom, GreyoutColor);
        tft.fillCircle(centerX, centerY, 3, InsignificantColor);
        tuned = true;
      } else if (OStatus > 2) {
        // Right arrow active (◀)
        tft.fillTriangle(rightArrowBaseX, arrowBaseYTop, centerX + arrowGap, centerY, rightArrowBaseX, arrowBaseYBottom, GreyoutColor);
        tft.fillCircle(centerX, centerY, 3, GreyoutColor);
        // Left arrow dimmed (▶)
        tft.fillTriangle(leftArrowBaseX, arrowBaseYTop, centerX - arrowGap, centerY, leftArrowBaseX, arrowBaseYBottom, SignificantColor);
        tuned = false;
      } else {
        tft.fillTriangle(leftArrowBaseX, arrowBaseYTop, centerX - arrowGap, centerY, leftArrowBaseX, arrowBaseYBottom, GreyoutColor);
        tft.fillTriangle(rightArrowBaseX, arrowBaseYTop, centerX + arrowGap, centerY, rightArrowBaseX, arrowBaseYBottom, GreyoutColor);
        tft.fillCircle(centerX, centerY, 3, GreyoutColor);
        tuned = false;
      }
    }
    OStatusold = OStatus;
  }
}

void ShowBW() {
  if (!BWtune && millis() >= bwupdatetimer + TIMER_BW_TIMER) {
    bwupdatetimer = millis();
  } else {
    if (!BWtune) return;
  }

  if (BW != BWOld || BWreset) {
    if (BWset == 0) tftReplace(1, String (BWOld, DEC), String (BW, DEC), 203, 4, BWAutoColor, BWAutoColorSmooth, BackgroundColor, 28); else tftReplace(1, String (BWOld, DEC), String (BW, DEC), 203, 4, PrimaryColor, PrimaryColorSmooth, BackgroundColor, 28);
    BWOld = BW;
    BWreset = false;
    if (wifi) {
      Udp.beginPacket(remoteip, 9030);
      Udp.print("from=TEF_tuner_" + String(stationlistid, DEC) + ";bandwidth=" + String(BW * 1000));
      Udp.endPacket();
    }
  }
}

void ShowModLevel() {
  if (showmodulation) {
    int segments;
    MStatus = (MStatus > 120) ? 120 : MStatus;

    if (seek || SQ) {
      MStatus = 0;
      MStatusold = 1;
    }

    segments = constrain(map(MStatus, 0, 120, 0, 86), 0, 86);

    if (segments < DisplayedSegments && (millis() - ModulationpreviousMillis >= 20)) {
      DisplayedSegments = max(DisplayedSegments - 3, segments);
      ModulationpreviousMillis = millis();
    } else if (segments > DisplayedSegments) {
      DisplayedSegments = segments;
    }

    DisplayedSegments = constrain(DisplayedSegments, 0, 86);

    if (DisplayedSegments > peakholdold) {
      peakholdold = DisplayedSegments;
      peakholdmillis = millis();
    }

    if (millis() - peakholdmillis >= 1000) {
      if (millis() - ModulationpeakPreviousMillis >= 20) {
        peakholdold = max(peakholdold - 3, DisplayedSegments);
        ModulationpeakPreviousMillis = millis();
      }
    }

    peakholdold = constrain(peakholdold, 0, 86);

    // Convert colors to HSV
    HSV hsv1 = RGB565toHSV(ModBarInsignificantColor);
    HSV hsv2 = RGB565toHSV(ModBarSignificantColor);

    int gradientStart = (86 * 25) / 100;
    int gradientEnd = (86 * 60) / 100;

    for (int i = 0; i < min(DisplayedSegments, gradientStart); i++) {
      tft.fillRect(16 + 2 * i, 133, 2, 6, ModBarInsignificantColor);
    }

    if (DisplayedSegments > gradientStart) {
      for (int i = gradientStart; i < min(DisplayedSegments, gradientEnd); i++) {
        float h = map(i, gradientStart, gradientEnd, hsv1.h, hsv2.h);
        float s = map(i, gradientStart, gradientEnd, hsv1.s * 100, hsv2.s * 100) / 100.0;
        float v = map(i, gradientStart, gradientEnd, hsv1.v * 100, hsv2.v * 100) / 100.0;

        uint16_t gradientColor = HSVtoRGB565(h, s, v);
        tft.fillRect(16 + 2 * i, 133, 2, 6, gradientColor);
      }
    }

    if (DisplayedSegments > gradientEnd) {
      for (int i = gradientEnd; i < DisplayedSegments; i++) {
        tft.fillRect(16 + 2 * i, 133, 2, 6, ModBarSignificantColor);
      }
    }

    int greyStart = 16 + 2 * DisplayedSegments;
    int greyWidth = 2 * (87 - DisplayedSegments);
    tft.fillRect(greyStart, 133, greyWidth, 6, GreyoutColor);

    int peakHoldPosition = 16 + 2 * peakholdold;
    tft.fillRect(peakHoldPosition, 133, 2, 6, (MStatus > 80) ? ModBarSignificantColor : PrimaryColor);

    if (millis() - peakholdmillis >= 1000) {
      if (peakholdold <= DisplayedSegments || peakholdold >= 86) {
        tft.fillRect(peakHoldPosition, 133, 2, 6, GreyoutColor);
      }
    }
  }
}

void showAutoSquelch(bool mode) {
  if (mode) {
    tft.drawBitmap(223, 145, AutoSQ, 18, 18, PrimaryColor);
  } else {
    tft.drawBitmap(223, 145, AutoSQ, 18, 18, BackgroundColor);
  }
}

void doSquelch() {
  if (!XDRGTKUSB && !XDRGTKTCP && usesquelch && !autosquelch) Squelch = map(analogRead(PIN_POT), 0, 4095, -100, 920);
  if (Squelch < - 800) Squelch = -100;
  if (Squelch > 900) Squelch = 920;

  if (unit == 0) SquelchShow = Squelch / 10;
  if (unit == 1) SquelchShow = ((Squelch * 100) + 10875) / 1000;
  if (unit == 2) SquelchShow = round((float(Squelch) / 10.0 - 10.0 * log10(75) - 90.0) * 10.0) / 10;
  if (Squelch > 920) Squelch = 920;

  if (autosquelch) {
    if (band < BAND_GAP) {
      if ((USN < fmscansens * 30) && (WAM < 230) && (OStatus < 100 && OStatus > -100) && (!scandxmode || (scandxmode && !scanmute))) {
        if (SQ || BWreset) {
          if (!seek) radio.setUnMute();
          if (!screenmute && !seek && !vfoDialActive) {
            tft.drawBitmap(249, 4, Speaker, 28, 24, GreyoutColor);
          }
          autosquelchtimer = millis();
          SQ = false;
        }
      } else {
        if ((!SQ || BWreset) && (millis() >= autosquelchtimer + 1000)) {
          radio.setMute();
          if (!screenmute && !seek && !vfoDialActive) {
            tft.drawBitmap(249, 4, Speaker, 28, 24, PrimaryColor);
          }
          autosquelchtimer = millis();
          SQ = true;
        }
      }
    } else {
      if ((USN < amscansens * 30) && (OStatus < 2 && OStatus > -2) && (!scandxmode || (scandxmode && !scanmute))) {
        if (!seek) radio.setUnMute();
        if (!screenmute && !seek && !vfoDialActive) {
          tft.drawBitmap(249, 4, Speaker, 28, 24, GreyoutColor);
        }
        SQ = false;
      } else {
        radio.setMute();
        if (!screenmute && !seek && !vfoDialActive) {
          tft.drawBitmap(249, 4, Speaker, 28, 24, PrimaryColor);
        }
        SQ = true;
      }
    }
  } else {
    if (language == LANGUAGE_CHS) SquelchSprite.loadFont(FONT16); else SquelchSprite.loadFont(FONT16);

    if (!XDRGTKUSB && !XDRGTKTCP && usesquelch && (!scandxmode || (scandxmode && !scanmute))) {
      if (!screenmute && usesquelch && !advancedRDS && !afscreen) {
        if (!BWtune && !menu && (Squelch > Squelchold + 2 || Squelch < Squelchold - 2)) {
          SquelchSprite.setTextColor(PrimaryColor, PrimaryColorSmooth, false);
          SquelchSprite.fillSprite(BackgroundColor);
          if (Squelch == -100) {
            SquelchSprite.drawString("--", 0, 0);
          } else if (Squelch == 920) {
            SquelchSprite.drawString("ST", 0, 0);
          } else {
            SquelchSprite.drawString(String(SquelchShow), 0, 0);
          }
          SquelchSprite.pushSprite(223, 147);
          Squelchold = Squelch;
        }
      }
    }

    if ((XDRGTKUSB || XDRGTKTCP) && (!scandxmode || (scandxmode && !scanmute))) {
      if (!XDRMute) {
        if (Squelch != -1) {
          if (Squelch < SStatus || Squelch == -100 || Squelch == 0) {
            if (!seek) radio.setUnMute();
            if (!screenmute && !seek && !vfoDialActive) {
              tft.drawBitmap(249, 4, Speaker, 28, 24, GreyoutColor);
            }
            SQ = false;
          } else {
            radio.setMute();
            if (!screenmute && !seek && !vfoDialActive) {
              tft.drawBitmap(249, 4, Speaker, 28, 24, PrimaryColor);
            }
            SQ = true;
          }
        } else {
          if (Stereostatus) {
            radio.setUnMute();
            if (!screenmute && !seek && !vfoDialActive) {
              tft.drawBitmap(249, 4, Speaker, 28, 24, GreyoutColor);
            }
            SQ = false;
          } else {
            radio.setMute();
            if (!screenmute && !seek && !vfoDialActive) {
              tft.drawBitmap(249, 4, Speaker, 28, 24, PrimaryColor);
            }
            SQ = true;
          }
        }
        if (!screenmute && usesquelch && !advancedRDS && !afscreen) {
          if (Squelch != Squelchold) {
            SquelchSprite.setTextColor(PrimaryColor, PrimaryColorSmooth, false);
            SquelchSprite.fillSprite(BackgroundColor);

            if (Squelch == -1) {
              SquelchSprite.drawString("ST", 0, 0);
            } else if (Squelch == 0) {
              SquelchSprite.drawString("--", 0, 0);
            } else {
              SquelchSprite.drawString(String(SquelchShow), 0, 0);
            }
            if (Squelch != Squelchold) {
              SquelchSprite.pushSprite(223, 147);
            }
            Squelchold = Squelch;
          }
        }
      }
    } else if (usesquelch && (!scandxmode || (scandxmode && !scanmute))) {
      if (Squelch != 920) {
        if (Squelch < SStatus || Squelch == -100 || Squelch == 0) {
          if (!seek) radio.setUnMute();
          if (!screenmute && !seek && !vfoDialActive) {
            tft.drawBitmap(249, 4, Speaker, 28, 24, GreyoutColor);
          }
          SQ = false;
        } else {
          radio.setMute();
          if (!screenmute && !seek && !vfoDialActive) {
            tft.drawBitmap(249, 4, Speaker, 28, 24, PrimaryColor);
          }
          SQ = true;
        }
      } else {
        if (Stereostatus) {
          if (!seek) radio.setUnMute();
          if (!screenmute && !seek && !vfoDialActive) {
            tft.drawBitmap(249, 4, Speaker, 28, 24, GreyoutColor);
          }
          SQ = false;
        } else {
          radio.setMute();
          if (!screenmute && !seek && !vfoDialActive) {
            tft.drawBitmap(249, 4, Speaker, 28, 24, PrimaryColor);
          }
          SQ = true;
        }
      }
    }
  }
  SquelchSprite.unloadFont();
}

void updateBW() {//todo air
  if (BWset == 0) {
    if (!BWtune && !screenmute && !advancedRDS && !afscreen) {
      tft.fillRoundRect(248, 36, 69, 18, 2, SecondaryColor);
      tftPrint(0, "AUTO BW", 282, 38, BackgroundColor, SecondaryColor, 16);
    }
    radio.setFMABandw();
  } else {
    if (!BWtune && !screenmute && !advancedRDS && !afscreen) {
      tft.fillRoundRect(248, 36, 69, 18, 2, GreyoutColor);
      tftPrint(0, "AUTO BW", 282, 38, BackgroundColor, GreyoutColor, 16);
    }
  }
}

void updateiMS() {
  if (band < BAND_GAP) {
    if (iMSset == 0) {
      if (!screenmute && !advancedRDS && !afscreen && !BWtune) {
        tft.fillRoundRect(249, 57, 30, 18, 2, SecondaryColor);
        tftPrint(0, "iMS", 265, 59, BackgroundColor, SecondaryColor, 16);
      }
      radio.setiMS(1);
    } else {
      if (!screenmute && !advancedRDS && !afscreen && !BWtune) {
        tft.fillRoundRect(249, 57, 30, 18, 2, GreyoutColor);
        tftPrint(0, "iMS", 265, 59, BackgroundColor, GreyoutColor, 16);
      }
      radio.setiMS(0);
    }
  }
}

void updateEQ() {
  if (band < BAND_GAP) {
    if (EQset == 0) {
      if (!screenmute && !advancedRDS && !afscreen && !BWtune) {
        tft.fillRoundRect(287, 57, 30, 18, 2, SecondaryColor);
        tftPrint(0, "EQ", 301, 59, BackgroundColor, SecondaryColor, 16);
      }
      radio.setEQ(1);
    } else {
      if (!screenmute && !advancedRDS && !afscreen && !BWtune) {
        tft.fillRoundRect(287, 57, 30, 18, 2, GreyoutColor);
        tftPrint(0, "EQ", 301, 59, BackgroundColor, GreyoutColor, 16);
      }
      radio.setEQ(0);
    }
  }
}

void updateCodetect() {
  if (
    band > BAND_GAP && band != BAND_AIR) {
    if (WAM) {
      tftPrint(-1, "CO", 50, 61, PrimaryColor, PrimaryColorSmooth, 16);
    } else {
      tftPrint(-1, "CO", 50, 61, BackgroundColor, BackgroundColor, 16);
    }
  }
}

void updateSWMIBand() {
  switch (SWMIBandPos) {
    case SW_MI_BAND_11M:
    case SW_MI_BAND_13M:
    case SW_MI_BAND_15M:
    case SW_MI_BAND_16M:
    case SW_MI_BAND_19M:
    case SW_MI_BAND_22M:
    case SW_MI_BAND_25M:
    case SW_MI_BAND_31M:
    case SW_MI_BAND_41M:
    case SW_MI_BAND_49M:
    case SW_MI_BAND_60M:
    case SW_MI_BAND_75M:
    case SW_MI_BAND_90M:
    case SW_MI_BAND_120M:
    case SW_MI_BAND_160M:
      FrequencySprite.drawString(SWMIBandstring + " ", 0, 0);
      beepresetstart = true;
      if (edgebeep && beepresetstop) {
        EdgeBeeper();
        beepresetstop = false;
      }
      break;

    case SW_MI_BAND_GAP:
      beepresetstop = true;
      if (edgebeep && beepresetstart) {
        EdgeBeeper();
        beepresetstart = false;
      }
      break;
  }
}

void doBW() {
  if (BWtune && !bwtouchtune) BWset = BWsettemp;

  if (band < BAND_GAP) {
    if (BWset > 16) BWset = 0;

    switch (BWset) {
      case 1: radio.setFMBandw(56); break;
      case 2: radio.setFMBandw(64); break;
      case 3: radio.setFMBandw(72); break;
      case 4: radio.setFMBandw(84); break;
      case 5: radio.setFMBandw(97); break;
      case 6: radio.setFMBandw(114); break;
      case 7: radio.setFMBandw(133); break;
      case 8: radio.setFMBandw(151); break;
      case 9: radio.setFMBandw(168); break;
      case 10: radio.setFMBandw(184); break;
      case 11: radio.setFMBandw(200); break;
      case 12: radio.setFMBandw(217); break;
      case 13: radio.setFMBandw(236); break;
      case 14: radio.setFMBandw(254); break;
      case 15: radio.setFMBandw(287); break;
      case 16: radio.setFMBandw(311); break;
    }
    BWsetFM = BWset;
    EEPROM.writeByte(EE_BYTE_BWSET_FM, BWsetFM);

    if ((XDRGTKUSB || XDRGTKTCP) && !XDRScan) {
      switch (BWset) {
        case 0: DataPrint("W0\n"); break;
        case 1: DataPrint("W56000\n"); break;
        case 2: DataPrint("W64000\n"); break;
        case 3: DataPrint("W72000\n"); break;
        case 4: DataPrint("W84000\n"); break;
        case 5: DataPrint("W97000\n"); break;
        case 6: DataPrint("W114000\n"); break;
        case 7: DataPrint("W133000\n"); break;
        case 8: DataPrint("W151000\n"); break;
        case 9: DataPrint("W168000\n"); break;
        case 10: DataPrint("W184000\n"); break;
        case 11: DataPrint("W200000\n"); break;
        case 12: DataPrint("W217000\n"); break;
        case 13: DataPrint("W236000\n"); break;
        case 14: DataPrint("W254000\n"); break;
        case 15: DataPrint("W287000\n"); break;
        case 16: DataPrint("W311000\n"); break;
      }
    }
  } else {
    if (BWset > 4) BWset = 1;

    switch (BWset) {
      case 1: radio.setAMBandw(3); break;
      case 2: radio.setAMBandw(4); break;
      case 3: radio.setAMBandw(6); break;
      case 4: radio.setAMBandw(8); break;
    }
    BWsetAM = BWset;
    EEPROM.writeByte(EE_BYTE_BWSET_AM, BWsetAM);
  }
  updateBW();
  BWreset = true;
  EEPROM.commit();
}

void doBWtuneDown() {
  rotary = 0;
  if (band < BAND_GAP) {
    drawButton((BWsettemp == 20 ? "OK" : BWButtonLabelsFM[BWsettemp - 1]), BWsettemp - 1, (BWset == BWsettemp || (BWsettemp == 17 && BWset == 0) || (BWsettemp == 18 && !iMSset) || (BWsettemp == 19 && !EQset) ? true : false), false);
    BWsettemp--;
    if (BWsettemp > 20 || BWsettemp == 0) BWsettemp = 20;
    drawButton((BWsettemp == 20 ? "OK" : BWButtonLabelsFM[BWsettemp - 1]), BWsettemp - 1, (BWset == BWsettemp || (BWsettemp == 17 && BWset == 0) || (BWsettemp == 18 && !iMSset) || (BWsettemp == 19 && !EQset) ? true : false), true);
  } else {
    drawButton((BWsettemp == 20 ? "OK" : BWButtonLabelsAM[BWsettemp - 1]), BWsettemp - 1, (BWset == BWsettemp ? true : false), false);
    BWsettemp--;
    if (BWsettemp > 4 && BWsettemp < 20) BWsettemp = 4; else if (BWsettemp == 0) BWsettemp = 20;
    drawButton((BWsettemp == 20 ? "OK" : BWButtonLabelsAM[BWsettemp - 1]), BWsettemp - 1, (BWset == BWsettemp ? true : false), true);
  }
}

void doBWtuneUp() {
  rotary = 0;
  if (band < BAND_GAP) {
    drawButton((BWsettemp == 20 ? "OK" : BWButtonLabelsFM[BWsettemp - 1]), BWsettemp - 1, (BWset == BWsettemp || (BWsettemp == 17 && BWset == 0) || (BWsettemp == 18 && !iMSset) || (BWsettemp == 19 && !EQset) ? true : false), false);
    BWsettemp++;
    if (BWsettemp > 20) BWsettemp = 1;
    drawButton((BWsettemp == 20 ? "OK" : BWButtonLabelsFM[BWsettemp - 1]), BWsettemp - 1, (BWset == BWsettemp || (BWsettemp == 17 && BWset == 0) || (BWsettemp == 18 && !iMSset) || (BWsettemp == 19 && !EQset) ? true : false), true);
  } else {
    drawButton((BWsettemp == 20 ? "OK" : BWButtonLabelsAM[BWsettemp - 1]), BWsettemp - 1, (BWset == BWsettemp ? true : false), false);
    BWsettemp++;
    if (BWsettemp > 4 && BWsettemp < 20) BWsettemp = 20; else if (BWsettemp > 20) BWsettemp = 1;
    drawButton((BWsettemp == 20 ? "OK" : BWButtonLabelsAM[BWsettemp - 1]), BWsettemp - 1, (BWset == BWsettemp ? true : false), true);
  }
}

void doTuneMode() {
  switch (tunemode) {
    case TUNE_MAN:
      if (band == BAND_SW) {
        if (showSWMIBand && nowToggleSWMIBand) {
          tunemode = TUNE_MI_BAND;
        } else {
          tunemode = TUNE_AUTO;
        }
      } else {
        tunemode = TUNE_AUTO;
      }
      break;

    case TUNE_MI_BAND:
    case TUNE_AUTO:
      tunemode = TUNE_MEM;
      break;

    case TUNE_MEM:
      if (!bandforbidden) tunemode = TUNE_MAN;
      break;
  }
  ShowTuneMode();
  ShowMemoryPos();
  EEPROM.writeByte(EE_BYTE_TUNEMODE, tunemode);
  EEPROM.commit();
}

void ShowTuneMode() {
  if (!screenmute) {
    switch (tunemode) {
      case TUNE_MAN:
        if (band == BAND_SW && nowToggleSWMIBand) {
          tftPrint(0, "AUTO", 22, 60, GreyoutColor, GreyoutColor, 16);
          tft.fillRoundRect(2, 58, 40, 18, 2, GreyoutColor);
          tftPrint(0, "BAND", 22, 60, BackgroundColor, GreyoutColor, 16);
        } else {
          tftPrint(0, "BAND", 22, 60, GreyoutColor, GreyoutColor, 16);
          tft.fillRoundRect(2, 58, 40, 18, 2, GreyoutColor);
          tftPrint(0, "AUTO", 22, 60, BackgroundColor, GreyoutColor, 16);
        }

        tft.fillRoundRect(2, 36, 40, 18, 2, SecondaryColor);
        tftPrint(0, "MAN", 22, 38, BackgroundColor, SecondaryColor, 16);

        tft.fillRoundRect(2, 80, 40, 18, 2, GreyoutColor);
        tftPrint(0, "MEM", 22, 82, BackgroundColor, GreyoutColor, 16);
        break;

      case TUNE_AUTO:
        tft.fillRoundRect(2, 58, 40, 18, 2, SecondaryColor);
        tftPrint(0, "AUTO", 22, 60, BackgroundColor, SecondaryColor, 16);

        tft.fillRoundRect(2, 36, 40, 18, 2, GreyoutColor);
        tftPrint(0, "MAN", 22, 38, BackgroundColor, GreyoutColor, 16);

        tft.fillRoundRect(2, 80, 40, 18, 2, GreyoutColor);
        tftPrint(0, "MEM", 22, 82, BackgroundColor, GreyoutColor, 16);
        break;

      case TUNE_MEM:
        if (band == BAND_SW && nowToggleSWMIBand) {
          tftPrint(0, "AUTO", 22, 60, GreyoutColor, GreyoutColor, 16);

          tft.fillRoundRect(2, 58, 40, 18, 2, GreyoutColor);
          tftPrint(0, "BAND", 22, 60, BackgroundColor, GreyoutColor, 16);
        } else {
          tftPrint(0, "BAND", 22, 60, BackgroundColor, GreyoutColor, 16);

          tft.fillRoundRect(2, 58, 40, 18, 2, GreyoutColor);
          tftPrint(0, "AUTO", 22, 60, BackgroundColor, GreyoutColor, 16);
        }

        tft.fillRoundRect(2, 36, 40, 18, 2, GreyoutColor);
        tftPrint(0, "MAN", 22, 38, BackgroundColor, GreyoutColor, 16);

        if (memorystore) {
          tft.fillRoundRect(2, 80, 40, 18, 2, SignificantColor);
          tftPrint(0, "MEM", 22, 82, BackgroundColor, SignificantColor, 16);
        } else {
          tft.fillRoundRect(2, 80, 40, 18, 2, SecondaryColor);
          tftPrint(0, "MEM", 22, 82, BackgroundColor, SecondaryColor, 16);
        }
        break;

      case TUNE_MI_BAND:
        tft.fillRoundRect(2, 58, 40, 18, 2, SecondaryColor);
        tftPrint(0, "BAND", 22, 60, BackgroundColor, SecondaryColor, 16);

        tft.fillRoundRect(2, 36, 40, 18, 2, GreyoutColor);
        tftPrint(0, "MAN", 22, 38, BackgroundColor, GreyoutColor, 16);

        tft.fillRoundRect(2, 80, 40, 18, 2, GreyoutColor);
        tftPrint(0, "MEM", 22, 82, BackgroundColor, GreyoutColor, 16);
        break;
    }
  }
}

void ShowRSSI() {
  if (wifi) rssi = WiFi.RSSI(); else rssi = 0;
  if (rssiold != rssi) {
    rssiold = rssi;
    if (!wifi && batterydetect) {
      tft.drawBitmap(282, 3, WiFi4, 30, 25, BackgroundColor);
    } else if (rssi == 0) {
      tft.drawBitmap(282, 3, WiFi4, 30, 25, GreyoutColor);
    } else if (rssi > -50 && rssi < 0) {
      tft.drawBitmap(282, 3, WiFi4, 30, 25, WifiColorHigh);
    } else if (rssi > -60) {
      tft.drawBitmap(282, 3, WiFi4, 30, 25, GreyoutColor);
      tft.drawBitmap(282, 3, WiFi3, 30, 25, WifiColorHigh);
    } else if (rssi > -70) {
      tft.drawBitmap(282, 3, WiFi4, 30, 25, GreyoutColor);
      tft.drawBitmap(282, 3, WiFi2, 30, 25, WifiColorLow);
    } else if (rssi < -70) {
      tft.drawBitmap(282, 3, WiFi4, 30, 25, GreyoutColor);
      tft.drawBitmap(282, 3, WiFi1, 30, 25, WifiColorLow);
    }
  }
}

void ShowBattery() {
  if (millis() >= batupdatetimer + TIMER_BAT_TIMER) {
    batupdatetimer = millis();
  } else {
    return;
  }

  uint16_t v = 0;
  v = analogRead(BATTERY_PIN);
  battery = map(constrain(v, BAT_LEVEL_EMPTY, BAT_LEVEL_FULL), BAT_LEVEL_EMPTY, BAT_LEVEL_FULL, 0, BAT_LEVEL_STAGE);
  byte batteryprobe = map(constrain(v, BAT_LEVEL_EMPTY, BAT_LEVEL_FULL), BAT_LEVEL_EMPTY, BAT_LEVEL_FULL, 0, 20);

  if (batteryold != batteryprobe) {
    if (batterydetect) {
      if (battery == 0) {
        tft.drawRoundRect(277, 6, 37, 20, 2, BarSignificantColor);
        tft.fillRoundRect(313, 13, 4, 6, 2, BarSignificantColor);
      } else {
        tft.drawRoundRect(277, 6, 37, 20, 2, ActiveColor);
        tft.fillRoundRect(313, 13, 4, 6, 2, ActiveColor);
      }
      if (batteryoptions != BATTERY_VALUE && batteryoptions != BATTERY_PERCENT && battery != 0) {
        tft.fillRoundRect(279, 8, (battery * 8) , 16, 2, BarInsignificantColor);
      } else {
        tft.fillRoundRect(279, 8, 33, 16, 2, BackgroundColor);
      }
    }
    batteryold = batteryprobe;
    batteryVold = 0;
    vPerold = 0;


    if (batterydetect) {
      float batteryV = constrain((((float)v / 4095.0) * 3.3 * (1100 / 1000.0) * 2.0), 0.0, 5.0);
      float vPer = constrain((batteryV - BATTERY_LOW_VALUE) / (BATTERY_FULL_VALUE - BATTERY_LOW_VALUE), 0.0, 0.99) * 100;

      if (abs(batteryV - batteryVold) > 0.05 && batteryoptions == BATTERY_VALUE) {
        tftPrint(-1, String(batteryV, 2) + "V", 279, 9, BatteryValueColor, BatteryValueColorSmooth, 16);
        batteryVold = batteryV;
      } else if (int(vPer) != int(vPerold) && batteryoptions == BATTERY_PERCENT && abs(vPer - vPerold) > 0.5) {
        tftPrint(-1, String(vPer, 0) + "%", 279, 9, BatteryValueColor, BatteryValueColorSmooth, 16);
        vPerold = vPer;
      }
    }
  }
}

void DataPrint(String string) {
  if (XDRGTKUSB) Serial.print(string);
  if (XDRGTKTCP) RemoteClient.print(string);
}

void TuneUp() {
  aftest = true;
  aftimer = millis();
  unsigned int temp = 0;
  if (stepsize == 0) {
    if (band > BAND_GAP) {
      if (frequency_AM <= MWHighEdgeSet && frequency_AM >= MWLowEdgeSet) {
        if (!mwstepsize) {
          temp = FREQ_MW_STEP_9K;
          frequency_AM = (frequency_AM / FREQ_MW_STEP_9K) * FREQ_MW_STEP_9K;
        } else if (mwstepsize) {
          temp = FREQ_MW_STEP_10K;
          frequency_AM = (frequency_AM / FREQ_MW_STEP_10K) * FREQ_MW_STEP_10K;
        }
      } else if (frequency_AM < MWLowEdgeSet) {
        temp = FREQ_MW_STEP_9K;
        frequency_AM = (frequency_AM / FREQ_MW_STEP_9K) * FREQ_MW_STEP_9K;
      } else if (frequency_AM <= SWHighEdgeSet && frequency_AM >= SWLowEdgeSet) {
        temp = FREQ_SW_STEP_5K;
        frequency_AM = (frequency_AM / FREQ_SW_STEP_5K) * FREQ_SW_STEP_5K;
      }
#ifdef HAS_AIR_BAND
      else if (frequency_AM < AIRHighEdgeSet && frequency_AM > AIRLowEdgeSet) {

        if (airstepsize == 0) temp = FREQ_AIR_STEP_25K;
        else temp = FREQ_AIR_STEP_8K33;
      }
#endif
    } else {
      if (band == BAND_OIRT) {
        temp = FREQ_OIRT_STEP_30K;
      } else {
        switch (fmdefaultstepsize) {
          case 0: temp = FREQ_FM_STEP_50K; break;
          case 1: temp = FREQ_FM_STEP_100K; break;
          case 2: temp = FREQ_FM_STEP_200K; break;
        }
      }
    }
  }
  if (stepsize == 1) temp = 1;
  if (stepsize == 2) temp = 10;
  if (stepsize == 3) temp = 100;
  if (stepsize == 4) temp = 1000;
  if (rotaryaccelerate && rotarycounter > 2) temp *= 2;

  if (band == BAND_FM) {
    frequency += temp;
    if (scandxmode) {
      while (IsFrequencyUsed(frequency) || presets[memorypos].band != BAND_FM) {
        frequency += temp;
      }
    }

    if (fmdefaultstepsize == 2 && stepsize == 0 && frequency == 8795) frequency = 8790;
    if (frequency >= (HighEdgeSet * 10) + 1) {
      if (scandxmode && RabbitearsUser.length() && RabbitearsPassword.length()) {
        byte i = 0;
        bool hasreport = false;
        for (i = 0; i < 100; i++) {
          if (rabbitearspi[i]) {
            hasreport = true;
            break;
          }
        }
        if (hasreport) {
          rabbitearssend();
          for (i = 0; i < 100; i++) {
            rabbitearspi[i] = 0;
          }
        }
      }
      frequency = LowEdgeSet * 10;
      if (fmdefaultstepsize == 2 && stepsize == 0 && frequency == 8750) frequency = 8775;
      if (edgebeep) EdgeBeeper();
    }
    radio.SetFreq(frequency);
  } else if (band == BAND_OIRT) {
    frequency_OIRT += temp;
    if (scandxmode) {
      while (IsFrequencyUsed(frequency_OIRT) || presets[memorypos].band != BAND_OIRT) {
        frequency_OIRT += temp;
      }
    }
    if (frequency_OIRT > HighEdgeOIRTSet) {
      frequency_OIRT = LowEdgeOIRTSet;
      if (edgebeep) EdgeBeeper();
    }
    radio.SetFreq(frequency_OIRT);
  } else if (band == BAND_LW) {
    frequency_AM += temp;
    if (frequency_AM > LWHighEdgeSet) {
      frequency_AM = LWLowEdgeSet;
      if (edgebeep) EdgeBeeper();
    }
    radio.SetFreqAM(frequency_AM);
    frequency_LW = frequency_AM;
  } else if (band == BAND_MW) {
    frequency_AM += temp;
    if (frequency_AM > MWHighEdgeSet) {
      frequency_AM = MWLowEdgeSet;
      if (edgebeep) EdgeBeeper();
    }
    radio.SetFreqAM(frequency_AM);
    frequency_MW = frequency_AM;
  } else if (band == BAND_SW) {
    if (rotaryaccelerate && rotarycounter > 2) temp *= 2;
    frequency_AM += temp;
    if (frequency_AM > SWHighEdgeSet) {
      frequency_AM = SWLowEdgeSet;
      if (edgebeep) EdgeBeeper();
    }
    radio.SetFreqAM(frequency_AM);
    frequency_SW = frequency_AM;
  }
#ifdef HAS_AIR_BAND
  else if (band == BAND_AIR) {
    frequency_AM += temp;
    if (frequency_AIR > AIRHighEdgeSet) {
      frequency_AM = AIRLowEdgeSet;
      if (edgebeep) EdgeBeeper();
    }
    radio.SetFreqAM(frequency_AM);
    frequency_AIR = frequency_AM;
  }
#endif
  radio.clearRDS(fullsearchrds);
  if (RDSSPYUSB) Serial.print("G:\r\nRESET-------\r\n\r\n");
  if (RDSSPYTCP) RemoteClient.print("G:\r\nRESET-------\r\n\r\n");
}

void TuneDown() {
  aftest = true;
  aftimer = millis();
  unsigned int temp = 0;
  if (stepsize == 0) {
    if (band > BAND_GAP) {
      if (frequency_AM < MWHighEdgeSet && frequency_AM > MWLowEdgeSet) {
        if (!mwstepsize) {
          temp = FREQ_MW_STEP_9K;
          frequency_AM = (frequency_AM / FREQ_MW_STEP_9K) * FREQ_MW_STEP_9K;
        } else if (mwstepsize) {
          temp = FREQ_MW_STEP_10K;
          frequency_AM = (frequency_AM / FREQ_MW_STEP_10K) * FREQ_MW_STEP_10K;
        }
      } else if (frequency_AM < MWLowEdgeSet) {
        temp = FREQ_MW_STEP_9K;
        frequency_AM = (frequency_AM / FREQ_MW_STEP_9K) * FREQ_MW_STEP_9K;
      } else {
        temp = FREQ_SW_STEP_5K;
        frequency_AM = (frequency_AM / FREQ_SW_STEP_5K) * FREQ_SW_STEP_5K;
      }
    } else {
      if (band == BAND_OIRT) {
        temp = FREQ_OIRT_STEP_30K;
      } else {
        switch (fmdefaultstepsize) {
          case 0: temp = FREQ_FM_STEP_50K; break;
          case 1: temp = FREQ_FM_STEP_100K; break;
          case 2: temp = FREQ_FM_STEP_200K; break;
        }
      }
    }
  }
  if (stepsize == 1) temp = 1;
  if (stepsize == 2) temp = 10;
  if (stepsize == 3) temp = 100;
  if (stepsize == 4) temp = 1000;
  if (rotaryaccelerate && rotarycounter > 2) temp *= 2;

  if (band == BAND_FM) {
    frequency -= temp;
    if (fmdefaultstepsize == 2 && stepsize == 0 && frequency == 8770) frequency = 8775;
    if (fmdefaultstepsize == 2 && stepsize == 0 && frequency == 8755) frequency = 10790;

    if (frequency < LowEdgeSet * 10) {
      frequency = HighEdgeSet * 10;
      if (fmdefaultstepsize == 2 && stepsize == 0 && frequency == 10800) frequency = 10790;
      if (edgebeep) EdgeBeeper();
    }
    radio.SetFreq(frequency);
  } else if (band == BAND_OIRT) {
    frequency_OIRT -= temp;
    if (frequency_OIRT < LowEdgeOIRTSet) {
      frequency_OIRT = HighEdgeOIRTSet;
      if (edgebeep) EdgeBeeper();
    }
    radio.SetFreq(frequency_OIRT);
  } else if (band == BAND_LW) {
    frequency_AM -= temp;
    if (frequency_AM < LWLowEdgeSet) {
      frequency_AM = LWHighEdgeSet;
      if (edgebeep) EdgeBeeper();
    }
    radio.SetFreqAM(frequency_AM);
    frequency_LW = frequency_AM;
  } else if (band == BAND_MW) {
    frequency_AM -= temp;
    if (frequency_AM < MWLowEdgeSet) {
      frequency_AM = MWHighEdgeSet;
      if (edgebeep) EdgeBeeper();
    }
    radio.SetFreqAM(frequency_AM);
    frequency_MW = frequency_AM;
  } else if (band == BAND_SW) {
    if (rotaryaccelerate && rotarycounter > 2) temp *= 2;
    frequency_AM -= temp;
    if (frequency_AM < SWLowEdgeSet) {
      frequency_AM = SWHighEdgeSet;
      if (edgebeep) EdgeBeeper();
    }
    radio.SetFreqAM(frequency_AM);
    frequency_SW = frequency_AM;
  }
  radio.clearRDS(fullsearchrds);
  if (RDSSPYUSB) Serial.print("G:\r\nRESET-------\r\n\r\n");
  if (RDSSPYTCP) RemoteClient.print("G:\r\nRESET-------\r\n\r\n");
}

void EdgeBeeper() {
  radio.tone(50, -5, 2000);
  if (radio.mute) {
    radio.setMute();
    if (!screenmute) {
      tft.drawBitmap(249, 4, Speaker, 28, 24, PrimaryColor);
    }
  } else {
    radio.setUnMute();
    if (!screenmute) {
      tft.drawBitmap(249, 4, Speaker, 28, 24, GreyoutColor);
    }
  }
}
// === ЗВУКОВАЯ ОЗВУЧКА: ПРЫЖОК С ПАРАШЮТОМ, ФЛОТСКИЙ БОЙ И ГОНГ ===

void PlaySfxNote(uint16_t freq, uint16_t dur, int8_t vol = -5) {
  radio.tone(dur, vol, freq);
  delay(dur + 45);
}

// Эталонный телеграфный ключ (стандарт PARIS: 750 Гц, точка 65 мс, тире 195 мс)
void PlayMorsePattern(const char* pat) {
  for (uint8_t i = 0; pat[i] != '\0'; i++) {
    uint16_t d = (pat[i] == '-') ? 195 : 65;
    radio.tone(d, -4, 750);
    delay(d + 65); // точная межэлементная пауза 1 точка (65 мс)
  }
  delay(130); // итого межбуквенная пауза = 3 точки (195 мс)
}

void PlayMorseChar(char c) {
  if (c >= 'a' && c <= 'z') c -= 32;
  switch (c) {
    case 'A': PlayMorsePattern(".-"); break;
    case 'B': PlayMorsePattern("-..."); break;
    case 'C': PlayMorsePattern("-.-."); break;
    case 'D': PlayMorsePattern("-.."); break;
    case 'E': PlayMorsePattern("."); break;
    case 'F': PlayMorsePattern("..-."); break;
    case 'G': PlayMorsePattern("--."); break;
    case 'H': PlayMorsePattern("...."); break;
    case 'I': PlayMorsePattern(".."); break;
    case 'J': PlayMorsePattern(".---"); break;
    case 'K': PlayMorsePattern("-.-"); break;
    case 'L': PlayMorsePattern(".-.."); break;
    case 'M': PlayMorsePattern("--"); break;
    case 'N': PlayMorsePattern("-."); break;
    case 'O': PlayMorsePattern("---"); break;
    case 'P': PlayMorsePattern(".--."); break;
    case 'Q': PlayMorsePattern("--.-"); break;
    case 'R': PlayMorsePattern(".-."); break;
    case 'S': PlayMorsePattern("..."); break;
    case 'T': PlayMorsePattern("-"); break;
    case 'U': PlayMorsePattern("..-"); break;
    case 'V': PlayMorsePattern("...-"); break;
    case 'W': PlayMorsePattern(".--"); break;
    case 'X': PlayMorsePattern("-..-"); break;
    case 'Y': PlayMorsePattern("-.--"); break;
    case 'Z': PlayMorsePattern("--.."); break;
    case '0': PlayMorsePattern("-----"); break;
    case '1': PlayMorsePattern(".----"); break;
    case '2': PlayMorsePattern("..---"); break;
    case '3': PlayMorsePattern("...--"); break;
    case '4': PlayMorsePattern("....-"); break;
    case '5': PlayMorsePattern("....."); break;
    case '6': PlayMorsePattern("-...."); break;
    case '7': PlayMorsePattern("--..."); break;
    case '8': PlayMorsePattern("---.."); break;
    case '9': PlayMorsePattern("----."); break;
    case ' ': delay(260); break;
  }
}

void PlayMorseStr(const char* str) {
  for (uint8_t i = 0; str[i] != '\0'; i++) {
    PlayMorseChar(str[i]);
  }
}

void PlayJumpSound() {
  // Самый первый вариант 1 в 1: 501 -> 502 -> Кольцо! -> восходящий перелив купола
  PlaySfxNote(650, 65, -5); PlaySfxNote(650, 65, -5); PlaySfxNote(880, 110, -4);
  delay(120);
  PlaySfxNote(650, 65, -5); PlaySfxNote(650, 65, -5); PlaySfxNote(880, 110, -4);
  delay(120);
  PlaySfxNote(1760, 150, -3); // Рывок кольца!
  delay(60);
  radio.tone(35, -12, 1200); delay(40);
  radio.tone(35, -10, 1600); delay(40);
  radio.tone(35, -8,  2000); delay(40);
  radio.tone(60, -6,  2400); delay(70);
}

void PlaySeaSound(uint8_t type) {
  bool wasMuted = radio.mute;
  radio.setUnMute();
  delay(20);

  if (type == 0) {
    // Звонкая корабельная рында + эталонная морзянка "V" (...- tr3("К бою!", "Ten strijde!", "To battle!"))
    for (uint8_t i = 0; i < 2; i++) {
      radio.tone(35, -1, 3136); delay(40);
      radio.tone(85, -2, 2093); delay(95);
      PlaySfxNote(1046, 320, -3);
      delay(180);
    }
    PlayMorseChar('V');
  } else if (type == 1) {
    // Попадание (ПІДБИВ!): эталонный Морзе SOS (... --- ...)
    PlayMorseStr("SOS");
  } else if (type == 2) {
    // Потопил корабль: низкий корабельный тифон (гудок)
    PlaySfxNote(280, 220, -2);
    PlaySfxNote(210, 260, -2);
    PlaySfxNote(155, 380, -3);
  } else if (type == 3) {
    // ПОБЕДА: победные фанфары + звонкий удар корабельной рынды!
    PlaySfxNote(784, 110, -3);
    PlaySfxNote(988, 110, -3);
    PlaySfxNote(1175, 110, -3);
    PlaySfxNote(1568, 300, -2);
    delay(110);
    radio.tone(35, -1, 3136); delay(40);
    radio.tone(85, -2, 2093); delay(95);
    PlaySfxNote(1046, 380, -3);
  } else if (type == 4) {
    // Проигрыш: нисходящий отбой
    PlaySfxNote(660, 180, -4);
    PlaySfxNote(520, 180, -4);
    PlaySfxNote(390, 350, -4);
  }

  if (wasMuted) radio.setMute();
}

void PlaySleep30Gong() {
  bool wasUnmuted = !usesquelch;
  if (wasUnmuted) radio.setMute();

  // Эталонный телеграфный код "30" (конец передачи) + звонкая корабельная рында
  PlayMorseStr("30");
  delay(200);
  radio.tone(35, -1, 3136); delay(40);
  radio.tone(85, -2, 2093); delay(95);
  PlaySfxNote(1046, 400, -3);
}

    void Seek(bool mode) {
  if (rotary != 0 || rotarycounter != 0) {
    rotary = 0;
    rotarycounter = 0;
    seek = false;
    seekinit = false;
    radio.setUnMute();
    if (!screenmute) {
      tft.drawBitmap(249, 4, Speaker, 28, 24, GreyoutColor);
    }
    return;
  }

  radio.setMute();
  if (seekinit) {
    if (stepsize != 0) {
      stepsize = 0;
      RoundStep();
      ShowStepSize();
    }
    seekinit = false;
  }

  if (!screenmute) {
    tft.drawBitmap(249, 4, Speaker, 28, 24, PrimaryColor);
  }
  if (!mode) TuneDown(); else TuneUp();
  delay(50);

  ShowFreq(0);
  if (XDRGTKUSB || XDRGTKTCP) {
    if (band == BAND_FM) DataPrint("M0\nT" + String(frequency * 10) + "\n"); else if (band == BAND_OIRT) DataPrint("M0\nT" + String(frequency_OIRT * 10) + "\n"); else DataPrint("M1\nT" + String(frequency_AM) + "\n");
  }

  if (band < BAND_GAP) {
    radio.getStatus(SStatus, USN, WAM, OStatus, BW, MStatus, CN);
    if ((USN < fmscansens * 30) && (WAM < 230) && (OStatus < 80 && OStatus > -80) && (Squelch < SStatus || Squelch == 920)) {
      seek = false;
      radio.setUnMute();
      if (!screenmute) {
        tft.drawBitmap(249, 4, Speaker, 28, 24, GreyoutColor);
      }
      store = true;
    } else {
      seek = true;
      if (RDSSPYUSB) Serial.print("G:\r\nRESET-------\r\n\r\n");
      if (RDSSPYTCP) RemoteClient.print("G:\r\nRESET-------\r\n\r\n");
    }
  } else {
    radio.getStatusAM(SStatus, USN, WAM, OStatus, BW, MStatus, CN);
    if ((USN < amscansens * 30) && (OStatus < 2 && OStatus > -2) && (Squelch < SStatus || Squelch == 920)) {
      seek = false;
      radio.setUnMute();
      if (!screenmute) {
        tft.drawBitmap(249, 4, Speaker, 28, 24, GreyoutColor);
      }
      store = true;
    } else {
      seek = true;
    }
  }
}

void SetTunerPatch() {
  if (TEF != 102 && TEF != 205) {
    radio.init(102);
    uint16_t device;
    uint16_t hw;
    uint16_t sw;
    radio.getIdentification(device, hw, sw);
    TEF = highByte(hw) * 100 + highByte(sw);
    tft.fillScreen(BackgroundColor);
    analogWrite(CONTRASTPIN, map(ContrastSet, 0, 100, 15, 255));

    if (TEF != 102 && TEF != 205) {
      tftPrint(0, myLanguage[language][35], 150, 78, ActiveColor, ActiveColorSmooth, 28);
      for (;;);
    }
    EEPROM.writeByte(EE_BYTE_TEF, TEF);
    EEPROM.commit();
    Tuner_Reset();
    ESP.restart();
  }
}

void IRAM_ATTR read_encoder() {
  if (!digitalRead(ROTARY_PIN_A) || !digitalRead(ROTARY_PIN_B)) {
    if (millis() - rotarytimer >= 15) {
      rotarycounteraccelerator = 2;  // Steady fast
      rotarycounter = 0;
    }
    if (millis() - rotarytimer >= 30) {
      rotarycounteraccelerator = 4;
      rotarycounter = 0;
    }
    if (millis() - rotarytimer >= 45) {
      rotarycounteraccelerator = 6;  // Quick flicks
      rotarycounter = 0;
    }
  }

  static uint8_t old_AB = 3;
  static int8_t encval = 0;
  static const int8_t enc_states[] = {0, -1, 1, 0, 1, 0, 0, -1, -1, 0, 0, 1, 0, 1, -1, 0};

  old_AB <<= 2;

  if (digitalRead(ROTARY_PIN_A)) old_AB |= 0x02;
  if (digitalRead(ROTARY_PIN_B)) old_AB |= 0x01;
  encval += enc_states[( old_AB & 0x0f )];  
  if (encval != 0) stopScanFlag = true;

  if (!(255 - old_AB)) encval = 0; // Unstick -2 or 2

   if (optenc) {
    if (encval >= (int8_t)encThreshold) {
      if (rotarymode) rotary = 1; else rotary = -1;    
	  stopScanFlag = true;
      rotarycounter++;
      rotarytimer = millis();
      encval = 0;
    } else if (encval <= -(int8_t)encThreshold) {
      if (rotarymode) rotary = -1; else rotary = 1;    
	  stopScanFlag = true;
      rotarycounter++;
      rotarytimer = millis();
      encval = 0;
    }
  } else {
    if (encval >= (int8_t)encThreshold) {
      if (rotarymode) rotary = 1; else rotary = -1;    
	  stopScanFlag = true;
      rotarycounter++;
      rotarytimer = millis();
      encval = 0;
    } else if (encval <= -(int8_t)encThreshold) {
      if (rotarymode) rotary = -1; else rotary = 1;    
	  stopScanFlag = true;
      rotarycounter++;
      rotarytimer = millis();
      encval = 0;
    }
  }
}

void MuteScreen(bool setting) {
  if (!setting && screenmute) {
    screenmute = false;
    setupmode = true;
    leave = true;
    tft.writecommand(0x11);
    analogWrite(CONTRASTPIN, map(ContrastSet, 0, 100, 15, 255));
    if (fmListOpen) { DrawFmList(); } else if (vfoDialActive) { drawVfoDial(); } else if (bandPopupActive) { BuildDisplay(); SelectBand(); drawBandPopup(); } else if (band < BAND_GAP) {
      if (afscreen) {
        BuildAFScreen();
        freq_in = 0;
      } else if (advancedRDS) {
        BuildAdvancedRDS();
        freq_in = 0;
      } else {
        BuildDisplay();
        freq_in = 0;
        SelectBand();
      }
    } else {
      BuildDisplay();
      freq_in = 0;
      SelectBand();
    }
    setupmode = false;
  } else if (setting && !screenmute) {
    screenmute = true;
    analogWrite(CONTRASTPIN, 0);
    tft.writecommand(0x10);
  }
}

void DefaultSettings() {
  EEPROM.writeByte(EE_BYTE_CHECKBYTE, EE_CHECKBYTE_VALUE);
  EEPROM.writeUInt(EE_UINT16_FREQUENCY_FM, 10000);
  EEPROM.writeUInt(EE_UINT16_FREQUENCY_OIRT, FREQ_FM_OIRT_START);
  EEPROM.writeByte(EE_BYTE_VOLSET, 0);
  EEPROM.writeUInt(EE_UINT16_CONVERTERSET, 0);
  EEPROM.writeUInt(EE_UINT16_FMLOWEDGESET, 875);
  EEPROM.writeUInt(EE_UINT16_FMHIGHEDGESET, 1080);
  EEPROM.writeByte(EE_BYTE_CONTRASTSET, 50);
  EEPROM.writeByte(EE_BYTE_STEREOLEVEL, 0);
  EEPROM.writeByte(EE_BYTE_BANDFM, FM_BAND_ALL);
  EEPROM.writeByte(EE_BYTE_BANDAM, AM_BAND_ALL);
  EEPROM.writeByte(EE_BYTE_HIGHCUTLEVEL, 70);
  EEPROM.writeByte(EE_BYTE_HIGHCUTOFFSET, 0);
  EEPROM.writeByte(EE_BYTE_LEVELOFFSET, 0);
  EEPROM.writeByte(EE_BYTE_RTBUFFER, 1);
  EEPROM.writeByte(EE_BYTE_EDGEBEEP, 0);
  EEPROM.writeByte(EE_BYTE_SOFTMUTEAM, 1);
  EEPROM.writeByte(EE_BYTE_SOFTMUTEFM, 0);
  EEPROM.writeUInt(EE_UINT16_FREQUENCY_AM, 828);
  EEPROM.writeByte(EE_BYTE_LANGUAGE, 0);
  EEPROM.writeByte(EE_BYTE_SHOWRDSERRORS, 1);
  EEPROM.writeByte(EE_BYTE_TEF, 0);
  EEPROM.writeByte(EE_BYTE_STEPSIZE, 0);
  EEPROM.writeByte(EE_BYTE_TUNEMODE, 0);
  EEPROM.writeByte(EE_BYTE_OPTENC, 0);
  EEPROM.writeByte(EE_BYTE_IMSSET, 1);
  EEPROM.writeByte(EE_BYTE_EQSET, 1);
  EEPROM.writeByte(EE_BYTE_BAND, BAND_FM);
  EEPROM.writeByte(EE_BYTE_LOWLEVELSET, -15);
  EEPROM.writeByte(EE_BYTE_MEMORYPOS, 0);
  EEPROM.writeByte(EE_BYTE_REGION, 0);
  EEPROM.writeByte(EE_BYTE_RDS_UNDERSCORE, 0);
  EEPROM.writeByte(EE_BYTE_USBMODE, 0);
  EEPROM.writeByte(EE_BYTE_WIFI, 0);
  EEPROM.writeByte(EE_BYTE_SUBNETCLIENT, 1);
  EEPROM.writeByte(EE_BYTE_SHOWSWMIBAND, 1);
  EEPROM.writeByte(EE_BYTE_RDS_FILTER, 1);
  EEPROM.writeByte(EE_BYTE_RDS_PIERRORS, 0);
  EEPROM.writeUInt(EE_UINT16_FREQUENCY_LW, 180);
  EEPROM.writeUInt(EE_UINT16_FREQUENCY_MW, 540);
  EEPROM.writeUInt(EE_UINT16_FREQUENCY_SW, 1800);
  EEPROM.writeString(EE_STRING_XDRGTK_KEY, "password");
  EEPROM.writeString(EE_STRING_RABBITEARSUSER, "");
  EEPROM.writeString(EE_STRING_RABBITEARSPASSWORD, "");
  EEPROM.writeByte(EE_BYTE_USESQUELCH, 1);
  EEPROM.writeByte(EE_BYTE_SHOWMODULATION, 1);
  EEPROM.writeByte(EE_BYTE_AM_NB, 0);
  EEPROM.writeByte(EE_BYTE_FM_NB, 0);
  EEPROM.writeByte(EE_BYTE_AUDIOMODE, 0);
  EEPROM.writeByte(EE_BYTE_TOUCH_ROTATING, 0);
  EEPROM.writeUInt(EE_UINT16_LOWEDGEOIRTSET, 0);
  EEPROM.writeUInt(EE_UINT16_HIGHEDGEOIRTSET, 0);
  EEPROM.writeByte(EE_BYTE_POWEROPTIONS, 1);
  EEPROM.writeByte(EE_BYTE_CURRENTTHEME, 0);
  EEPROM.writeByte(EE_BYTE_FMDEFAULTSTEPSIZE, 1);
  EEPROM.writeByte(EE_BYTE_SCREENSAVERSET, 0);
  EEPROM.writeInt(EE_INT16_AMLEVELOFFSET, 0);
  EEPROM.writeByte(EE_BYTE_UNIT, 0);
  EEPROM.writeByte(EE_BYTE_AF, 0);
  EEPROM.writeByte(EE_BYTE_STEREO, 1);
  EEPROM.writeByte(EE_BYTE_BATTERY_OPTIONS, BATTERY_VALUE);
  EEPROM.writeByte(EE_BYTE_AM_CO_DECT, 100);
  EEPROM.writeByte(EE_BYTE_AM_CO_DECT_COUNT, 3);
  EEPROM.writeByte(EE_BYTE_AM_RF_GAIN, 0);
  EEPROM.writeByte(EE_BYTE_SORTAF, 1);
  EEPROM.writeByte(EE_BYTE_STATIONLISTID, 1);
  EEPROM.writeByte(EE_BYTE_FM_DEEMPHASIS, DEEMPHASIS_50);
  EEPROM.writeByte(EE_BYTE_BWSET_FM, 0);
  EEPROM.writeByte(EE_BYTE_BWSET_AM, 2);
  EEPROM.writeByte(EE_BYTE_BANDAUTOSW, 0);
  EEPROM.writeByte(EE_BYTE_FASTPS, 1);
  EEPROM.writeByte(EE_BYTE_TOT, 0);
  EEPROM.writeByte(EE_BYTE_MWREGION, 0);
  EEPROM.writeByte(EE_BYTE_AMSCANSENS, 4);
  EEPROM.writeByte(EE_BYTE_FMSCANSENS, 4);
  EEPROM.writeByte(EE_BYTE_FREQFONT, 3);
  EEPROM.writeByte(EE_BYTE_SKIN, 0);
  EEPROM.writeByte(EE_BYTE_XDRGTKMUTE, 0);
  EEPROM.writeByte(EE_BYTE_FMAGC, 92);
  EEPROM.writeByte(EE_BYTE_AMAGC, 100);
  EEPROM.writeByte(EE_BYTE_FMSI, 1);
  EEPROM.writeByte(EE_BYTE_SCANSTART, 0);
  EEPROM.writeByte(EE_BYTE_SCANSTOP, 9);
  EEPROM.writeByte(EE_BYTE_SCANHOLD, 5);
  EEPROM.writeByte(EE_BYTE_SCANMEM, 1);
  EEPROM.writeByte(EE_BYTE_SCANCANCEL, 0);
  EEPROM.writeByte(EE_BYTE_SCANMUTE, 0);
  EEPROM.writeByte(EE_BYTE_AUTOSQUELCH, 0);
  EEPROM.writeByte(EE_BYTE_LONGBANDPRESS, 0);
  EEPROM.writeByte(EE_BYTE_SHOWCLOCK, 1);
  EEPROM.writeByte(EE_BYTE_SHOWLONGPS, 1);
  EEPROM.writeUInt(EE_UINT16_MEMSTARTFREQ, 875);
  EEPROM.writeUInt(EE_UINT16_MEMSTOPFREQ, 1080);
  EEPROM.writeByte(EE_BYTE_MEMSTARTPOS, 1);
  EEPROM.writeByte(EE_BYTE_MEMSTOPPOS, 10);
  EEPROM.writeByte(EE_BYTE_MEMPIONLY, 1);
  EEPROM.writeByte(EE_BYTE_MEMDOUBLEPI, 0);
  EEPROM.writeByte(EE_BYTE_WAITONLYONSIGNAL, 1);
  EEPROM.writeUInt(EE_UINT16_CALTOUCH1, 300);
  EEPROM.writeUInt(EE_UINT16_CALTOUCH2, 3450);
  EEPROM.writeUInt(EE_UINT16_CALTOUCH3, 300);
  EEPROM.writeUInt(EE_UINT16_CALTOUCH4, 3450);
  EEPROM.writeUInt(EE_UINT16_CALTOUCH5, 3);
  EEPROM.writeByte(EE_BYTE_NTPOFFSET, 1);
  EEPROM.writeByte(EE_BYTE_AUTOLOG, 1);
  EEPROM.writeByte(EE_BYTE_AUTODST, 1);
  EEPROM.writeByte(EE_BYTE_CLOCKAMPM, 0);
  EEPROM.writeUInt(EE_UINT16_PICTLOCK, 0);

#ifdef HAS_AIR_BAND
  EEPROM.writeUInt(EE_UINT16_FREQUENCY_AIR, 135350);
  EEPROM.writeByte(EE_BYTE_AIRSTEPSIZE, 0);
#endif

#ifdef DYNAMIC_SPI_SPEED
  EEPROM.writeByte(EE_BYTE_SPISPEED, 7);
#else
  EEPROM.writeByte(EE_BYTE_SPISPEED, 0);
#endif

#ifdef DEEPELEC_DP_66X
  EEPROM.writeByte(EE_BYTE_ROTARYMODE, 0);
  EEPROM.writeByte(EE_BYTE_INVERTDISPLAY, 0);
  EEPROM.writeByte(EE_BYTE_DISPLAYFLIP, 1);
  EEPROM.writeByte(EE_BYTE_HARDWARE_MODEL, PORTABLE_TOUCH_ILI9341);
#else
  EEPROM.writeByte(EE_BYTE_ROTARYMODE, 0);
  EEPROM.writeByte(EE_BYTE_INVERTDISPLAY, 1);
  EEPROM.writeByte(EE_BYTE_DISPLAYFLIP, 0);
  EEPROM.writeByte(EE_BYTE_HARDWARE_MODEL, BASE_ILI9341);
#endif

  for (int i = 0; i < EE_PRESETS_CNT; i++) {
    EEPROM.writeByte(i + EE_PRESETS_BAND_START, BAND_FM);
    EEPROM.writeUInt((i * 4) + EE_PRESETS_FREQUENCY_START, EE_PRESETS_FREQUENCY);
    EEPROM.writeByte(i + EE_PRESET_BW_START, 0);
    EEPROM.writeByte(i + EE_PRESET_MS_START, 1);

    for (int y = 0; y < 9; y++) {
      EEPROM.writeByte((i * 9) + y + EE_PRESETS_RDSPS_START, '\0');
    }

    for (int y = 0; y < 5; y++) {
      EEPROM.writeByte((i * 5) + y + EE_PRESETS_RDSPI_START, '\0');
    }
  }

  EEPROM.commit();

  handleCreateNewLogbook();
}

void tftReplace(int8_t offset, const String & textold, const String & text, int16_t x, int16_t y, int color, int smoothcolor, int background, uint8_t fontsize) {
  const uint8_t *selectedFont = nullptr;
  if (language == LANGUAGE_CHS) {
    if (fontsize == 16) selectedFont = FONT16;
    if (fontsize == 28) selectedFont = FONT28;
  } else {
    if (fontsize == 16) selectedFont = FONT16;
    if (fontsize == 28) selectedFont = FONT28;
  }
  if (fontsize == 48) selectedFont = FONT48;

  tft.loadFont(selectedFont);
  tft.setTextColor(background, background, false);

  switch (offset) {
    case -1: tft.setTextDatum(TL_DATUM); break;
    case 0: tft.setTextDatum(TC_DATUM); break;
    case 1: tft.setTextDatum(TR_DATUM); break;
  }

  tft.drawString(textold, x, y);
  tft.setTextColor(color, smoothcolor, false);

  switch (offset) {
    case -1: tft.setTextDatum(TL_DATUM); break;
    case 0: tft.setTextDatum(TC_DATUM); break;
    case 1: tft.setTextDatum(TR_DATUM); break;
  }

  String modifiedText = text;
  modifiedText.replace("\n", " ");

  tft.drawString(modifiedText, x, y);
  tft.unloadFont();
}

void tftPrint(int8_t offset, const String & text, int16_t x, int16_t y, int color, int smoothcolor, uint8_t fontsize) {
  const uint8_t *selectedFont = nullptr;
  if (language == LANGUAGE_CHS) {
    if (fontsize == 16) selectedFont = FONT16;
    if (fontsize == 28) selectedFont = FONT28;
  } else {
    if (fontsize == 16) selectedFont = FONT16;
    if (fontsize == 28) selectedFont = FONT28;
  }

  if (fontsize == 48) selectedFont = FONT48;

  tft.loadFont(selectedFont);

  tft.setTextColor(color, smoothcolor, (fontsize == 52 ? true : false));

  switch (offset) {
    case -1: tft.setTextDatum(TL_DATUM); break;
    case 0: tft.setTextDatum(TC_DATUM); break;
    case 1: tft.setTextDatum(TR_DATUM); break;
  }

  String modifiedText = text;
  modifiedText.replace("\n", " ");

  tft.drawString(modifiedText, x, y, 1);
  tft.unloadFont();
}

void deepSleep() {
  analogWrite(SMETERPIN, 0);
  pinMode(STANDBYLED, OUTPUT);
  digitalWrite(STANDBYLED, LOW);
  MuteScreen(1);
  StoreFrequency();
  saveBatteryTimerNow();
  PlaySleep30Gong();
  radio.setMute(); radio.power(1); WiFi.disconnect(true); WiFi.mode(WIFI_OFF); ledcDetachPin(CONTRASTPIN); pinMode(CONTRASTPIN, OUTPUT); digitalWrite(CONTRASTPIN, LOW); delay(150); setCpuFrequencyMhz(10);
       // Ждём отпускания кнопок и уходим в настоящий аппаратный Deep Sleep (< 0.2 мА)
  while (digitalRead(ROTARY_BUTTON) == LOW || digitalRead(MODEBUTTON) == LOW || digitalRead(BWBUTTON) == LOW || digitalRead(BANDBUTTON) == LOW) {
    delay(50);
  }
  uint64_t wakeMask = (1ULL << ROTARY_BUTTON) | (1ULL << BANDBUTTON) | (1ULL << BWBUTTON) | (1ULL << MODEBUTTON);
  #ifdef ESP_EXT1_WAKEUP_ANY_LOW
    esp_sleep_enable_ext1_wakeup(wakeMask, ESP_EXT1_WAKEUP_ANY_LOW);
  #else
    esp_sleep_enable_ext1_wakeup(wakeMask, ESP_EXT1_WAKEUP_ALL_LOW);
  #endif
  // Аппаратно защёлкиваем пины подсветки и светодиода в LOW на время Deep Sleep
  gpio_hold_en((gpio_num_t)CONTRASTPIN);
  gpio_hold_en((gpio_num_t)STANDBYLED);
  gpio_hold_en((gpio_num_t)SMETERPIN);
  gpio_deep_sleep_hold_en();
  // Переводим шины экрана и I2C в высокий импеданс (убираем утечки через пины)
  pinMode(5, INPUT); pinMode(16, INPUT); pinMode(17, INPUT);
  pinMode(18, INPUT); pinMode(21, INPUT); pinMode(22, INPUT); pinMode(23, INPUT);
  esp_deep_sleep_start();
}

void UpdateFonts(byte mode) {
  switch (mode) {
    case 0:                                 // Use in radio mode
      RDSSprite.unloadFont();
      PSSprite.unloadFont();
      FullLineSprite.unloadFont();
      OneBigLineSprite.unloadFont();

      if (language == LANGUAGE_CHS) {
        RDSSprite.loadFont(FONT16);
        if (menu) PSSprite.loadFont(FONT16); else PSSprite.loadFont(FONT28);
        FullLineSprite.loadFont(FONT16);
        OneBigLineSprite.loadFont(FONT28);
      } else {
        RDSSprite.loadFont(FONT16);
        if (menu) PSSprite.loadFont(FONT16); else PSSprite.loadFont(FONT28);
        FullLineSprite.loadFont(FONT16);
        OneBigLineSprite.loadFont(FONT28);
      }
      break;

    case 1:                                 // Unload all
      FullLineSprite.unloadFont();
      OneBigLineSprite.unloadFont();
      RDSSprite.unloadFont();
      PSSprite.unloadFont();
      break;
  }
}

void cancelDXScan() {
  tunemode = scanmodeold;
  memorypos = memoryposold;
  scandxmode = false;
  if (scanmute) {
    radio.setUnMute();
    tft.drawBitmap(249, 4, Speaker, 28, 24, GreyoutColor);

    if (!flashing) {
      tft.fillRoundRect(2, 80, 40, 18, 2, SecondaryColor);
      tftPrint(0, "MEM", 22, 82, BackgroundColor, SecondaryColor, 16);
    }

    SQ = false;
    Squelchold = -2;
  }

  ShowTuneMode();
  ShowMemoryPos();
  if (XDRGTKUSB || XDRGTKTCP) DataPrint("J0\n");
}

void endMenu() {
  tft.fillScreen(BackgroundColor);
  lastDrawnBand = 255;
  radio.clearRDS(fullsearchrds);
  menu = false;
  menuopen = false;
  LowLevelInit = true;
  submenu = false;
  menuoption = ITEM1;
  menupage = INDEX;
  menuitem = 0;
  EEPROM.writeByte(EE_BYTE_VOLSET, VolSet);
  EEPROM.writeUInt(EE_UINT16_CONVERTERSET, ConverterSet);
  EEPROM.writeUInt(EE_UINT16_FMLOWEDGESET, LowEdgeSet);
  EEPROM.writeUInt(EE_UINT16_FMHIGHEDGESET, HighEdgeSet);
  EEPROM.writeByte(EE_BYTE_CONTRASTSET, ContrastSet);
  EEPROM.writeByte(EE_BYTE_STEREOLEVEL, StereoLevel);
  EEPROM.writeByte(EE_BYTE_BANDFM, bandFM);
  EEPROM.writeByte(EE_BYTE_BANDAM, bandAM);
  EEPROM.writeByte(EE_BYTE_HIGHCUTLEVEL, HighCutLevel);
  EEPROM.writeByte(EE_BYTE_HIGHCUTOFFSET, HighCutOffset);
  EEPROM.writeByte(EE_BYTE_LEVELOFFSET, LevelOffset);
  EEPROM.writeByte(EE_BYTE_RTBUFFER, radio.rds.rtbuffer);
  EEPROM.writeByte(EE_BYTE_EDGEBEEP, edgebeep);
  EEPROM.writeByte(EE_BYTE_SOFTMUTEAM, softmuteam);
  EEPROM.writeByte(EE_BYTE_SOFTMUTEFM, softmutefm);
  EEPROM.writeByte(EE_BYTE_LANGUAGE, language);
  EEPROM.writeByte(EE_BYTE_SHOWRDSERRORS, showrdserrors);
  EEPROM.writeByte(EE_BYTE_LOWLEVELSET, LowLevelSet);
  EEPROM.writeByte(EE_BYTE_REGION, radio.rds.region);
  EEPROM.writeByte(EE_BYTE_RDS_UNDERSCORE, radio.underscore);
  EEPROM.writeByte(EE_BYTE_USBMODE, USBmode);
  EEPROM.writeByte(EE_BYTE_WIFI, wifi);
  EEPROM.writeByte(EE_BYTE_SUBNETCLIENT, subnetclient);
  EEPROM.writeByte(EE_BYTE_SHOWSWMIBAND, showSWMIBand);
  EEPROM.writeByte(EE_BYTE_RDS_FILTER, radio.rds.filter);
  EEPROM.writeByte(EE_BYTE_RDS_PIERRORS, radio.rds.pierrors);
  EEPROM.writeByte(EE_BYTE_USESQUELCH, usesquelch);
  EEPROM.writeByte(EE_BYTE_SHOWMODULATION, showmodulation);
  EEPROM.writeByte(EE_BYTE_AM_NB, amnb);
  EEPROM.writeByte(EE_BYTE_FM_NB, fmnb);
  EEPROM.writeByte(EE_BYTE_AUDIOMODE, audiomode);
  EEPROM.writeByte(EE_BYTE_TOUCH_ROTATING, touchrotating);
  EEPROM.writeUInt(EE_UINT16_LOWEDGEOIRTSET, LowEdgeOIRTSet);
  EEPROM.writeUInt(EE_UINT16_HIGHEDGEOIRTSET, HighEdgeOIRTSet);
  EEPROM.writeByte(EE_BYTE_HARDWARE_MODEL, hardwaremodel);
  EEPROM.writeByte(EE_BYTE_POWEROPTIONS, poweroptions);
  EEPROM.writeByte(EE_BYTE_CURRENTTHEME, CurrentTheme);
  EEPROM.writeByte(EE_BYTE_FMDEFAULTSTEPSIZE, fmdefaultstepsize);
  EEPROM.writeByte(EE_BYTE_SCREENSAVERSET, screensaverset);
  EEPROM.writeInt(EE_INT16_AMLEVELOFFSET, AMLevelOffset);
  EEPROM.writeByte(EE_BYTE_UNIT, unit);
  EEPROM.writeByte(EE_BYTE_AF, af);
  EEPROM.writeByte(EE_BYTE_STEREO, StereoToggle);
  EEPROM.writeByte(EE_BYTE_BATTERY_OPTIONS, batteryoptions);
  EEPROM.writeByte(EE_BYTE_AM_CO_DECT, amcodect);
  EEPROM.writeByte(EE_BYTE_AM_CO_DECT_COUNT, amcodectcount);
  EEPROM.writeByte(EE_BYTE_AM_RF_GAIN, amgain);
  EEPROM.writeByte(EE_BYTE_SORTAF, radio.rds.sortaf);
  EEPROM.writeByte(EE_BYTE_STATIONLISTID, stationlistid);
  EEPROM.writeByte(EE_BYTE_FM_DEEMPHASIS, fmdeemphasis);
  EEPROM.writeByte(EE_BYTE_FASTPS, radio.rds.fastps);
  EEPROM.writeByte(EE_BYTE_TOT, tot);
  EEPROM.writeByte(EE_BYTE_MWREGION, mwstepsize);
#ifdef HAS_AIR_BAND
  EEPROM.writeByte(EE_BYTE_AIRSTEPSIZE, airstepsize);
#endif
  EEPROM.writeByte(EE_BYTE_SPISPEED, spispeed);
  EEPROM.writeByte(EE_BYTE_AMSCANSENS, amscansens);
  EEPROM.writeByte(EE_BYTE_FMSCANSENS, fmscansens);
  EEPROM.writeByte(EE_BYTE_FREQFONT, freqfont);
  EEPROM.writeByte(EE_BYTE_SKIN, CurrentSkin);
  EEPROM.writeByte(EE_BYTE_XDRGTKMUTE, XDRGTKMuteScreen);
  EEPROM.writeByte(EE_BYTE_FMAGC, fmagc);
  EEPROM.writeByte(EE_BYTE_AMAGC, amagc);
  EEPROM.writeByte(EE_BYTE_FMSI, fmsi);
  EEPROM.writeByte(EE_BYTE_SCANSTART, scanstart);
  EEPROM.writeByte(EE_BYTE_SCANSTOP, scanstop);
  EEPROM.writeByte(EE_BYTE_SCANHOLD, scanhold);
  EEPROM.writeByte(EE_BYTE_SCANMEM, scanmem);
  EEPROM.writeByte(EE_BYTE_SCANCANCEL, scancancel);
  EEPROM.writeByte(EE_BYTE_SCANMUTE, scanmute);
  EEPROM.writeByte(EE_BYTE_AUTOSQUELCH, autosquelch);
  EEPROM.writeByte(EE_BYTE_LONGBANDPRESS, longbandpress);
  EEPROM.writeByte(EE_BYTE_SHOWCLOCK, showclock);
  EEPROM.writeByte(EE_BYTE_SHOWLONGPS, showlongps);
  EEPROM.writeUInt(EE_UINT16_MEMSTARTFREQ, memstartfreq);
  EEPROM.writeUInt(EE_UINT16_MEMSTOPFREQ, memstopfreq);
  EEPROM.writeByte(EE_BYTE_MEMSTARTPOS, memstartpos);
  EEPROM.writeByte(EE_BYTE_MEMSTOPPOS, memstoppos);
  EEPROM.writeByte(EE_BYTE_MEMPIONLY, mempionly);
  EEPROM.writeByte(EE_BYTE_MEMDOUBLEPI, memdoublepi);
  EEPROM.writeByte(EE_BYTE_WAITONLYONSIGNAL, scanholdonsignal);
  EEPROM.writeByte(EE_BYTE_NTPOFFSET, NTPoffset);
  EEPROM.writeByte(EE_BYTE_AUTOLOG, autolog);
  EEPROM.writeByte(EE_BYTE_AUTODST, autoDST);
  EEPROM.writeByte(EE_BYTE_CLOCKAMPM, clockampm);
  EEPROM.writeUInt(EE_UINT16_PICTLOCK, radio.rds.PICTlock);
  EEPROM.commit();
  if (af == 2) radio.rds.afreg = true; else radio.rds.afreg = false;
  Serial.end();
  if (wifi) remoteip = IPAddress (WiFi.localIP()[0], WiFi.localIP()[1], WiFi.localIP()[2], subnetclient);
  if (USBmode) Serial.begin(19200); else Serial.begin(115200);

  leave = true;
  PSSprite.unloadFont();
  if (language == LANGUAGE_CHS) PSSprite.loadFont(FONT28); else PSSprite.loadFont(FONT28);
  PSSprite.setTextDatum(TL_DATUM);
  BuildDisplay();
  SelectBand();
}

void startFMDXScan() {
  ScreensaverTimerSet(screensaverOptions[screensaverset]);
  if (screensaverset) ScreensaverTimerRestart();
  initdxscan = true;
  scanholdflag = false;
  autologged = false;
  for (byte i = 0; i < 100; i++) {
    rabbitearspi[i] = 0;
    rabbitearstime[i][0] = 0;
  }

  if (menu) endMenu();
  if (afscreen || advancedRDS) {
    BuildDisplay();
    freq_in = 0;
  }

  memoryposold = memorypos;
  if (memorypos > scanstop || memorypos < scanstart) memorypos = scanstart;
  scanmodeold = tunemode;

  if (scanmem) {
    tunemode = TUNE_MEM;
    if (band != presets[memorypos].band) {
      band = presets[memorypos].band;
      SelectBand();
    }
    DoMemoryPosTune();
  } else {
    tunemode = TUNE_MAN;
    if (band != presets[memorypos].band) {
      band = presets[memorypos].band;
      SelectBand();
    }
    TuneUp();
    ShowFreq(0);
  }
  if (scanmute) {
    radio.setMute();
    tft.drawBitmap(249, 4, Speaker, 28, 24, PrimaryColor);
    SQ = true;
    Squelchold = -2;
  }
  scantimer = millis();
  scandxmode = true;
  ShowTuneMode();
  if (XDRGTKUSB || XDRGTKTCP) DataPrint("J1\n");
}

void rabbitearssend () {
  if (WiFi.status() != WL_CONNECTED) return;
  String RabbitearsURL = "http://rabbitears.info/tvdx/fm_spot";
  WiFiClient RabbitearsClient;
  HTTPClient http;
  byte i;
  String json = String("{\"tuner_key\":\"");
  json += RabbitearsUser;
  json += String("\",\"password\":\"");
  json += RabbitearsPassword;
  json += String("\",");
  json += String("\"signal\":{");
  for (i = 0; i < 100; i++) {
    if (rabbitearspi[i]) {
      json += String("\"");
      json += String((i * 2 + 881) * 100000);
      json += String("\":{\"time\":\"");
      json += String(rabbitearstime[i]);
      json += String("\",\"pi_code\":");
      json += String(rabbitearspi[i]);
      json += String("},");
    }
  }
  json.remove(json.length() - 1); // remove trailing comma
  json += String("}}");
  http.begin(RabbitearsClient, RabbitearsURL.c_str());
  http.addHeader("Content-Type", "application/json");
  http.POST(json);
  http.end();
}

void setAutoSpeedSPI() {
#ifdef DYNAMIC_SPI_SPEED
  switch (frequency / 10) {
    case 875 ... 877: tft.setSPISpeed(28); break;
    case 878 ... 881: tft.setSPISpeed(24); break;
    case 882 ... 892: tft.setSPISpeed(42); break;
    case 893 ... 899: tft.setSPISpeed(31); break;
    case 900 ... 904: tft.setSPISpeed(12); break;
    case 905 ... 906: tft.setSPISpeed(16); break;
    case 907 ... 910: tft.setSPISpeed(11); break;
    case 911 ... 916: tft.setSPISpeed(15); break;
    case 917 ... 921: tft.setSPISpeed(24); break;
    case 922 ... 928: tft.setSPISpeed(13); break;
    case 929: tft.setSPISpeed(11); break;
    case 930 ... 932: tft.setSPISpeed(13); break;
    case 933 ... 939: tft.setSPISpeed(18); break;
    case 940 ... 941: tft.setSPISpeed(12); break;
    case 942: tft.setSPISpeed(17); break;
    case 943 ... 949: tft.setSPISpeed(15); break;
    case 950: tft.setSPISpeed(19); break;
    case 951: tft.setSPISpeed(15); break;
    case 952 ... 960: tft.setSPISpeed(22); break;
    case 961 ... 965: tft.setSPISpeed(15); break;
    case 966 ... 973: tft.setSPISpeed(22); break;
    case 974 ... 979: tft.setSPISpeed(17); break;
    case 980 ... 982: tft.setSPISpeed(20); break;
    case 983 ... 987: tft.setSPISpeed(18); break;
    case 988 ... 993: tft.setSPISpeed(11); break;
    case 994 ... 996: tft.setSPISpeed(18); break;
    case 997 ... 1005: tft.setSPISpeed(11); break;
    case 1006: tft.setSPISpeed(13); break;
    case 1007 ... 1011: tft.setSPISpeed(11); break;
    case 1012 ... 1016: tft.setSPISpeed(18); break;
    case 1017 ... 1026: tft.setSPISpeed(13); break;
    case 1027 ... 1035: tft.setSPISpeed(23); break;
    case 1036 ... 1038: tft.setSPISpeed(15); break;
    case 1039 ... 1042: tft.setSPISpeed(12); break;
    case 1043 ... 1047: tft.setSPISpeed(23); break;
    case 1048 ... 1050: tft.setSPISpeed(28); break;
    case 1051 ... 1062: tft.setSPISpeed(15); break;
    case 1063 ... 1068: tft.setSPISpeed(18); break;
    case 1069 ... 1074: tft.setSPISpeed(14); break;
    case 1075: tft.setSPISpeed(17); break;
    case 1076 ... 1080: tft.setSPISpeed(15); break;
    default: tft.setSPISpeed(30); break;
  }
#endif
}

uint8_t doAutoMemory(uint16_t startfreq, uint16_t stopfreq, uint8_t startmem, uint8_t stopmem, bool rdsonly, uint8_t doublepi) {
  uint8_t error = 0;
  uint8_t counter = 0;
  uint8_t rangestart = startmem;
  uint16_t _current = frequency;
  uint16_t totalIterations = (stopfreq - startfreq) + 1;
  uint16_t currentIteration = 0;
  uint8_t percent = 0;
  uint8_t percentold = 0;
  bool stopScanning = false;
  bool dostore = false;

  radio.setMute();
  radio.power(0);
  band = BAND_FM;
  tunemode = TUNE_MAN;

  tft.drawRect(59, 109, 202, 8, FrameColor);
  tft.fillRect(60, 110, 200, 6, GreyoutColor);
  tftPrint(1, myLanguage[language][272], 120, 155, ActiveColor, ActiveColorSmooth, 16);

  for (frequency = startfreq * 10; frequency <= stopfreq * 10; frequency += 10) {
    if (stopScanning) {
      break;
    }

    currentIteration++;
    percent = (currentIteration * 100) / totalIterations;

    radio.SetFreq(frequency);
    radio.clearRDS(fullsearchrds);
    delay(50);
    radio.getStatus(SStatus, USN, WAM, OStatus, BW, MStatus, CN);
    if ((USN < fmscansens * 30) && (WAM < 230) && (OStatus < 80 && OStatus > -80)) {
      for (byte y = 0; y < 20; y++) {
        delay(50);
        radio.readRDS(showrdserrors);
      }

      dostore = true;
      if (doublepi != 0) {
        for (byte x = (doublepi == 1 ? rangestart : 0); x <= (doublepi == 1 ? stopmem : EE_PRESETS_CNT - 1); x++) {
          if (presets[x].RDSPI[0] != '\0') {
            bool allMatch = true;

            for (byte i = 0; i < 4; i++) {
              if (presets[x].RDSPI[i] != radio.rds.picode[i]) {
                allMatch = false;
                break;
              }
            }

            if (allMatch) {
              dostore = false;
              break;
            }
          }
        }
      }

      if (((rdsonly && radio.rds.hasRDS) || !rdsonly) && dostore) {
        StoreMemoryPos(startmem);
        counter ++;
        startmem++;
        if (startmem > stopmem) {
          error = 1;
          stopScanning = true;
          break;
        }
        dostore = false;
      }
    }

    if (percent != percentold) {
      switch (CurrentTheme) {
        case 7:
          SignalSprite.pushImage(-107, -95, 292, 170, popupbackground_wo);
          SquelchSprite.pushImage(-177, -135, 292, 170, popupbackground_wo);
          break;

        default:
          SignalSprite.pushImage(-107, -95, 292, 170, popupbackground);
          SquelchSprite.pushImage(-177, -135, 292, 170, popupbackground);
          break;
      }

      SignalSprite.setTextColor(SecondaryColor, SecondaryColorSmooth, false);
      SignalSprite.setTextDatum(TC_DATUM);
      SignalSprite.loadFont(FONT28);
      SignalSprite.drawString(String(percent) + "%", 40, 0);
      SignalSprite.unloadFont();
      SignalSprite.pushSprite(120, 125);

      if (language == LANGUAGE_CHS) SquelchSprite.loadFont(FONT16); else SquelchSprite.loadFont(FONT16);
      SquelchSprite.setTextColor(PrimaryColor, PrimaryColorSmooth, false);
      SquelchSprite.drawString(String(counter), 0, 0);
      SquelchSprite.pushSprite(200, 155);

      tft.fillRect(60, 110, 2 * percent, 6, BarInsignificantColor);

      percentold = percent;
    }
    if (digitalRead(MODEBUTTON) == LOW) {
      while (digitalRead(MODEBUTTON)) delay(50);
      error = 2;
      stopScanning = true;
      break;
    }
  }

  frequency = _current;
  radio.SetFreq(frequency);
  radio.clearRDS(fullsearchrds);
  radio.setUnMute();
  SQ = false;

  return error;
}



uint8_t bandToPopupIdx(byte b) {
  if (b == BAND_FM) return 0;
  if (b == BAND_OIRT) return 1;
  if (b == BAND_LW) return 2;
  if (b == BAND_MW) return 3;
  return 4;
}

byte popupIdxToBand(uint8_t idx) {
  if (idx == 0) return BAND_FM;
  if (idx == 1) return BAND_OIRT;
  if (idx == 2) return BAND_LW;
  if (idx == 3) return BAND_MW;
  return BAND_SW;
}

void drawBandGlyph(uint8_t idx, int16_t cx, int16_t cy, uint16_t col, uint16_t gold) {
  if (idx == 0) {
    tft.drawCircle(cx - 5, cy, 6, col);
    tft.drawCircle(cx + 5, cy, 6, gold);
  } else if (idx == 1) {
    tft.drawFastVLine(cx, cy - 7, 15, gold);
    tft.drawFastHLine(cx - 8, cy - 3, 17, col);
    tft.drawFastHLine(cx - 5, cy + 1, 11, col);
  } else if (idx == 2) {
    for (int i = -12; i < 12; i++) {
      int y1 = cy - (int)(sinf(i * 0.26f) * 5.0f);
      int y2 = cy - (int)(sinf((i + 1) * 0.26f) * 5.0f);
      tft.drawLine(cx + i, y1, cx + i + 1, y2, col);
    }
  } else if (idx == 3) {
    tft.drawLine(cx, cy - 7, cx - 4, cy + 7, gold);
    tft.drawLine(cx, cy - 7, cx + 4, cy + 7, gold);
    tft.drawFastHLine(cx - 3, cy + 2, 7, gold);
    tft.drawCircle(cx, cy - 5, 5, col);
    tft.drawCircle(cx, cy - 5, 9, col);
  } else {
    tft.drawFastHLine(cx - 14, cy - 7, 29, gold);
    tft.drawLine(cx - 12, cy + 7, cx, cy - 6, col);
    tft.drawLine(cx, cy - 6, cx + 12, cy + 7, col);
    tft.fillCircle(cx, cy - 6, 2, TFT_YELLOW);
  }
}

void drawBandPopup() {
  const uint16_t PH_BG = 0x08A6, PH_TURQ = 0x07F5, PH_GOLD = 0xFEA0, PH_CARD = 0x0192, PH_CUR = 0x0261, PH_SEL = 0x0355;
  tft.fillRect(0, 0, 320, 240, PH_BG);
  tft.drawRoundRect(0, 0, 320, 240, 6, PH_TURQ);
  tft.drawRoundRect(2, 2, 316, 236, 4, PH_GOLD);
  tft.fillCircle(6, 6, 2, PH_GOLD); tft.fillCircle(313, 6, 2, PH_GOLD);
  tft.fillCircle(6, 233, 2, PH_GOLD); tft.fillCircle(313, 233, 2, PH_GOLD);

  tftPrint(0, tr3("ОБЕРІТЬ ДІАПАЗОН", "KIES GOLFLENGTENBAND", "SELECT BAND"), 160, 10, PH_TURQ, PH_BG, 16);
  tft.drawFastHLine(24, 30, 272, PH_GOLD);

  const char* bNames[] = {
    "FM (87.5-108)",
    tr3("УКВ (65.9-74)", "OIRT (65.9-74)", "OIRT (65.9-74)"),
    tr3("ДВ (LW)", "LG (LW)", "LW (144-513)"),
    tr3("СВ (MW)", "MG (MW)", "MW (522-1710)"),
    tr3("КВ (SW)", "KG (SW)", "SW (2.3-27M)")
  };

  for (uint8_t i = 0; i < 5; i++) {
    uint16_t bx = (i < 4) ? (12 + (i % 2) * 150) : 44;
    uint16_t by = (i < 4) ? (40 + (i / 2) * 64) : 170;
    uint16_t bw = (i < 4) ? 146 : 232;
    uint16_t bh = 56;
    bool isSel = (bandPopupIdx == i);
    bool isCur = (band == popupIdxToBand(i));
    uint16_t bg = isSel ? PH_SEL : (isCur ? PH_CUR : PH_CARD);
    uint16_t brd = isSel ? PH_GOLD : (isCur ? 0x07E0 : PH_TURQ);

    tft.fillRoundRect(bx, by, bw, bh, 7, bg);
    tft.drawRoundRect(bx, by, bw, bh, 7, brd);
    if (isSel || isCur) tft.drawRoundRect(bx + 1, by + 1, bw - 2, bh - 2, 6, brd);

    drawBandGlyph(i, bx + bw / 2, by + 16, isSel ? TFT_WHITE : PH_TURQ, PH_GOLD);
    tftPrint(0, bNames[i], bx + bw / 2, by + 33, isSel ? TFT_WHITE : (isCur ? 0x07E0 : 0xFFDF), bg, 16);
  }
}
void openBandPopup() {
  bandPopupActive = true;
  bandPopupIdx = bandToPopupIdx(band);
  drawBandPopup();
}

void applyBandPopupSelection(uint8_t idx) {
  bandPopupActive = false;
  byte newBand = popupIdxToBand(idx);
  tft.fillScreen(BackgroundColor);
  lastDrawnBand = 255;
  if (newBand != band) {
    band = newBand;
    radio.clearRDS(fullsearchrds);
    StoreFrequency();
    SelectBand();
    if (XDRGTKUSB || XDRGTKTCP) {
      if (band == BAND_FM) DataPrint("M0\nT" + String(frequency * 10) + "\n");
      else if (band == BAND_OIRT) DataPrint("M0\nT" + String(frequency_OIRT * 10) + "\n");
      else DataPrint("M1\nT" + String(frequency_AM) + "\n");
    }
  } else {
    BuildDisplay();
    SelectBand();
    ShowFreq(0);
  }
  ScreensaverTimerRestart();
}

void doBandToggle() {
  if (tunemode != TUNE_MEM) {
    openBandPopup();
  } else {
    scanmodeold = tunemode;
    startFMDXScan();
    return;
  }
  ScreensaverTimerRestart();
}

void StoreMemoryPos(uint8_t _pos) {
  EEPROM.writeByte(_pos + EE_PRESETS_BAND_START, band);
  EEPROM.writeByte(_pos + EE_PRESET_BW_START, BWset);
  EEPROM.writeByte(_pos + EE_PRESET_MS_START, StereoToggle);
  if (band == BAND_FM) {//todo air
    EEPROM.writeUInt((_pos * 4) + EE_PRESETS_FREQUENCY_START, frequency);
  } else if (band == BAND_OIRT) {
    EEPROM.writeUInt((_pos * 4) + EE_PRESETS_FREQUENCY_START, frequency_OIRT);
  } else if (band == BAND_LW) {
    EEPROM.writeUInt((_pos * 4) + EE_PRESETS_FREQUENCY_START, frequency_LW);
  } else if (band == BAND_MW) {
    EEPROM.writeUInt((_pos * 4) + EE_PRESETS_FREQUENCY_START, frequency_MW);
  } else {
    EEPROM.writeUInt((_pos * 4) + EE_PRESETS_FREQUENCY_START, frequency_SW);
  }

  presets[_pos].band = band;
  presets[_pos].bw = BWset;
  presets[_pos].ms = StereoToggle;

  String stationName = radio.rds.stationName;
  char stationNameCharArray[10];
  char picodeArray[7];
  stationName.toCharArray(stationNameCharArray, sizeof(stationNameCharArray));
  memcpy(picodeArray, radio.rds.picode, sizeof(picodeArray));

  for (int y = 0; y < 9; y++) {
    presets[_pos].RDSPS[y] = (y < strlen(stationNameCharArray)) ? stationNameCharArray[y] : '\0';
    EEPROM.writeByte((_pos * 9) + y + EE_PRESETS_RDSPS_START, presets[_pos].RDSPS[y]);
  }

  for (int y = 0; y < 5; y++) {
    presets[_pos].RDSPI[y] = (y < sizeof(picodeArray)) ? picodeArray[y] : '\0';
    EEPROM.writeByte((_pos * 5) + y + EE_PRESETS_RDSPI_START, presets[_pos].RDSPI[y]);
  }

  EEPROM.commit();

  if (band == BAND_FM) {//todo air
    presets[_pos].frequency = frequency;
  } else if (band == BAND_OIRT) {
    presets[_pos].frequency = frequency_OIRT;
  } else if (band == BAND_LW) {
    presets[_pos].frequency = frequency_LW;
  } else if (band == BAND_MW) {
    presets[_pos].frequency = frequency_MW;
  } else {
    presets[_pos].frequency = frequency_SW;
  }
}

void ClearMemoryRange(uint8_t start, uint8_t stop) {
  for (uint8_t pos = start; pos <= stop; pos++) {
    EEPROM.writeByte(pos + EE_PRESETS_BAND_START, BAND_FM);
    EEPROM.writeUInt((pos * 4) + EE_PRESETS_FREQUENCY_START, EE_PRESETS_FREQUENCY);
    EEPROM.writeByte(pos + EE_PRESET_BW_START, 0);
    EEPROM.writeByte(pos + EE_PRESET_MS_START, 1);

    for (int y = 0; y < 9; y++) {
      EEPROM.writeByte((pos * 9) + y + EE_PRESETS_RDSPS_START, '\0');
      presets[pos].RDSPS[y] = '\0';
    }

    for (int y = 0; y < 5; y++) {
      EEPROM.writeByte((pos * 5) + y + EE_PRESETS_RDSPI_START, '\0');
      presets[pos].RDSPI[y] = '\0';
    }

    EEPROM.commit();
    presets[pos].band = BAND_FM;
    presets[pos].frequency = EE_PRESETS_FREQUENCY;
  }
}

void IRAM_ATTR Touch_IRQ_Handler() {
  touch_detect = true;
}


byte numval[16] = {
  2, 3, 127, 5, 6, 0, 9, 13, 8, 7, 4, 1, 0, 0, 0, 0
};

int GetNum(void) {
  int16_t temp;
  int cnt = 0;
  unsigned int num;

  Wire.beginTransmission(0x20);
  Wire.write(0x00);
  Wire.endTransmission();
  Wire.requestFrom(0x20, 2);

  if (Wire.available() == 2) {
    keypadtimer = millis();
    temp = Wire.read() & 0xFF;
    temp |= (Wire.read() & 0xFF) * 256;
    for (int i = 0; i < 16; i++) {
      if ((temp & 0x01) == 0) {
        num = numval[i];
        cnt ++;
      }
      temp >>= 1;
    }
    if (cnt == 1)
      return num;
  }

  return -1;
}

void ShowNum(int val) {
  switch (freqfont) {
    case 0: FrequencySprite.loadFont(FREQFONT0); break;
    case 1: FrequencySprite.loadFont(FREQFONT1); break;
    case 2: FrequencySprite.loadFont(FREQFONT2); break;
    case 3: FrequencySprite.loadFont(FREQFONT3); break;
    case 4: FrequencySprite.loadFont(FREQFONT4); break;
    case 5: FrequencySprite.loadFont(FREQFONT5); break;
  }

  FrequencySprite.setTextDatum(TR_DATUM);

  FrequencySprite.fillSprite(BackgroundColor);
  FrequencySprite.setTextColor(SecondaryColor, SecondaryColorSmooth, false);
  FrequencySprite.drawString(String(val) + " ", 218, -6);
  FrequencySprite.pushSprite(46, 46);

  FrequencySprite.unloadFont();
}

void TuneFreq(int temp) {
  aftest = true;
  aftimer = millis();

  if (band == BAND_FM) {
    while (temp < (LowEdgeSet * 10)) temp = temp * 10;
    if (temp > (HighEdgeSet * 10)) {
      if (edgebeep) EdgeBeeper();
    } else {
      frequency = temp;
    }
    radio.SetFreq(frequency);
  } else if (band == BAND_OIRT) {
    while (temp < (LowEdgeOIRTSet * 10)) temp = temp * 10;
    if (temp > HighEdgeOIRTSet) {
      if (edgebeep) EdgeBeeper();
    } else {
      frequency_OIRT = temp;
    }
    radio.SetFreq(frequency_OIRT);
  } else if (band == BAND_LW) {
    while (temp < LWLowEdgeSet) temp = temp * 10;
    if (temp > LWHighEdgeSet) {
      if (edgebeep) EdgeBeeper();
    } else {
      frequency_AM = temp;
    }
    radio.SetFreqAM(frequency_AM);
    frequency_LW = frequency_AM;
  } else if (band == BAND_MW) {
    while (temp < MWLowEdgeSet) temp = temp * 10;
    if (temp > MWHighEdgeSet) {
      if (edgebeep) EdgeBeeper();
    } else {
      frequency_AM = temp;
    }
    radio.SetFreqAM(frequency_AM);
    frequency_MW = frequency_AM;
  } else if (band == BAND_SW) {
    while (temp < SWLowEdgeSet) temp = temp * 10;
    if (temp > SWHighEdgeSet) {
      if (edgebeep) EdgeBeeper();
    } else {
      frequency_AM = temp;
    }
    radio.SetFreqAM(frequency_AM);
    frequency_SW = frequency_AM;
  }

  radio.clearRDS(fullsearchrds);
  if (RDSSPYUSB) Serial.print("G:\r\nRESET-------\r\n\r\n");
  if (RDSSPYTCP) RemoteClient.print("G:\r\nRESET-------\r\n\r\n");
}

void NumpadProcess(int num) {
  if (scandxmode) {
    if (num == 127) {
      ShowFreq(5);
      ShowFreq(0);
    }
  } else {
    if (num == 127) {
      freq_in = 0;
      menuoption = ITEM1;
      menupage = DXMODE;
      menuitem = 0;
#ifdef DYNAMIC_SPI_SPEED
      if (spispeed == 7) tft.setSPISpeed(40);
#endif
      submenu = true;
      menu = true;
      PSSprite.unloadFont();
      if (language == LANGUAGE_CHS) PSSprite.loadFont(FONT16); else PSSprite.loadFont(FONT16);
      BuildMenu();
      ScreensaverTimerSet(OFF);
    } else if (num == 13) {
      if (freq_in != 0) {
        TuneFreq(freq_in);
        if (XDRGTKUSB || XDRGTKTCP) {
          if (band == BAND_FM) DataPrint("M0\nT" + String(frequency * 10) + "\n"); else if (band == BAND_OIRT) DataPrint("M0\nT" + String(frequency_OIRT * 10) + "\n"); else DataPrint("M1\nT" + String(frequency_AM) + "\n");
        }
        if (!memorystore) {
          if (!memtune) radio.clearRDS(fullsearchrds);
          memtune = false;
          ShowFreq(0);
          store = true;
        }
      } else {
        ShowFreq(0);
      }
      freq_in = 0;
    } else {
      if (freq_in / 10000 == 0) {
        freq_in = freq_in * 10 + num;
      }
      ShowNum(freq_in);
    }
  }
}

void toggleiMSEQ() {
  if (band < BAND_GAP) {
    if (iMSEQ == 0) iMSEQ = 1;

    if (iMSEQ == 4) {
      iMSset = 0;
      EQset = 0;
      updateiMS();
      updateEQ();
      iMSEQ = 0;
    }
    if (iMSEQ == 3) {
      iMSset = 1;
      EQset = 0;
      updateiMS();
      updateEQ();
      iMSEQ = 4;
    }
    if (iMSEQ == 2) {
      iMSset = 0;
      EQset = 1;
      updateiMS();
      updateEQ();
      iMSEQ = 3;
    }
    if (iMSEQ == 1) {
      iMSset = 1;
      EQset = 1;
      updateiMS();
      updateEQ();
      iMSEQ = 2;
    }
    EEPROM.writeByte(EE_BYTE_IMSSET, iMSset);
    EEPROM.writeByte(EE_BYTE_EQSET, EQset);
    EEPROM.commit();
    if (XDRGTKUSB || XDRGTKTCP) DataPrint("G" + String(!EQset) + String(!iMSset) + "\n");
  }
}

void doLog() {
  if (!autologged && RDSstatus && radio.rds.correctPI != 0) {
    if (autolog) {
      switch (addRowToCSV()) {
        case 0: ShowFreq(2); break;
        case 1: ShowFreq(3); break;
        case 2: ShowFreq(4); break;
      }

      delay(200);
      ShowFreq(0);
    }
    autologged = true;
  }
}

HSV RGB565toHSV(uint16_t color) {
  uint8_t r = ((color >> 11) & 0x1F) * 8;  // Convert 5-bit to 8-bit
  uint8_t g = ((color >> 5) & 0x3F) * 4;   // Convert 6-bit to 8-bit
  uint8_t b = (color & 0x1F) * 8;          // Convert 5-bit to 8-bit

  float rf = r / 255.0, gf = g / 255.0, bf = b / 255.0;
  float maxVal = max(rf, max(gf, bf));
  float minVal = min(rf, min(gf, bf));
  float delta = maxVal - minVal;

  HSV hsv;
  hsv.v = maxVal;

  if (delta < 0.0001) {
    hsv.h = 0;
    hsv.s = 0;
  } else {
    hsv.s = delta / maxVal;

    if (maxVal == rf)
      hsv.h = fmod(((gf - bf) / delta), 6.0);
    else if (maxVal == gf)
      hsv.h = ((bf - rf) / delta) + 2.0;
    else
      hsv.h = ((rf - gf) / delta) + 4.0;

    hsv.h *= 60.0;
    if (hsv.h < 0)
      hsv.h += 360.0;
  }
  return hsv;
}

uint16_t HSVtoRGB565(float h, float s, float v) {
  float c = v * s;
  float x = c * (1 - fabs(fmod(h / 60.0, 2) - 1));
  float m = v - c;

  float rf, gf, bf;
  if (h < 60) {
    rf = c, gf = x, bf = 0;
  } else if (h < 120) {
    rf = x, gf = c, bf = 0;
  } else if (h < 180) {
    rf = 0, gf = c, bf = x;
  } else if (h < 240) {
    rf = 0, gf = x, bf = c;
  } else if (h < 300) {
    rf = x, gf = 0, bf = c;
  } else {
    rf = c, gf = 0, bf = x;
  }

  uint8_t r = (rf + m) * 255;
  uint8_t g = (gf + m) * 255;
  uint8_t b = (bf + m) * 255;

  return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3);
}
void drawPinTopButtons() {
  bool isUa = (strcmp(myLanguage[language][0], "Українська") == 0);
  tft.drawRoundRect(4, 12, 86, 38, 6, PrimaryColor);
  tftPrint(0, isUa ? tr3("ХВИЛЯ/АП", "GOLF/AM", "WAVE/AM") : "AUTO MEM", 47, 23, PrimaryColor, BackgroundColor, 16);
  tft.drawRoundRect(230, 12, 86, 38, 6, PrimaryColor);
  tftPrint(0, isUa ? tr3("ХВИЛЯ/РЧ", "GOLF/RF", "WAVE/RF") : "FREQ PAD", 273, 23, PrimaryColor, BackgroundColor, 16);
}
