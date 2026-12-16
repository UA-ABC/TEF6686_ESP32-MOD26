#include <Preferences.h>
#include <stdint.h>
extern uint8_t submenu;
extern void UpdateFonts(uint8_t mode);
extern bool batPopupOpen;
extern uint8_t batReserveMsg;
extern uint8_t balunView;
extern uint8_t dxCalcView;
extern bool fromDavinci;
extern uint8_t davinciSubPage;
#include "book_pages.h"
#include "touch.h"
extern uint8_t lastDrawnBand;
extern uint8_t sbView;
extern void announceFmSlotSaved(uint16_t freq);
extern void announceFmSlotCleared();
#include "language.h"
#include "constants.h"
#include "config.h"
#include <EEPROM.h>
extern uint16_t BackgroundColor;
extern unsigned int frequency;
extern unsigned int frequency_AM;
extern unsigned int frequency_LW;
extern unsigned int frequency_MW;
extern unsigned int frequency_SW;
extern uint16_t PrimaryColor;
extern uint16_t ActiveColor;
extern byte screensaverset;
extern bool screensavertriggered;
extern void WakeToSleep(bool yes);
extern void ScreensaverTimerRestart();
extern void ScreensaverTimerReopen();
extern void ScreensaverTimerSet(byte value);
extern bool vfoDialActive;
extern void openVfoDial();
extern void closeVfoDial();
extern void stepVfoDial(int steps);
extern void openFreqPad();
extern void drawVfoHeader();
extern void RoundStep();
extern bool bandPopupActive;
extern uint8_t bandPopupIdx;
extern void applyBandPopupSelection(uint8_t idx);
extern void BuildDisplay();
extern void SelectBand();
extern void ShowFreq(int mode);
bool pinLockActive = false;
char pinEntered[8] = "";
extern void BuildMenu();
extern uint8_t calMonth;
bool freqPadActive = false;
char freqEntered[12] = "";
void openFreqPad();
extern uint8_t doAutoMemory(uint16_t startfreq, uint16_t stopfreq, uint8_t startmem, uint8_t stopmem, bool rdsonly, uint8_t doublepi);
extern void drawPinTopButtons();
extern uint16_t memstartfreq;
extern uint16_t memstopfreq;
extern uint8_t memstartpos;
extern uint8_t memstoppos;
extern bool mempionly;
extern uint8_t memdoublepi;

extern bool fmListOpen;
extern uint8_t fmListPage;
extern int8_t bookSelIdx;
extern TEF6686 radio;
extern uint16_t userFmFreq[96];
extern byte hardwaremodel;
extern bool fmListFromMenu;
extern uint8_t getActiveFmPages();
extern uint8_t getTotalBookPages();
void handleRadarTouch(uint16_t x, uint16_t y);
void handleMorseTouch(uint16_t x, uint16_t y);
void drawPinKeyCursor();
int8_t pinKeyIdx = 0;
int8_t freqKeyIdx = 0;
void drawFreqPadCursor();
extern bool userFmClearMode;
extern void loadUserFmFreqs();
extern void saveUserFmFreq(uint8_t slot, uint16_t freq);
extern uint8_t sbEn[10][10];
extern uint8_t sbState;
extern uint8_t sbMsg;
extern void sbNewGame();
extern void sbBotTurn();
extern void DrawSeaBattlePage();
extern bool sbShipSunk(uint8_t grid[10][10], uint8_t r, uint8_t c);
extern bool sbAllSunk(uint8_t grid[10][10]);
extern void PlaySeaSound(uint8_t type);
struct StationPreset {

  uint16_t freq;
  const char* name;
};
extern void ShowTuneMode();
extern void ShowStepSize();
extern uint8_t tunemode;
extern uint8_t stepsize;

