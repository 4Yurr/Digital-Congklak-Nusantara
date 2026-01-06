// --- KONFIGURASI PIN ---
#define DIGIT_ON  LOW   
#define DIGIT_OFF HIGH
#define SEG_ON    HIGH
#define SEG_OFF   LOW

int digitPins[] = {9, 10, 11, 12, A0, A1, A2, A3}; 
int segPins[] = {2, 3, 4, 5, 6, 7, 8};

byte polaAngka[10] = {
  0b1111110, 0b0110000, 0b1101101, 0b1111001, 0b0110011,
  0b1011011, 0b1011111, 0b1110000, 0b1111111, 0b1111011
};

#define _P 0b1100111
#define _G 0b1011111
#define _A 0b1110111
#define _E 0b1001111
#define _O 0b1111110
#define _V 0b0111110
#define _R_kecil 0b0000101
#define _I_kecil 0b0000100 
#define _S 0b1011011
#define _L 0b0001110
#define _Y 0b0111011
#define _BLANK 0b0000000

bool p1Ready = false, p2Ready = false, sedangRegis = false, modeGame = false;
bool menantiGameOver = false, menantiSkorFinal = false;
int scanCount = 0;
unsigned long waktuMulaiRegis = 0, waktuSkorAkhir = 0, waktuSkorFinal = 0;
byte displayBuffer[8];

void setup() {
  Serial.begin(9600);
  for (int i = 0; i < 8; i++) { pinMode(digitPins[i], OUTPUT); digitalWrite(digitPins[i], DIGIT_OFF); }
  for (int i = 0; i < 7; i++) pinMode(segPins[i], OUTPUT);
  resetSistem();
}

void resetSistem() {
  p1Ready = false; p2Ready = false; sedangRegis = false; modeGame = false;
  menantiGameOver = false; menantiSkorFinal = false;
  scanCount = 0;
  displayBuffer[0]=_G; displayBuffer[1]=_A; displayBuffer[2]=polaAngka[3]; displayBuffer[3]=_E;
  displayBuffer[4]=_P; displayBuffer[5]=_L; displayBuffer[6]=_A; displayBuffer[7]=_Y;
}

void loop() {
  if (Serial.available() > 0) {
    char cmd = Serial.read();

    if (cmd == 'R') { 
      resetSistem();
    } 
    else if (!modeGame) {
      if (cmd == 'A' || cmd == 'B') {
        if (cmd == 'A') p1Ready = true;
        if (cmd == 'B') p2Ready = true;
        sedangRegis = true; 
        waktuMulaiRegis = millis();
        // Tampil P1/P2 Regis
        displayBuffer[0] = _P; 
        displayBuffer[1] = (cmd == 'A') ? polaAngka[1] : polaAngka[2];
        displayBuffer[2] = _R_kecil; displayBuffer[3] = _E;
        displayBuffer[4] = _G; displayBuffer[5] = _I_kecil;
        displayBuffer[6] = _S; displayBuffer[7] = _S;
      }
    } 
    else {
      // LOGIKA GILIRAN GAME
      bool giliranBenar = false;
      int nextTap = scanCount + 1;
      
      if (nextTap == 1 || nextTap == 3 || nextTap == 5 || nextTap == 7) {
        if (cmd == 'A') giliranBenar = true; 
      }
      else if (nextTap == 2 || nextTap == 4 || nextTap == 6 || nextTap == 8 || nextTap == 9 || nextTap == 10) {
        if (cmd == 'B') giliranBenar = true; 
      }

      if (giliranBenar) {
        // Efek kedip transisi
        for(int i=0; i<8; i++) displayBuffer[i] = _BLANK;
        unsigned long startBlank = millis();
        while(millis() - startBlank < 150) { refreshDisplay(); }
        
        scanCount++; 
        updateDisplayPermainan();
        
        if (scanCount == 10) { 
          menantiGameOver = true; 
          waktuSkorAkhir = millis(); 
        }
      }
    }
  }

  // --- TRANSISI UTAMA: REGIS KE GAME ---
  if (sedangRegis && (millis() - waktuMulaiRegis > 2000)) {
    sedangRegis = false;
    if (p1Ready && p2Ready) {
      modeGame = true;
      // Langsung paksa tampilkan 02220222
      byte t_awal[8] = {0,2,2,2,0,2,2,2};
      for(int i=0; i<8; i++) displayBuffer[i] = polaAngka[t_awal[i]];
    } else {
      // Jika baru satu yang scan, balik ke standby setelah 2 detik
      displayBuffer[0]=_G; displayBuffer[1]=_A; displayBuffer[2]=polaAngka[3]; displayBuffer[3]=_E;
      displayBuffer[4]=_P; displayBuffer[5]=_L; displayBuffer[6]=_A; displayBuffer[7]=_Y;
    }
  }

  // --- OTOMATISASI AKHIR ---
  if (menantiGameOver && (millis() - waktuSkorAkhir > 5000)) {
    menantiGameOver = false; 
    scanCount = 11;
    updateDisplayPermainan(); 
    menantiSkorFinal = true; 
    waktuSkorFinal = millis();
  }

  if (menantiSkorFinal && (millis() - waktuSkorFinal > 5000)) {
    menantiSkorFinal = false;
    displayBuffer[0]=_G; displayBuffer[1]=_A; displayBuffer[2]=polaAngka[3]; displayBuffer[3]=_E;
    displayBuffer[4]=_O; displayBuffer[5]=_V; displayBuffer[6]=_E; displayBuffer[7]=_R_kecil;
  }
  
  refreshDisplay();
}

