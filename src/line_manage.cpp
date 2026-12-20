// =====================================================================
//  חיישן קו לרובוט כדורגל - 32 חיישני ALS-PT19-315C על 2x LTC2497 (I2C)
//  מחשב: האם יש קו, לאיזה כיוון הוא, ומה המרחק (חתום) ממרכז הרובוט אליו.
//  ב-Arduino IDE: לשנות את הסיומת ל-.ino
// =====================================================================
#include <Arduino.h>
#include <Wire.h>
#include <math.h>
#include"line_manage.h"

// Teensy 4.x: פין 16 = SCL1, פין 17 = SDA1  -> Wire1
// בלוח אחר (ESP32 וכו') החליפי ל-Wire ובצעי Wire.begin(SDA, SCL)
#define I2C_BUS Wire1

// כתובות I2C של שני השבבים (נקבעות לפי חיבור CA0/CA1 - בדקי ב-datasheet)
static const uint8_t ADC_ADDR[2] = {0x14, 0x16};

static const int   N              = 32;                  // מספר חיישנים
static const float STEP           = 2.0f * PI / N;       // זווית בין חיישנים
static const float RING_RADIUS_CM = 7.0f;                // רדיוס הטבעת - לעדכן!
static const bool  WHITE_IS_HIGH  = true;                // false אם לבן נותן מתח נמוך
static const float ON_THRESHOLD   = 0.5f;                // סף "רואה לבן" (על ערך מנורמל)
static const float MIN_RANGE      = 2000.0f;             // הפרש מינימלי בין ירוק ללבן לכיול תקין

// מיפוי: ערוץ פיזי (chip*16 + channel) -> מיקום על הטבעת (0..31, עם כיוון השעון)
// ברירת מחדל: זהות. אם החיווט שלך לא לפי הסדר - מלאי כאן את הסדר האמיתי.
static uint8_t RING_POS[N];

// ----------------------------- LTC2497 --------------------------------
// בחירת ערוץ single-ended (0..15) - גם מתחילה המרה חדשה
static bool ltcSelect(int chip, int ch) {
  uint8_t b = 0xB0 | ((ch & 1) << 3) | (ch >> 1);
  I2C_BUS.beginTransmission(ADC_ADDR[chip]);
  I2C_BUS.write(b);
  return I2C_BUS.endTransmission() == 0;
}

// קריאת תוצאה. מחזיר false אם ההמרה עוד לא הסתיימה (השבב לא עושה ACK בזמן המרה)
static bool ltcRead(int chip, uint16_t &value) {
  if (I2C_BUS.requestFrom(ADC_ADDR[chip], (uint8_t)3) != 3) return false;
  uint32_t raw = (uint32_t)I2C_BUS.read() << 16;
  raw |= (uint32_t)I2C_BUS.read() << 8;
  raw |= (uint32_t)I2C_BUS.read();

  if (raw & 0x800000) return false;          // EOC=1 -> עדיין ממיר
  if (!(raw & 0x200000)) { value = 0; return true; }   // SIG=0 -> מתח שלילי
  value = (raw >> 5) & 0xFFFF;               // 16 ביט נתונים
  return true;
}

// ------------------------- דגימה ללא חסימה ----------------------------
static uint16_t rawVal[N];                   // ערכים גולמיים לפי מיקום על הטבעת
static float    loVal[N], hiVal[N];          // כיול לכל חיישן
static int      curCh[2] = {0, 0};
static bool     calibrating = false;

static void sensorsInit() {
  for (int i = 0; i < N; i++) {
    RING_POS[i] = i;
    rawVal[i] = 0;
    loVal[i] = 65535.0f;
    hiVal[i] = 0.0f;
  }
  for (int c = 0; c < 2; c++) {
    curCh[c] = 0;
    ltcSelect(c, 0);
  }
}

// לקרוא בכל איטרציה של loop(). לא חוסם - רק אוספת תוצאות שהסתיימו.
static void sensorsUpdate() {
  for (int c = 0; c < 2; c++) {
    uint16_t v;
    if (!ltcRead(c, v)) continue;

    int idx = RING_POS[c * 16 + curCh[c]];
    rawVal[idx] = v;
    if (calibrating) {
      if (v < loVal[idx]) loVal[idx] = v;
      if (v > hiVal[idx]) hiVal[idx] = v;
    }
    curCh[c] = (curCh[c] + 1) & 15;
    ltcSelect(c, curCh[c]);                  // מתחיל המרה של הערוץ הבא
  }
}