extern const StationPreset fmStations[104];
extern void DrawFmList();
void doTouchEvent(uint16_t x, uint16_t y) {
  if (screensaverset) { if (screensavertriggered) { WakeToSleep(false); return; } ScreensaverTimerRestart(); }
  if (seek) radio.setUnMute();
  seek = false;
  if (scandxmode) {
    ShowFreq(5);
    ShowFreq(0);
  } else {    // === 1. РАБОТА 6-СТРАНИЧНОЙ КНИГИ ЧАСТОТ ===    
  if (vfoDialActive) {
    extern bool vfoVolMode; extern int16_t emgVolVal;
    extern void toggleVfoVolMode(); extern void applyEmergencyVolume(); extern void drawVfoDial();
    if (x >= 108 && x <= 212 && y >= 70 && y <= 174) {
      int dxC = (int)x - 160, dyC = (int)y - 122;
      if (dxC * dxC + dyC * dyC <= 484) { touchrepeat = false; toggleVfoVolMode(); delay(180); return; }
      touchrepeat = true;
      static int16_t lastWx = -1, lastWy = -1; static uint32_t lastWheelMs = 0;
      if (millis() - lastWheelMs > 350) { lastWx = -1; lastWy = -1; }
      lastWheelMs = millis();
      if (lastWx >= 0) {
        int dx = (int)x - lastWx, dy = (int)y - lastWy;
        int delta = (y < 122) ? dx : -dx;
        if (abs(dy) > abs(dx)) delta = (x > 160) ? dy : -dy;
        if (abs(delta) >= 3) { stepVfoDial((delta > 0) ? 1 : -1); lastWx = x; lastWy = y; }
      } else { lastWx = x; lastWy = y; }
      return;
    }
    touchrepeat = false;
    if (x >= 22 && x <= 104 && y >= 74 && y <= 116) { stepVfoDial(-10); delay(110); return; }
    if (x >= 22 && x <= 104 && y >= 124 && y <= 166) { stepVfoDial(-1); delay(90); return; }
    if (x >= 216 && x <= 298 && y >= 74 && y <= 116) { stepVfoDial(10); delay(110); return; }
    if (x >= 216 && x <= 298 && y >= 124 && y <= 166) { stepVfoDial(1); delay(90); return; }
    if (y >= 180 && y <= 220) {
      if (x >= 22 && x <= 116) { vfoDialActive = false; vfoVolMode = false; openFreqPad(); return; }
      if (x >= 124 && x <= 216) {
        if (vfoVolMode) { emgVolVal = 75; applyEmergencyVolume(); drawVfoDial(); }
        else {
          stepsize++;
          if (band == BAND_SW || band < BAND_GAP) { if (stepsize > 4) stepsize = 0; } else { if (stepsize > 3) stepsize = 0; }
          EEPROM.writeByte(EE_BYTE_STEPSIZE, stepsize); EEPROM.commit();
          if (stepsize == 0) RoundStep(); drawVfoHeader();
        }
        return;
      }
      if (x >= 224 && x <= 298) { closeVfoDial(); return; }
    }
    return;
  }
  if (bandPopupActive) {
    for (uint8_t i = 0; i < 5; i++) {
      uint16_t bx = (i < 4) ? (12 + (i % 2) * 150) : 44;
      uint16_t by = (i < 4) ? (40 + (i / 2) * 64) : 170;
      uint16_t bw = (i < 4) ? 146 : 232;
      uint16_t bh = 56;
      if (x >= bx && x <= bx + bw && y >= by && y <= by + bh) {
        applyBandPopupSelection(i);
        return;
      }
    }
    return;
  }
  if (pinLockActive) {    
          if (x >= 4 && x <= 90 && y >= 12 && y <= 50) {
      pinLockActive = false; menu = false; menuopen = false; submenu = false; lastDrawnBand = 255; if (screensaverset) ScreensaverTimerReopen();
      tft.fillScreen(BackgroundColor);
            doAutoMemory(memstartfreq, memstopfreq, memstartpos, memstoppos, mempionly, memdoublepi);
      radio.setUnMute();
      tft.fillScreen(BackgroundColor);
      lastDrawnBand = 255;
          BuildDisplay();
      SelectBand();
      ShowFreq(0);
      return;
    }

    if (x >= 230 && x <= 316 && y >= 12 && y <= 50) {
      pinLockActive = false; menu = false; menuopen = false; submenu = false; lastDrawnBand = 255; if (screensaverset) ScreensaverTimerReopen();
      openFreqPad();
      return;
    }

      if (y >= 65 && y <= 175) {
        int col = (x - 20) / 72;
        int row = (y - 65) / 55;
        if (col >= 0 && col < 4 && row >= 0 && row < 2) {
          const char keys[] = "12345678";
          size_t pl = strlen(pinEntered); if (pl < 4) { pinEntered[pl] = keys[row * 4 + col]; pinEntered[pl + 1] = 0; }
        }
      } else if (y >= 180 && y <= 232) {
        if (x >= 20 && x <= 88 && strlen(pinEntered) < 4) { size_t pl = strlen(pinEntered); pinEntered[pl] = '9'; pinEntered[pl + 1] = 0; }
        else if (x >= 92 && x <= 160 && strlen(pinEntered) < 4) { size_t pl = strlen(pinEntered); pinEntered[pl] = '0'; pinEntered[pl + 1] = 0; }
        else if (x >= 164 && x <= 232) {
          pinLockActive = false; menu = false; menuopen = false; submenu = false; lastDrawnBand = 255; if (screensaverset) ScreensaverTimerReopen();
          tft.fillScreen(BackgroundColor);
          if (strcmp(pinEntered, "0000") == 0) {
            BuildMenu();
            menu = true;
            ScreensaverTimerSet(OFF);
          } else {
            lastDrawnBand = 255;
          BuildDisplay();
            SelectBand();
            ShowFreq(0);
          }
          return;
        } else if (x >= 236 && x <= 304) {
          pinLockActive = false; menu = false; menuopen = false; submenu = false; lastDrawnBand = 255; if (screensaverset) ScreensaverTimerReopen();
          tft.fillScreen(BackgroundColor);
          lastDrawnBand = 255;
          BuildDisplay();
          SelectBand();
          ShowFreq(0);
          return;
        }
      }
          tft.fillRect(96, 22, 128, 32, BackgroundColor);
      char mask[12];
      int pLen = (int)strlen(pinEntered);
      for (int i = 0; i < 4; i++) { mask[i * 2] = (i < pLen) ? '*' : '_'; mask[i * 2 + 1] = ' '; }
      mask[8] = 0;
            tft.setTextDatum(MC_DATUM);
      tft.setTextColor(ActiveColor, BackgroundColor);
      tft.drawString(mask, 160, 36, 4);
      tft.setTextDatum(TL_DATUM);
      return;
    }
      if (freqPadActive) {
    if (y >= 65 && y <= 175) {
      int col = (x - 20) / 72;
      int row = (y - 65) / 55;
      if (col >= 0 && col < 4 && row >= 0 && row < 2) {
        const char keys[] = "12345678";
        size_t fl = strlen(freqEntered); if (fl < 6) { freqEntered[fl] = keys[row * 4 + col]; freqEntered[fl + 1] = 0; }
      }
    } else if (y >= 180 && y <= 232) {
      if (x >= 12 && x <= 58 && strlen(freqEntered) < 6) { size_t fl = strlen(freqEntered); freqEntered[fl] = '9'; freqEntered[fl + 1] = 0; }
      else if (x >= 64 && x <= 110 && strlen(freqEntered) < 6) { size_t fl = strlen(freqEntered); freqEntered[fl] = '0'; freqEntered[fl + 1] = 0; }
      else if (x >= 116 && x <= 156 && strlen(freqEntered) < 6 && strchr(freqEntered, '.') == nullptr) { size_t fl = strlen(freqEntered); freqEntered[fl] = '.'; freqEntered[fl + 1] = 0; }
      else if (x >= 162 && x <= 204) freqEntered[0] = 0;
      else if (x >= 210 && x <= 262) {
        freqPadActive = false; menu = false; menuopen = false; submenu = false; lastDrawnBand = 255; UpdateFonts(0); if (screensaverset) ScreensaverTimerReopen();
        tft.fillScreen(BackgroundColor);
        if (freqEntered[0] != 0) {
          if (strchr(freqEntered, '.') != nullptr) {
            uint16_t fFM = (uint16_t)(atof(freqEntered) * 100.0 + 0.5);
            if (fFM >= 6500 && fFM <= 10800) {
              band = BAND_FM;
              frequency = fFM;
              BuildDisplay();
              SelectBand();
              frequency = fFM;
              radio.SetFreq(frequency);
              ShowFreq(0);
              return;
            }
          } else {
            uint32_t val = (uint32_t)atol(freqEntered);
            if (val >= 6500 && val <= 10800) {
              band = BAND_FM;
              frequency = val;
              BuildDisplay();
              SelectBand();
              frequency = val;
              radio.SetFreq(frequency);
              ShowFreq(0);
              return;
            } else if (val >= 144 && val < 520) {
              frequency_LW = val;
              frequency_AM = val;
              band = BAND_LW;
              BuildDisplay();
              SelectBand();
              radio.SetFreqAM(val);
              ShowFreq(0);
              return;
            } else if (val >= 520 && val <= 1710) {
              frequency_MW = val;
              frequency_AM = val;
              band = BAND_MW;
              BuildDisplay();
              SelectBand();
              radio.SetFreqAM(val);
              ShowFreq(0);
              return;
            } else if (val > 1710 && val <= 27000) {
              frequency_SW = val;
              frequency_AM = val;
              band = BAND_SW;
              BuildDisplay();
              SelectBand();
              radio.SetFreqAM(val);
              ShowFreq(0);
              return;
            }
          }
        }
        lastDrawnBand = 255;
          BuildDisplay();
        SelectBand();
        ShowFreq(0);
        return;
      } else if (x >= 268 && x <= 314) {
        freqPadActive = false; menu = false; menuopen = false; submenu = false; lastDrawnBand = 255; UpdateFonts(0); if (screensaverset) ScreensaverTimerReopen();
        tft.fillScreen(BackgroundColor);
        lastDrawnBand = 255;
          BuildDisplay();
        SelectBand();
        ShowFreq(0);
        return;
      }
    }
    tft.fillRect(60, 22, 200, 32, BackgroundColor);
    const char* disp = (freqEntered[0] != 0) ? freqEntered : "______";
    tft.setTextDatum(MC_DATUM);
    tft.setTextColor(ActiveColor, BackgroundColor);
    tft.drawString(disp, 160, 36, 4);
    tft.setTextDatum(TL_DATUM);
    return;
  }

      if (fmListOpen) {
        uint8_t totP = getTotalBookPages();
        uint8_t fmP = getActiveFmPages();
        uint8_t radarP = PAGE_MYFM_START + fmP;
        uint8_t morseP = PAGE_MYFM_START + 3 + fmP;
        uint8_t seaP = PAGE_MYFM_START + 4 + fmP;

        if (y >= 213 && y <= 240) {
      if (x >= 2 && x <= 100) {
        userFmClearMode = false;
        if (fromDavinci && fmListPage != PAGE_DAVINCI) { fromDavinci = false; fmListPage = PAGE_DAVINCI; bookSelIdx = -1; } else if (fmListPage == PAGE_DAVINCI && davinciSubPage == 1) { davinciSubPage = 0; bookSelIdx = -1; }
        else { davinciSubPage = 0; fmListPage = (fmListPage == 0) ? (totP - 1) : fmListPage - 1; }
        DrawFmList();
      } else if (x >= 220 && x <= 320) {
        userFmClearMode = false;
        if (fromDavinci && fmListPage != PAGE_DAVINCI) { fromDavinci = false; fmListPage = PAGE_DAVINCI; bookSelIdx = -1; } else if (fmListPage == PAGE_DAVINCI && davinciSubPage == 0) { davinciSubPage = 1; bookSelIdx = -1; }
        else { davinciSubPage = 0; fmListPage = (fmListPage + 1) % totP; }
        DrawFmList();
      } else if (x >= 105 && x <= 215) {
        userFmClearMode = false;
        fmListOpen = false;
        tft.fillScreen(BackgroundColor);
        if (fmListFromMenu) {
          fmListFromMenu = false;
          menu = true;
          menuopen = false;
          BuildMenu();
        } else {
          lastDrawnBand = 255;
          BuildDisplay();
          SelectBand();
          ShowFreq(0);
        }
      }
      return;
    }

        if (fmListPage == 0 || (fmListPage >= 10 && fmListPage < PAGE_DAVINCI) || fmListPage == (PAGE_MYFM_START + 1 + fmP) || fmListPage == (PAGE_MYFM_START + 2 + fmP)) return;

    if ((fmListPage == 1 || fmListPage == 4) && y <= 210) return;
    if (fmListPage == 2 && y >= 2 && y <= 208) {
      extern uint8_t lcdTestMode; extern void DrawLcdTestScreen(bool fullInit);
      lcdTestMode = (lcdTestMode + 1) % 7; DrawLcdTestScreen(true); delay(160); return;
    }
    if (fmListPage == 3 && y >= 2 && y <= 208) {
      extern int16_t plasmaTouchX, plasmaTouchY; extern uint32_t plasmaTouchMs;
      plasmaTouchX = (int16_t)x; plasmaTouchY = (int16_t)y; plasmaTouchMs = millis(); return;
    }
    if (fmListPage >= 5 && fmListPage <= 9 && y >= 22 && y <= 206) {
      uint8_t listIdx = fmListPage - 5;
      uint8_t row = (y - 22) / 23;
      if (row < 8) {
        uint8_t idx = 64 + listIdx * 8 + row;
        uint16_t f = fmStations[idx].freq;
        if (f > 0) {
          fmListOpen = false; fmListFromMenu = false; lastDrawnBand = 255; tft.fillScreen(BackgroundColor);
          if (f < 520) { band = BAND_LW; frequency_LW = f; }
          else if (f <= 1710) { band = BAND_MW; frequency_MW = f; }
          else { band = BAND_SW; frequency_SW = f; }
          frequency_AM = f; BuildDisplay(); SelectBand(); radio.SetFreqAM(f); ShowFreq(0);
        }
      }
      return;
    }
  if (fmListPage >= PAGE_MYFM_START && fmListPage < (PAGE_MYFM_START + fmP)) {
    if (y <= 21 && x >= 230) {
      userFmClearMode = !userFmClearMode;
      DrawFmList();
      return;
    }
    if (y >= 24 && y <= 208) {
      uint8_t col = (x - 4) / 105;
      uint8_t row = (y - 24) / 46;
      if (col < 3 && row < 4) {
        uint8_t slot = (fmListPage - PAGE_MYFM_START) * 12 + row * 3 + col;
        loadUserFmFreqs();
        if (userFmClearMode) {
          saveUserFmFreq(slot, 0);
          announceFmSlotCleared();
          userFmClearMode = false;
          DrawFmList();
        } else if (userFmFreq[slot] == 0) {
          if (band == BAND_FM) {
            saveUserFmFreq(slot, frequency);
          announceFmSlotSaved(frequency);
            DrawFmList();
          }
        } else {
          uint16_t chosenFm = userFmFreq[slot];
          fmListOpen = false;
          tft.fillScreen(BackgroundColor);
          band = BAND_FM;
          frequency = chosenFm;
          BuildDisplay();
          SelectBand();
          frequency = chosenFm;
          radio.SetFreq(frequency);
          ShowFreq(0);
        }
      }
    }
    return;
  }

        if (fmListPage == PAGE_DAVINCI) {
      if (y <= 20 && (x <= 75 || x >= 245) && !batPopupOpen && balunView == 0 && dxCalcView == 0 && batReserveMsg == 0) {
        davinciSubPage = (davinciSubPage == 0) ? 1 : 0;
        bookSelIdx = -1;
        DrawFmList();
        return;
      }
        extern void resetBatteryTestNow();
        if (batPopupOpen) {
          if (y >= 150 && y <= 195 && x >= 24 && x <= 165) {
            uint32_t holdT = millis();
            while (tft.getTouchRawZ() > 100 && (millis() - holdT < 1300)) delay(25);
            resetBatteryTestNow();
            if (millis() - holdT >= 1300) {
              extern uint32_t batPrevSec, batBestSec;
              batPrevSec = 0; batBestSec = 0;
              Preferences bp; bp.begin("abc_bat", false); bp.putUInt("prev", 0); bp.putUInt("best", 0); bp.end();
              radio.tone(600, -3, 180); delay(200); radio.tone(420, -3, 250); delay(260);
            }
          } else batPopupOpen = false;
          DrawFmList(); return;
        }
        if (dxCalcView > 0) { if (y >= 168 && y <= 205 && x >= 18 && x <= 158) dxCalcView = (dxCalcView == 1) ? 2 : 1; else dxCalcView = 0; DrawFmList(); return; }
        if (balunView > 0) { if (y >= 168 && y <= 205 && x >= 18 && x <= 158) balunView = (balunView == 1) ? 2 : 1; else balunView = 0; DrawFmList(); return; }
        if (batReserveMsg > 0) { batReserveMsg = 0; DrawFmList(); return; }
        if (y >= 24 && y <= 207) {
          uint8_t r = (y - 24) / 61; if (r > 2) r = 2;
          uint8_t c = (x >= 160) ? 1 : 0;
          uint8_t btnIdx = r * 2 + c;
          bookSelIdx = btnIdx;
          if (davinciSubPage == 0 && btnIdx == 0) batPopupOpen = true;
          else if (davinciSubPage == 0 && btnIdx == 1) balunView = 1;
          else if (davinciSubPage == 0 && btnIdx == 2) dxCalcView = 1;
          else if (davinciSubPage == 0 && btnIdx == 3) { fromDavinci = true; fmListPage = PAGE_MYFM_START + getActiveFmPages(); bookSelIdx = -1; }
          else if (davinciSubPage == 0 && btnIdx == 4) { fromDavinci = true; fmListPage = PAGE_MYFM_START + 4 + getActiveFmPages(); bookSelIdx = -1; }
          else if (davinciSubPage == 0 && btnIdx == 5) { fromDavinci = true; fmListPage = PAGE_MYFM_START; bookSelIdx = -1; }
          else if (davinciSubPage == 1 && btnIdx == 0) { fromDavinci = true; fmListPage = PAGE_MYFM_START + 3 + getActiveFmPages(); bookSelIdx = -1; }
          else if (davinciSubPage == 1 && btnIdx == 1) { fromDavinci = true; fmListPage = PAGE_CALENDAR; bookSelIdx = -1; }
          else if (davinciSubPage == 1 && btnIdx == 2) { fromDavinci = true; fmListPage = PAGE_MYFM_START + 1 + getActiveFmPages(); bookSelIdx = -1; }
          else if (davinciSubPage == 1 && btnIdx == 3) batReserveMsg = 100; else batReserveMsg = (davinciSubPage * 6) + btnIdx + 1;
          DrawFmList(); return;
        }
      }
      if (fmListPage == PAGE_CALENDAR) {
      if (y <= 28) {
        if (x < 100) {
          calMonth = (calMonth == 0) ? 23 : calMonth - 1;
          DrawFmList();
        } else if (x > 220) {
          calMonth = (calMonth + 1) % 24;
          DrawFmList();
        }
      }
      return;
    }
        if (fmListPage == radarP) { handleRadarTouch(x, y); return; }
    if (fmListPage == morseP) { handleMorseTouch(x, y); return; }
    if (fmListPage == seaP) {
      if (y <= 45 && x >= 262) {
        sbNewGame();
        PlaySeaSound(0);
        DrawFmList();
        return;
      }
      if (y <= 45 && x <= 58 && sbState == 0) {
        sbView = sbView ? 0 : 1;
        DrawFmList();
        return;
      }
      if (sbState != 0) {
        if (x >= 90 && x <= 230 && y >= 126 && y <= 166) {
          sbNewGame();
          PlaySeaSound(0);
          DrawFmList();
        }
        return;
      }
      if (sbView == 1 && x >= 60 && x < 260 && y >= 2 && y < 206) {
        uint8_t c = (x - 60) / 20;
        uint8_t r = (y < 6) ? 0 : ((y - 6) / 20);
        if (r < 10 && c < 10 && (sbEn[r][c] == 0 || sbEn[r][c] == 1)) {
          if (sbEn[r][c] == 1) {
            sbEn[r][c] = 3;
            bool sunk = sbShipSunk(sbEn, r, c);
            if (sbAllSunk(sbEn)) {
              sbState = 1;
              DrawFmList();
              PlaySeaSound(3);
            } else {
              sbMsg = sunk ? 2 : 1;
              DrawFmList();
              PlaySeaSound(sunk ? 2 : 1);
            }
          } else {
            sbEn[r][c] = 2;
            sbMsg = 3;
            sbView = 0;
            DrawFmList();
            delay(450);
            sbBotTurn();
            DrawSeaBattlePage();
            if (sbState == 2) {
              PlaySeaSound(4);
            } else {
              delay(1100);
              sbView = 1;
              DrawFmList();
            }
          }
        }
      }
      return;
    }
        }
// === 2Б. ОТКРЫТИЕ КНИГИ ЧАСТОТ ИЗ ДВ, СВ И КВ (КНОПКА NOR FLASH) ===
    if (band > BAND_GAP && !menu && !BWtune && x >= 2 && x <= 128 && y >= 155 && y <= 182) {
    fmListFromMenu = false;
    fmListOpen = true;
    DrawFmList();
    return;
  }

    // === 3. ЭКРАН КВ: МАЯКИ, ВЕЩАТЕЛЬНЫЕ УЧАСТКИ И КНОПКА 27135 ===
    if (band == BAND_SW && !menu && !BWtune && y >= 178 && y <= 240) {
        

      if (band == BAND_MW && y >= 220 && x >= 240) { fmListOpen = true; fmListPage = 7; bookSelIdx = 0; DrawFmList(); return; } if (band == BAND_SW && y >= 220 && x >= 260) { fmListOpen = true; fmListPage = 5; bookSelIdx = 0; DrawFmList(); return; }
      uint16_t targetFreq = 0;
      if (y >= 180 && y <= 197) {
        if (x >= 2 && x <= 118) targetFreq = 4996;
        else if (x >= 122 && x <= 319) targetFreq = 5900;
      } else if (y >= 200 && y <= 217) {
        if (x >= 2 && x <= 118) targetFreq = 9996;
        else if (x >= 122 && x <= 256) targetFreq = 9400;
        else if (x >= 260 && x <= 319) { fmListOpen = true; fmListPage = 9; bookSelIdx = 0; DrawFmList(); return; }
      } else if (y >= 220 && y <= 240) {
        if (x >= 2 && x <= 118) targetFreq = 14996;
        else if (x >= 122 && x <= 256) targetFreq = 15100;
      }
            if (targetFreq > 0) {
        frequency_SW = targetFreq;
        frequency_AM = targetFreq;
        radio.SetFreqAM(targetFreq);
        ShowFreq(0);
        BWset = 3;
        doBW();
        return;
      }
    }

    // === 4. ЭКРАНЫ ДВ И СВ: ПЕРЕКЛЮЧЕНИЕ ДИАПАЗОНА, MAN/AUTO/MEM И 24 КНОПКИ ===
    if ((band == BAND_LW || band == BAND_MW) && !menu && !BWtune) {
      if (x > 60 && x < 240 && y > 40 && y < 105) {
        advancedRDS = false;
        doBandToggle();
        return;
      } else if (x > 0 && x < 55 && y > 20 && y < 95) {
        doTuneMode();
        return;
      } else if (y >= 178 && y <= 240) {
        if (band == BAND_MW && y >= 220 && x >= 240) { fmListOpen = true; fmListPage = 7; bookSelIdx = 0; DrawFmList(); return; } if (band == BAND_SW && y >= 220 && x >= 260) { fmListOpen = true; fmListPage = 5; bookSelIdx = 0; DrawFmList(); return; }
      uint16_t targetFreq = 0;
        if (band == BAND_LW) { if (y >= 180 && y <= 197) { if (x >= 2 && x <= 78) targetFreq = 153; else if (x >= 81 && x <= 157) targetFreq = 225; else if (x >= 160 && x <= 236) targetFreq = 490; else if (x >= 240 && x <= 319) targetFreq = 518; } } else if (band == BAND_MW) {
          if (y >= 180 && y <= 197) {
            if (x >= 2 && x <= 78) targetFreq = 558;
            else if (x >= 81 && x <= 157) targetFreq = 630;
            else if (x >= 160 && x <= 236) targetFreq = 639;
            else if (x >= 240 && x <= 319) targetFreq = 756;
          } else if (y >= 200 && y <= 217) {
            if (x >= 2 && x <= 78) targetFreq = 774;
            else if (x >= 81 && x <= 157) targetFreq = 855;
            else if (x >= 160 && x <= 236) targetFreq = 909;
            else if (x >= 240 && x <= 319) targetFreq = 999;
          } else if (y >= 220 && y <= 240) {
            if (x >= 2 && x <= 78) targetFreq = 1152;
            else if (x >= 81 && x <= 157) targetFreq = 1188;
            else if (x >= 160 && x <= 236) targetFreq = 1458;
            
          }
        }

              if (targetFreq > 0) {
          if (band == BAND_LW) {
            frequency_LW = targetFreq;
          } else {
            frequency_MW = targetFreq;
          }
          frequency_AM = targetFreq;
          radio.SetFreqAM(targetFreq);
          ShowFreq(0);
          advancedRDS = false;
          BWset = 3;
          doBW();
          return;
        }
      }
    }

    if (menu) {
      if (x > 0 && x < 320 && y > 0 && y < 33) {
        ModeButtonPress();
        return;
      }
      if (menuopen) {                                                     // Menu navigation
        if (x > 18 && x < 78 && y > 150 && y < 190) KeyDown();            // ---------------
        if (x > 240 && x < 300 && y > 150 && y < 190) KeyUp();
        if ((x > 240 && x < 300 && y > 40 && y < 80) || (x > 130 && x < 190 && y > 150 && y < 190)) {
          touchrepeat = false;
          ButtonPress();
        }
        return;
      } else {
        if (x > 8 && x < 158) {
          if (y > 38 && y < 70) {
            if (items[menupage] > 0) {
              menuitem = 0;
              menuoption = ITEM1;
              DoMenu();
            }
          } else if (y > 78 && y < 110) {
            if (items[menupage] > 1) {
              menuitem = 1;
              menuoption = ITEM2;
              DoMenu();
            }
          } else if (y > 118 && y < 150) {
            if (items[menupage] > 2) {
              menuitem = 2;
              menuoption = ITEM3;
              DoMenu();
            }
          } else if (y > 158 && y < 190) {
            if (items[menupage] > 3) {
              menuitem = 3;
              menuoption = ITEM4;
              DoMenu();
            }
          } else if (y > 198 && y < 230) {
            if (items[menupage] > 4) {
              menuitem = 4;
              menuoption = ITEM5;
              DoMenu();
            }
          }
        } else if (x > 163 && x < 313) {
          if (y > 38 && y < 70) {
            if (items[menupage] > 5) {
              menuitem = 5;
              menuoption = ITEM6;
              DoMenu();
            }
          } else if (y > 78 && y < 110) {
            if (items[menupage] > 6) {
              menuitem = 6;
              menuoption = ITEM7;
              DoMenu();
            }
          } else if (y > 118 && y < 150) {
            if (items[menupage] > 7) {
              menuitem = 7;
              menuoption = ITEM8;
              DoMenu();
            }
          } else if (y > 158 && y < 190) {
            if (items[menupage] > 8) {
              menuitem = 8;
              menuoption = ITEM9;
              DoMenu();
            }
          } else if (y > 198 && y < 230) {
            if (items[menupage] > 9) {
              menuitem = 9;
              menuoption = ITEM10;
              DoMenu();
            }
          }
        }
        touchrepeat = true;
        return;
      }
    }

    if (!menu && !BWtune) {                                               // All pages except menu
      if (x > 30 && x < 65 && y > 0 && y < 30 && band < BAND_GAP) {       // ---------------------
        doStereoToggle();                                                 // Stereo toggle
        return;
      } else if (x > 155 && x < 250 && y > 0 && y < 30) {
        BuildBWSelector();                                                // Set bandwidth
        BWtune = true;
        return;
      }
    }

    if (BWtune) {                                                         // BW menu
      if (y > 35 && y < 65) {
        if (x > 7 && x < 77) BWtemp = 1;
        if (x > 87 && x < 157) BWtemp = 2;
        if (x > 167 && x < 237) BWtemp = 3;
        if (x > 247 && x < 317) BWtemp = 4;
      }
      if (band < BAND_GAP) {
        if (y > 75 && y < 105) {
          if (x > 7 && x < 77) BWtemp = 5;
          if (x > 87 && x < 157) BWtemp = 6;
          if (x > 167 && x < 237) BWtemp = 7;
          if (x > 247 && x < 317) BWtemp = 8;
        }

        if (y > 115 && y < 145) {
          if (x > 7 && x < 77) BWtemp = 9;
          if (x > 87 && x < 157) BWtemp = 10;
          if (x > 167 && x < 237) BWtemp = 11;
          if (x > 247 && x < 317) BWtemp = 12;
        }

        if (y > 155 && y < 185) {
          if (x > 7 && x < 77) BWtemp = 13;
          if (x > 87 && x < 157) BWtemp = 14;
          if (x > 167 && x < 237) BWtemp = 15;
          if (x > 247 && x < 317) BWtemp = 16;
        }

        if (y > 195 && y < 225) {
          if (x > 7 && x < 77) BWtemp = 0;
          if (x > 87 && x < 157) iMSset = !iMSset;
          if (x > 167 && x < 237) EQset = !EQset;
          if (x > 87 && x < 237) {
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
          }
        }
      }

      if (y > 195 && y < 225 && x > 247 && x < 317) {
        leave = true;
        bwtouchtune = true;
        BWset = BWtemp;
        doBW();
        BWtune = false;
        bwtouchtune = false;
        if (advancedRDS) {
          BuildAdvancedRDS();
        } else if (afscreen) {
          BuildAFScreen();
        } else {
          BuildDisplay();
          SelectBand();
        }
      } else {
        bwtouchtune = true;
        BWset = BWtemp;
        showBWSelector();
        doBW();
        bwtouchtune = false;
      }
      return;
    }

    // Открытие программного валкодера по тапу на цифры уровня сигнала dBuV (X=215..318, Y=98..144)
    if (!BWtune && !menu && !advancedRDS && !seek && !afscreen && x >= 215 && x <= 318 && y >= 98 && y <= 144) {
      openVfoDial();
      return;
    }

    if (!BWtune && !menu && !advancedRDS && !seek && !afscreen) {         // Normal radio mode
      if (x >= 192 && x <= 300 && y >= 215 && y <= 240 && band < BAND_GAP) {
        fmListFromMenu = false;
        fmListOpen = true;
        DrawFmList();
        return;
      } else if (x > 0 && x < 320 && y > 180 && y < 240 && band < BAND_GAP) {
        leave = true;
        BuildAdvancedRDS();
        return;
      } else if (x > 60 && x < 240 && y > 40 && y < 100) {
        doBandToggle();                                                   // Toggle bands
        return;
      } else if (x > 0 && x < 30 && y > 25 && y < 90) {
        doTuneMode();                                                     // Toggle tune mode
        return;
      } else if (x > 250 && x < 320 && y > 50 && y < 80) {
        toggleiMSEQ();                                                    // Toggle iMQ/EQ
      }
    }

    if (!BWtune && !menu && advancedRDS && !seek && !afscreen) {          // Advanced RDS mode
      if (x > 0 && x < 320 && y > 120 && y < 170) {                       // -----------------
        leave = true;
        BuildDisplay();
        SelectBand();
        ScreensaverTimerReopen();                                         // Switch to normal radio view
        return;
      } else if (x > 0 && x < 320 && y > 180 && y < 240) {
        BuildAFScreen();
        return;
      }
    }

    if (!BWtune && !menu && !advancedRDS && !seek && afscreen) {
      if (x > 0 && x < 320 && y > 100 && y < 170) {
        if (afpagenr == 1) afpagenr = 2; else if (afpagenr == 2 && afpage) afpagenr = 3; else afpagenr = 1;
        BuildAFScreen();
        return;
      }
      if (x > 0 && x < 320 && y > 180 && y < 240) {
        leave = true;
        BuildAdvancedRDS();
        return;
      }
    }
  }
}
void openPinScreen() {
  pinLockActive = true;
  pinEntered[0] = 0;
  tft.fillScreen(BackgroundColor);
  tft.setTextDatum(MC_DATUM);
  tft.setTextColor(PrimaryColor, BackgroundColor);
  tft.drawString("ENTER PIN", 160, 12, 2);
  tft.setTextColor(ActiveColor, BackgroundColor);
  tft.drawString("_ _ _ _", 160, 36, 4);  
  drawPinTopButtons();

  const char* labels[] = {"1", "2", "3", "4", "5", "6", "7", "8", "9", "0", "OK", "EXIT"};
  for (int r = 0; r < 3; r++) {
    for (int c = 0; c < 4; c++) {
      int bx = 20 + c * 72;
      int by = 65 + r * 56;
      uint16_t col = (r == 2 && c >= 2) ? PrimaryColor : ActiveColor;
      tft.drawRoundRect(bx, by, 66, 48, 6, col);
      tft.setTextColor(col, BackgroundColor);
      tft.drawString(labels[r * 4 + c], bx + 33, by + 24, 2);
    }
  }
  if (hardwaremodel != PORTABLE_TOUCH_ILI9341) { pinKeyIdx = 0; drawPinKeyCursor(); }
  tft.setTextDatum(TL_DATUM);
}
void openFreqPad() {
  freqPadActive = true;
  freqEntered[0] = 0;
  tft.fillScreen(BackgroundColor);
  tft.setTextDatum(MC_DATUM);
  tft.setTextColor(PrimaryColor, BackgroundColor);
  tft.drawString("ENTER FREQ (MHz / kHz)", 160, 12, 2);
  tft.setTextColor(ActiveColor, BackgroundColor);
  tft.drawString("______", 160, 36, 4);
  const char* topKeys[] = {"1", "2", "3", "4", "5", "6", "7", "8"};
  for (int r = 0; r < 2; r++) {
    for (int c = 0; c < 4; c++) {
      int bx = 20 + c * 72;
      int by = 65 + r * 55;
      tft.drawRoundRect(bx, by, 66, 48, 6, ActiveColor);
      tft.setTextColor(ActiveColor, BackgroundColor);
      tft.drawString(topKeys[r * 4 + c], bx + 33, by + 24, 2);
    }
  }
  const char* botLabels[] = {"9", "0", ".", "CLR", "OK", "EXIT"};
  const int botX[] = {12, 64, 116, 162, 210, 268};
  const int botW[] = {46, 46, 40, 42, 52, 46};
  for (int i = 0; i < 6; i++) {
    uint16_t col = (i >= 3) ? PrimaryColor : ActiveColor;
    tft.drawRoundRect(botX[i], 180, botW[i], 48, 6, col);
    tft.setTextColor(col, BackgroundColor);
    tft.drawString(botLabels[i], botX[i] + botW[i] / 2, 204, 2);
  }
  if (hardwaremodel != PORTABLE_TOUCH_ILI9341) { freqKeyIdx = 0; drawFreqPadCursor(); }
  tft.setTextDatum(TL_DATUM);
}

