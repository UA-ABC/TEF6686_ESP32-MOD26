extern const char* tr3(const char* ua, const char* nl, const char* en);
#pragma once
extern unsigned int frequency;
extern unsigned int frequency_AM;

uint8_t dxCalcView = 0; // 0 = закрито, 1 = живий калькулятор антен, 2 = проходження та SINPO

void DrawMiniWaveIcon(int16_t cx, int16_t cy) {
  tft.drawFastHLine(cx - 14, cy, 28, 0x9B20);
  for (int x = -12; x < 12; x++) {
    int y1 = cy - (int)(sin(x * 0.26f) * 7.0f);
    int y2 = cy - (int)(sin((x + 1) * 0.26f) * 7.0f);
    tft.drawLine(cx + x, y1, cx + x + 1, y2, 0x07E0);
  }
}

void DrawDxCalcOverlay() {
  const uint16_t BG = 0x1880, GOLD = 0xFEA0, BRONZE = 0x9B20, CREAM = 0xFFDF;
  tft.fillScreen(BackgroundColor);
  tft.fillRoundRect(4, 4, 312, 204, 7, BG);
  tft.drawRoundRect(4, 4, 312, 204, 7, GOLD);
  tft.drawRoundRect(6, 6, 308, 200, 5, BRONZE);

  if (dxCalcView == 1) {
    float fMhz = (band < BAND_GAP) ? (frequency / 100.0f) : (frequency_AM / 1000.0f);
    if (fMhz < 0.1f) fMhz = 100.0f;
    float lam = 299.792f / fMhz;
    float dipHalf = lam * 0.475f;
    float dipArm  = dipHalf * 0.5f;
    float whipQtr = lam * 0.238f;
    float cabRG58 = lam * 0.5f * 0.66f;
    float cabRG6  = lam * 0.5f * 0.82f;

    char buf[54];
    tftPrint(0, tr3("ЖИВИЙ РОЗРАХУНОК АНТЕНИ ТА КАБЕЛЮ", "LIVE ANTENNE- & KABELCALCULATOR", "LIVE ANTENNA & COAX CALCULATOR"), 160, 12, GOLD, BG, 16);
    if (band < BAND_GAP) sprintf(buf, tr3("Поточна частота: %.2f MHz (FM)", "Huidige freq: %.2f MHz (FM)", "Current freq: %.2f MHz (FM)"), fMhz);
    else sprintf(buf, tr3("Поточна частота: %.3f MHz (АМ/КВ)", "Huidige freq: %.3f MHz (AM/KG)", "Current freq: %.3f MHz (AM/SW)"), fMhz);
    tftPrint(0, buf, 160, 44, 0x07FF, BG, 16);
    tft.drawFastHLine(14, 60, 292, BRONZE);

    sprintf(buf, tr3("1. Повна хвиля (L): %.2f м (%.0f см)", "1. Volle golf (L): %.2f m (%.0f cm)", "1. Full wave (L): %.2f m (%.0f cm)"), lam, lam * 100.0f);
    tftPrint(-1, buf, 14, 65, CREAM, BG, 16);
    sprintf(buf, tr3("2. Диполь 1/2 L: %.2f м (%.1f см)", "2. Dipool 1/2 L: %.2f m (%.1f cm)", "2. Dipole 1/2 L: %.2f m (%.1f cm)"), dipHalf, dipHalf * 100.0f);
    tftPrint(-1, buf, 14, 83, 0x07E0, BG, 16);
    sprintf(buf, tr3("   Кожне плече диполя: %.1f см", "   Elke dipoolhelft: %.1f cm", "   Each dipole leg: %.1f cm"), dipArm * 100.0f);
    tftPrint(-1, buf, 14, 100, GOLD, BG, 16);
    sprintf(buf, tr3("3. Штир 1/4 L (верт.): %.1f см", "3. Spriet 1/4 L (vert.): %.1f cm", "3. Whip 1/4 L (vert.): %.1f cm"), whipQtr * 100.0f);
    tftPrint(-1, buf, 14, 118, CREAM, BG, 16);
    sprintf(buf, tr3("4. Повторювач RG-58 (0.66): %.2f м", "4. Repeater RG-58 (0.66): %.2f m", "4. Half-wave RG-58 (0.66): %.2f m"), cabRG58);
    tftPrint(-1, buf, 14, 136, 0x07FF, BG, 16);
    sprintf(buf, tr3("5. Повторювач RG-6  (0.82): %.2f м", "5. Repeater RG-6  (0.82): %.2f m", "5. Half-wave RG-6  (0.82): %.2f m"), cabRG6);
    tftPrint(-1, buf, 14, 152, 0x07FF, BG, 16);

    tft.fillRoundRect(22, 171, 134, 30, 5, 0x0261); tft.drawRoundRect(22, 171, 134, 30, 5, GOLD);
    tftPrint(0, tr3("SINPO / ХВИЛІ", "SINPO / GOLVEN", "SINPO / WAVES"), 89, 178, CREAM, 0x0261, 16);
  } else {
    tftPrint(0, tr3("ПРОХОДЖЕННЯ ХВИЛЬ ТА ШКАЛА SINPO", "GOLFVOORTPLANTING & SINPO-SCHAAL", "PROPAGATION & SINPO SCALE"), 160, 12, GOLD, BG, 16);
    tftPrint(-1, tr3("ТРОПО (FM 150-600 км): ранок/вечір.", "TROPO (FM 150-600 km): ochtend/avond.", "TROPO (FM 150-600 km): morning/evening."), 14, 42, 0x07FF, BG, 16);
    tftPrint(-1, tr3("SPORADIC-E (800-2200 км): літо, вдень.", "SPORADIC-E (800-2200 km): zomer, overdag.", "SPORADIC-E (800-2200 km): summer, daytime."), 14, 56, 0x07E0, BG, 16);
    tftPrint(-1, tr3("F2 КВ (весь світ): 13-19m день, 41-80m ніч.", "F2 KG (wereldwijd): 13-19m dag, 41-80m nacht.", "F2 SW (worldwide): 13-19m day, 41-80m night."), 14, 70, CREAM, BG, 16);
    tft.drawFastHLine(14, 85, 292, BRONZE);
    tftPrint(-1, tr3("Оцінка прийому SINPO (від 5 до 1):", "SINPO ontvangstrapport (5 tot 1):", "SINPO reception report (5 down to 1):"), 14, 89, GOLD, BG, 16);
    tftPrint(-1, tr3(" S - Сигнал (5-гучно, 1-ледь чути)", " S - Signaal (5-sterk, 1-zwak)", " S - Signal (5-loud, 1-barely heard)"), 14, 103, CREAM, BG, 16);
    tftPrint(-1, tr3(" I - Завади сусідів | N - Шум ефіру", " I - Storing zenders | N - Ruis", " I - Interference | N - Band noise"), 14, 117, CREAM, BG, 16);
    tftPrint(-1, tr3(" P - Завмирання (федінг) сигналу", " P - Fading (signaalschommeling)", " P - Propagation fading"), 14, 131, CREAM, BG, 16);
    tftPrint(-1, tr3("  O - Загальна оцінка (55555 = ідеал)", "  O - Totaaloordeel (55555 - ideaal)", "  O - Overall merit (55555 - perfect)"), 14, 146, 0x07E0, BG, 16);

    tft.fillRoundRect(22, 171, 134, 30, 5, 0x0261); tft.drawRoundRect(22, 171, 134, 30, 5, GOLD);
    tftPrint(0, tr3("КАЛЬКУЛЯТОР", "CALCULATOR", "CALCULATOR"), 89, 178, CREAM, 0x0261, 16);
  }

  tft.fillRoundRect(166, 171, 132, 30, 5, 0x6000); tft.drawRoundRect(166, 171, 132, 30, 5, GOLD);
  tftPrint(0, tr3("ЗАКРИТИ", "SLUITEN", "CLOSE"), 232, 178, CREAM, 0x6000, 16);
}