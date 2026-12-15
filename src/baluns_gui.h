extern const char* tr3(const char* ua, const char* nl, const char* en);
#pragma once

uint8_t balunView = 0;

void DrawMiniToroidIcon(int16_t cx, int16_t cy) {
  tft.drawCircle(cx, cy, 9, 0xCE59);
  tft.drawCircle(cx, cy, 8, 0x9B20);
  tft.drawCircle(cx, cy, 4, 0xCE59);
  tft.drawLine(cx - 8, cy - 3, cx - 4, cy - 2, TFT_RED);
  tft.drawLine(cx - 7, cy + 3, cx - 4, cy + 2, 0x07FF);
  tft.drawLine(cx + 8, cy - 3, cx + 4, cy - 2, TFT_RED);
  tft.drawLine(cx + 7, cy + 3, cx + 4, cy + 2, 0x07E0);
}

void DrawBalunOverlay() {
  const uint16_t BG = 0x1880, GOLD = 0xFEA0, BRONZE = 0x9B20, CREAM = 0xFFDF;
  tft.fillScreen(BackgroundColor);
  tft.fillRoundRect(4, 4, 312, 204, 7, BG);
  tft.drawRoundRect(4, 4, 312, 204, 7, GOLD);
  tft.drawRoundRect(6, 6, 308, 200, 5, BRONZE);

  if (balunView == 1) {
    tftPrint(0, tr3("СХЕМА БАЛУНІВ: 1:1 (FM) ТА 1:9 (КВ)", "BALUN-SCHEMA: 1:1 (FM) & 1:9 (KG)", "BALUN WIRING: 1:1 (FM) & 1:9 (SW)"), 160, 12, GOLD, BG, 16);
    tft.drawFastVLine(160, 44, 126, BRONZE);

    int c1x = 83, c1y = 96;
    tftPrint(0, "1:1 FM (87.5-108)", c1x, 45, 0x07FF, BG, 16);
    tftPrint(0, tr3("73см     73см", "73cm     73cm", "73cm     73cm"), c1x, 60, CREAM, BG, 16);
    for (int r = 13; r <= 21; r++) tft.drawCircle(c1x, c1y, r, 0x4208);
    tft.drawCircle(c1x, c1y, 22, 0xCE59);
    tft.drawCircle(c1x, c1y, 12, 0xCE59);
    tft.drawFastVLine(c1x - 16, 75, 16, TFT_RED);
    tft.drawFastVLine(c1x + 16, 75, 16, 0x07FF);
    for (int a = -60; a <= 60; a += 30) {
      float rad = a * 0.01745f;
      tft.drawLine(c1x - cos(rad)*12, c1y + sin(rad)*12, c1x - cos(rad)*22, c1y + sin(rad)*22, TFT_RED);
      tft.drawLine(c1x + cos(rad)*12, c1y + sin(rad)*12, c1x + cos(rad)*22, c1y + sin(rad)*22, 0x07FF);
    }
    tft.drawFastVLine(c1x - 14, 112, 22, TFT_RED);
    tft.drawFastVLine(c1x + 14, 112, 22, 0x07FF);
    tftPrint(0, tr3("Жила   Екран", "Kern   Mantel", "Core   Shield"), c1x, 136, CREAM, BG, 16);
    tftPrint(0, tr3("Кабель 50-75 Ом", "Kabel 50-75 Ohm", "Coax 50-75 Ohm"), c1x, 152, GOLD, BG, 16);

    int c2x = 237, c2y = 96;
    tftPrint(0, tr3("1:9 КВ/СВ (UnUn)", "1:9 KG/MG (UnUn)", "1:9 SW/MW (UnUn)"), c2x, 45, 0x07E0, BG, 16);
    tftPrint(0, tr3("Промінь 10-30 м", "Draad 10-30 m", "Wire 10-30 m"), c2x, 60, CREAM, BG, 16);
    for (int r = 13; r <= 21; r++) tft.drawCircle(c2x, c2y, r, 0x4208);
    tft.drawCircle(c2x, c2y, 22, 0xCE59);
    tft.drawCircle(c2x, c2y, 12, 0xCE59);
    tft.drawFastVLine(c2x, 74, 12, 0x07E0);
    uint16_t cols[3] = {TFT_RED, 0x07FF, 0x07E0};
    for (int k = 0; k < 9; k++) {
      float rad = (-130 + k * 32) * 0.01745f;
      tft.drawLine(c2x + cos(rad)*12, c2y + sin(rad)*12, c2x + cos(rad)*22, c2y + sin(rad)*22, cols[k % 3]);
    }
    tft.drawFastVLine(c2x - 16, 114, 20, TFT_RED);
    tft.drawFastVLine(c2x, 118, 16, 0x07FF);
    tft.drawFastVLine(c2x + 16, 114, 20, 0x07E0);
    tft.fillCircle(c2x, 124, 2, GOLD);
    tft.fillCircle(c2x + 16, 124, 2, GOLD);
    tftPrint(0, tr3("Земля Жила Спайка", "Massa Kern Las", "GND   Core  Splice"), c2x, 136, CREAM, BG, 16);
    tftPrint(0, tr3("9 вит. у 3 дроти", "9 wikk. 3 draden", "9 turns trifilar"), c2x, 152, GOLD, BG, 16);

    tft.fillRoundRect(22, 171, 134, 30, 5, 0x0261); tft.drawRoundRect(22, 171, 134, 30, 5, GOLD);
    tftPrint(0, tr3("ІНСТРУКЦІЯ", "INSTRUCTIE", "GUIDE"), 89, 178, CREAM, 0x0261, 16);
  } else {
    tftPrint(0, tr3("ЯК НАМОТАТИ БАЛУНИ 1:1 ТА 1:9", "HOE BALUNS 1:1 & 1:9 WIKKELEN", "HOW TO WIND 1:1 & 1:9 BALUNS"), 160, 12, GOLD, BG, 16);
    tftPrint(-1, tr3("1. БАЛУН 1:1 (FM диполь 73+73 см):", "1. BALUN 1:1 (FM dipool 73+73 cm):", "1. BALUN 1:1 (FM dipole 73+73 cm):"), 14, 43, 0x07FF, BG, 16);
    tftPrint(-1, tr3(" Кільце ВЧ (30ВЧ-50ВЧ / FT50-43).", " HF-ringkern (30VCh / FT50-43).", " HF ferrite toroid (FT50-43)."), 14, 58, CREAM, BG, 16);
    tftPrint(-1, tr3("  6 вит. у 2 скруч. дроти (0.6 мм).", "  6 wikk. met 2 gedraaide draden.", "  6 turns bifilar wire (0.6 mm)."), 14, 73, CREAM, BG, 16);
    tftPrint(-1, tr3("2. БАЛУН 1:9 (КВ/СВ промінь 10-30м):", "2. BALUN 1:9 (KG/MG draad 10-30m):", "2. BALUN 1:9 (SW/MW wire 10-30m):"), 14, 91, 0x07E0, BG, 16);
    tftPrint(-1, tr3(" Кільце 400НН-1000НН / FT140-43.", " Ringkern 400-1000 / FT140-43.", " Ferrite toroid 400-1000 / FT140-43."), 14, 106, CREAM, BG, 16);
    tftPrint(-1, tr3("  9 вит. у 3 дроти (Кр+Син+Зел).", "  9 wikk. 3 draden (R+B+G).", "  9 turns 3 wires (Red+Blu+Grn)."), 14, 121, CREAM, BG, 16);
    tftPrint(-1, tr3(" Спайка: К1+П2->Жила, К2+П3 разом,", " Las: E1+B2->Kern, E2+B3 samen,", " Splice: E1+S2->Core, E2+S3 tied,"), 14, 136, GOLD, BG, 16);
    tftPrint(-1, tr3(" П1->Екран+Земля, К3->Промінь.", " B1->Mantel+Massa, E3->Draad.", " S1->Shield+GND, E3->Wire."), 14, 151, GOLD, BG, 16);

    tft.fillRoundRect(22, 171, 134, 30, 5, 0x0261); tft.drawRoundRect(22, 171, 134, 30, 5, GOLD);
    tftPrint(0, tr3("СХЕМА КІЛЕЦЬ", "RING-SCHEMA", "TOROID DIAGRAM"), 89, 178, CREAM, 0x0261, 16);
  }

  tft.fillRoundRect(166, 171, 132, 30, 5, 0x6000); tft.drawRoundRect(166, 171, 132, 30, 5, GOLD);
  tftPrint(0, tr3("ЗАКРИТИ", "SLUITEN", "CLOSE"), 232, 178, CREAM, 0x6000, 16);
}