extern uint8_t radarLevel[83];
extern uint8_t radarCursor;
extern bool radarScanned;
extern void PlayMorseChar(char c);

void handleRadarTouch(uint16_t x, uint16_t y) {
  if (x >= 236 && y <= 24) {
    radarScanned = false;
    DrawFmList();
    return;
  }
  if (x >= 2 && x <= 318 && y >= 21 && y <= 185) {
    int rawIdx = ((int)x - 5) * 4 / 15; uint8_t idx = (rawIdx < 0) ? 0 : ((rawIdx > 82) ? 82 : (uint8_t)rawIdx);
    if (idx > 82) idx = 82;
    radarCursor = idx;
    uint16_t f = 8750 + idx * 25;
    fmListOpen = false;
    fmListFromMenu = false;
    tft.fillScreen(BackgroundColor);
    band = BAND_FM;
    frequency = f;
    BuildDisplay();
    SelectBand();
    frequency = f;
    radio.SetFreq(frequency);
    ShowFreq(0);
  }
}

void handleMorseTouch(uint16_t x, uint16_t y) {
  if (y < 22 || y > 202) return;
  uint8_t col = x / 80;
  uint8_t row = (y - 22) / 20;
  if (col > 3 || row > 8) return;
  const char chars[4][9] = {
    {'A','B','C','D','E','F','G','H','I'},
    {'J','K','L','M','N','O','P','Q','R'},
    {'S','T','U','V','W','X','Y','Z','0'},
    {'1','2','3','4','5','6','7','8','9'}
  };
  char c = chars[col][row];
  tft.drawRect(col * 80 + 2, 21 + row * 20, 75, 19, ActiveColor);
  PlayMorseChar(c);
  delay(100);
  tft.drawRect(col * 80 + 2, 21 + row * 20, 75, 19, BackgroundColor);
}