// ערך מנורמל 0..1 (0 = ירוק, 1 = לבן)
static float normalized(int i) {
  float range = hiVal[i] - loVal[i];
  if (range < MIN_RANGE) return 0.0f;        // לא מכויל
  float v = (rawVal[i] - loVal[i]) / range;
  if (!WHITE_IS_HIGH) v = 1.0f - v;
  if (v < 0) v = 0;
  if (v > 1) v = 1;
  return v;
}

// ------------------------------ גיאומטריה -----------------------------
struct LineInfo {
  bool  found;      // האם יש קו
  bool  full;       // כל הטבעת לבנה (הרובוט על הקו / קו גדול)
  float midAngle;   // כיוון אל הקו ברדיאנים (0 = חיישן 0, עם כיוון השעון)
  float dist;       // מרחק חתום ממרכז הרובוט לקו בס"מ (שלילי = המרכז כבר עבר את הקו)
};

static LineInfo computeLine(const float v[N]) {
  LineInfo out = {false, false, 0.0f, 0.0f};

  int onCount = 0;
  for (int i = 0; i < N; i++) if (v[i] > ON_THRESHOLD) onCount++;
  if (onCount == 0) return out;
  if (onCount == N) {
    out.found = true; out.full = true; out.dist = -RING_RADIUS_CM;
    return out;
  }

  // מוצאים את הקשת הרציפה (מעגלית) הארוכה ביותר
  int bestStart = -1, bestLen = 0;
  for (int s = 0; s < N; s++) {
    bool on   = v[s] > ON_THRESHOLD;
    bool prev = v[(s + N - 1) % N] > ON_THRESHOLD;
    if (!on || prev) continue;               // לא תחילת קשת
    int len = 0;
    while (len < N && v[(s + len) % N] > ON_THRESHOLD) len++;
    if (len > bestLen) { bestLen = len; bestStart = s; }
  }

  // סכום וקטורים משוקלל + חיישן אחד נוסף מכל צד (לדיוק תת-חיישן)
  float sx = 0, sy = 0, w = 0;
  for (int k = -1; k <= bestLen; k++) {
    int i = (bestStart + k + N) % N;
    float a = i * STEP;
    sx += v[i] * cosf(a);
    sy += v[i] * sinf(a);
    w  += v[i];
  }

  out.found    = true;
  out.midAngle = atan2f(sy, sx);
  float phi    = w * STEP;                         // רוחב הקשת
  out.dist     = RING_RADIUS_CM * cosf(phi * 0.5f); // d = R*cos(phi/2)
  return out;
}

// ------------------------------ תוכנית --------------------------------
void setup() {
  Serial.begin(115200);
  I2C_BUS.begin();
  I2C_BUS.setClock(400000);
  sensorsInit();
  Serial.println("c = התחלה/סיום כיול (הזיזי את הרובוט על ירוק ולבן), p = הדפסת ערכים");
}

void loop() {
  sensorsUpdate();

  if (Serial.available()) {
    char ch = Serial.read();
    if (ch == 'c') {
      calibrating = !calibrating;
      if (calibrating) {                   // איפוס כיול קודם
        for (int i = 0; i < N; i++) { loVal[i] = 65535.0f; hiVal[i] = 0.0f; }
      }
      Serial.println(calibrating ? "calibrating..." : "calibration done");
    } else if (ch == 'p') {
      for (int i = 0; i < N; i++) { Serial.print(rawVal[i]); Serial.print(' '); }
      Serial.println();
    }
  }

  static uint32_t lastPrint = 0;
  if (millis() - lastPrint >= 200) {
    lastPrint = millis();

    float v[N];
    for (int i = 0; i < N; i++) v[i] = normalized(i);
    LineInfo L = computeLine(v);

    if (!L.found) {
      Serial.println("no line");
    } else if (L.full) {
      Serial.println("FULL ring on line");
    } else {
      Serial.print("line at angle ");
      Serial.print(L.midAngle * 180.0f / PI, 1);
      Serial.print(" deg, dist ");
      Serial.print(L.dist, 2);
      Serial.println(" cm");
    }
  }
}