void updateDisplayPermainan() {
  byte t[8];
  if (scanCount == 1)      { byte tmp[8] = {0,0,3,3,0,2,2,2}; memcpy(t, tmp, 8); }
  else if (scanCount == 2)  { byte tmp[8] = {0,0,3,3,0,0,3,3}; memcpy(t, tmp, 8); }
  else if (scanCount == 3)  { byte tmp[8] = {0,0,0,4,1,1,3,3}; memcpy(t, tmp, 8); }
  else if (scanCount == 4)  { byte tmp[8] = {1,1,0,4,1,1,0,4}; memcpy(t, tmp, 8); }
  else if (scanCount == 5)  { byte tmp[8] = {1,1,0,0,2,2,1,5}; memcpy(t, tmp, 8); }
  else if (scanCount == 6)  { byte tmp[8] = {2,2,1,1,2,3,1,0}; memcpy(t, tmp, 8); }
  else if (scanCount == 7)  { byte tmp[8] = {2,0,2,2,2,3,1,0}; memcpy(t, tmp, 8); }
  else if (scanCount == 8)  { byte tmp[8] = {3,0,2,2,2,0,2,1}; memcpy(t, tmp, 8); }
  else if (scanCount == 9)  { byte tmp[8] = {4,0,2,2,2,0,0,2}; memcpy(t, tmp, 8); }
  else if (scanCount == 10) { byte tmp[8] = {5,1,2,2,2,0,0,0}; memcpy(t, tmp, 8); }
  else if (scanCount == 11) { byte tmp[8] = {5,0,0,0,7,0,0,0}; memcpy(t, tmp, 8); }
  for(int i=0; i<8; i++) displayBuffer[i] = polaAngka[t[i]];
}

void refreshDisplay() {
  for (int i = 0; i < 8; i++) {
    for (int k=0; k<8; k++) digitalWrite(digitPins[k], DIGIT_OFF);
    for (int s=0; s<7; s++) { digitalWrite(segPins[s], bitRead(displayBuffer[i], 6-s) ? SEG_ON : SEG_OFF); }
    digitalWrite(digitPins[i], DIGIT_ON); delay(2); digitalWrite(digitPins[i], DIGIT_OFF);
  }
}