void drawPinKeyCursor() {
  tft.drawRoundRect(4, 12, 86, 38, 6, (pinKeyIdx == 0) ? TFT_RED : PrimaryColor);
  tft.drawRoundRect(230, 12, 86, 38, 6, (pinKeyIdx == 1) ? TFT_RED : PrimaryColor);
  for (int i = 0; i < 12; i++) {
    int r = i / 4;
    int c = i % 4;
    int bx = 20 + c * 72;
    int by = 65 + r * 56;
    uint16_t baseCol = (r == 2 && c >= 2) ? PrimaryColor : ActiveColor;
    tft.drawRoundRect(bx, by, 66, 48, 6, ((i + 2) == pinKeyIdx) ? TFT_RED : baseCol);
  }
}

void handlePinEncoder(int dir, bool pressBtn, bool backBtn, bool exitBtn) {
  if (!pinLockActive) return;
  if (dir != 0) {
    pinKeyIdx = (pinKeyIdx + dir + 14) % 14;
    drawPinKeyCursor();
  }
  if (backBtn) {
    size_t pl = strlen(pinEntered); if (pl > 0) pinEntered[pl - 1] = 0;
  }
  if (exitBtn) {
    pinLockActive = false; menu = false; menuopen = false; submenu = false; lastDrawnBand = 255; if (screensaverset) ScreensaverTimerReopen();
    tft.fillScreen(BackgroundColor);
    lastDrawnBand = 255;
    BuildDisplay();
    SelectBand();
    ShowFreq(0);
    return;
  }
  if (pressBtn) {
    if (pinKeyIdx == 0) {
      pinLockActive = false; menu = false; menuopen = false; submenu = false; lastDrawnBand = 255; if (screensaverset) ScreensaverTimerReopen();
      tft.fillScreen(BackgroundColor);
      doAutoMemory(memstartfreq, memstopfreq, memstartpos, memstoppos, mempionly, memdoublepi);
      radio.setUnMute();
      tft.fillScreen(BackgroundColor);
      lastDrawnBand = 255;
      BuildDisplay();
      SelectBand();
      ShowFreq(0);
      return;
    } else if (pinKeyIdx == 1) {
      pinLockActive = false; menu = false; menuopen = false; submenu = false; lastDrawnBand = 255; if (screensaverset) ScreensaverTimerReopen();
      openFreqPad();
      return;
    }
    int k = pinKeyIdx - 2;
    const char keys[] = "1234567890";
    if (k < 10) {
      size_t pl = strlen(pinEntered); if (pl < 4) { pinEntered[pl] = keys[k]; pinEntered[pl + 1] = 0; }
    } else if (k == 10) {
      pinLockActive = false; menu = false; menuopen = false; submenu = false; lastDrawnBand = 255; if (screensaverset) ScreensaverTimerReopen();
      tft.fillScreen(BackgroundColor);
      if (strcmp(pinEntered, "0000") == 0) {
        BuildMenu();
        menu = true;
        ScreensaverTimerSet(OFF);
      } else {
        lastDrawnBand = 255;
        BuildDisplay();
        SelectBand();
        ShowFreq(0);
      }
      return;
    } else if (k == 11) {
      pinLockActive = false; menu = false; menuopen = false; submenu = false; lastDrawnBand = 255; if (screensaverset) ScreensaverTimerReopen();
      tft.fillScreen(BackgroundColor);
      lastDrawnBand = 255;
      BuildDisplay();
      SelectBand();
      ShowFreq(0);
      return;
    }
  }
  if (dir != 0 || pressBtn || backBtn) {
    tft.fillRect(96, 22, 128, 32, BackgroundColor);
    char mask[12];
      int pLen = (int)strlen(pinEntered);
      for (int i = 0; i < 4; i++) { mask[i * 2] = (i < pLen) ? '*' : '_'; mask[i * 2 + 1] = ' '; }
      mask[8] = 0;
    tft.setTextDatum(MC_DATUM);
    tft.setTextColor(ActiveColor, BackgroundColor);
    tft.drawString(mask, 160, 36, 4);
    tft.setTextDatum(TL_DATUM);
  }
}

