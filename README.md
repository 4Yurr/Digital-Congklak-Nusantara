# Digital Congklak Nusantara (DIGIKLAK)

Firmware mikrokontroler Arduino untuk proyek **DIGIKLAK (Digital Congklak Nusantara)**, sistem papan permainan tradisional congklak dengan identifikasi pemain berbasis kartu RFID, umpan balik buzzer, dan papan skor seven-segment 8-digit.

## Arsitektur Perangkat Keras
Proyek ini terdiri dari dua sketsa Arduino yang saling berkomunikasi melalui UART Serial (`9600 bps`):

1. **`Arduino_Controler/Arduino_Controler.ino`**
   - Membaca kartu RFID melalui modul `MFRC522` (SPI, `SS_PIN=10`, `RST_PIN=9`).
   - Mengenali UID Pemain 1 (kirim karakter `'A'`), Pemain 2 (kirim `'B'`), dan kartu Reset (kirim `'R'`).
   - Memberikan nada konfirmasi berbeda lewat buzzer di pin `4`.
2. **`Arduino_Seven_Segmen/Arduino_Seven_Segmen.ino`**
   - Mengendalikan tampilan seven-segment 8-digit secara multiplexing (pin digit `9..12, A0..A3`, pin segmen `2..8`).
   - Menerima perintah serial `'A'`, `'B'`, dan `'R'` untuk menampilkan status `GAME PLAY`, registrasi pemain (`P1 REGIS` / `P2 REGIS`), validasi giliran permainan, hingga skor akhir.

## Teknologi
- C++ (Arduino IDE)
- SPI & MFRC522 RFID Library
- Multiplexing Seven-Segment Display & Serial UART