void drawFreqPadCursor() {
  for (int i = 0; i < 8; i++) {
    int r = i / 4, c = i % 4;
    tft.drawRoundRect(20 + c * 72, 65 + r * 55, 66, 48, 6, (i == freqKeyIdx) ? TFT_RED : ActiveColor);
  }
  const int botX[] = {12, 64, 116, 162, 210, 268};
  const int botW[] = {46, 46, 40, 42, 52, 46};
  for (int i = 0; i < 6; i++) {
    uint16_t col = (i >= 3) ? PrimaryColor : ActiveColor;
    tft.drawRoundRect(botX[i], 180, botW[i], 48, 6, ((i + 8) == freqKeyIdx) ? TFT_RED : col);
  }
}

void handleFreqPadEncoder(int dir, bool pressBtn, bool backBtn, bool exitBtn) {
  if (!freqPadActive) return;
  if (dir != 0) {
    freqKeyIdx = (freqKeyIdx + dir + 14) % 14;
    drawFreqPadCursor();
  }
  if (backBtn) {
    size_t fl = strlen(freqEntered); if (fl > 0) freqEntered[fl - 1] = 0;
  }
  if (exitBtn) {
    freqPadActive = false; menu = false; menuopen = false; submenu = false; lastDrawnBand = 255; UpdateFonts(0); if (screensaverset) ScreensaverTimerReopen();
    tft.fillScreen(BackgroundColor);
    lastDrawnBand = 255;
    BuildDisplay();
    SelectBand();
    ShowFreq(0);
    return;
  }
  if (pressBtn) {
    const char keys[] = "1234567890.";
    if (freqKeyIdx < 10) {
      size_t fl = strlen(freqEntered); if (fl < 6) { freqEntered[fl] = keys[freqKeyIdx]; freqEntered[fl + 1] = 0; }
    } else if (freqKeyIdx == 10) {
      if (strlen(freqEntered) < 6 && strchr(freqEntered, '.') == nullptr) { size_t fl = strlen(freqEntered); freqEntered[fl] = '.'; freqEntered[fl + 1] = 0; }
    } else if (freqKeyIdx == 11) {
      freqEntered[0] = 0;
    } else if (freqKeyIdx == 12) {
      doTouchEvent(230, 200);
      return;
    } else if (freqKeyIdx == 13) {
      doTouchEvent(290, 200);
      return;
    }
  }
  if (dir != 0 || pressBtn || backBtn) {
    tft.fillRect(60, 22, 200, 32, BackgroundColor);
    const char* disp = (freqEntered[0] != 0) ? freqEntered : "______";
    tft.setTextDatum(MC_DATUM);
    tft.setTextColor(ActiveColor, BackgroundColor);
    tft.drawString(disp, 160, 36, 4);
    tft.setTextDatum(TL_DATUM);
  }
}