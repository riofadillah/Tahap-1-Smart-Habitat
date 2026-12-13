# Smart Habitat Reptil - Akuisisi Data (Tahap 1)

Firmware dan skrip logger untuk pengambilan data sensor suhu, kelembapan udara, dan kelembapan substrat kandang uji (*Blue-Tongue Skink*). Data mentah hasil perekaman disimpan ke CSV untuk diolah lebih lanjut sebelum tahap pelatihan model AI.

## Isi Repo

- `Projek_UAS_Sensor_x_AI.ino` — kode mikrokontroler untuk baca sensor tiap 15 detik dan kirim via Serial (115200 bps).
- `logger.py` — skrip Python untuk menangkap baris `DATA,...` dari Serial, menambahkan timestamp lokal, lalu menyimpan ke CSV.

## Wiring & Kebutuhan

- **DHT22** -> pin digital `2`
- **Capacitive Soil Moisture v2.0** -> pin analog `A0` (ADC 10-bit)
- **Arduino IDE**: library `DHT sensor library` (Adafruit)
- **Python 3**: `pyserial` (`pip install pyserial`)

## Cara Pakai

1. Upload `Projek_UAS_Sensor_x_AI.ino` ke board.
2. Jalankan logger dari terminal (tutup Serial Monitor Arduino IDE dulu supaya port tidak bentrok):
   ```bash
   python logger.py COM3 data_kandang.csv
   ```
   Sesuaikan `COM3` dengan port yang dipakai (di Linux/macOS biasanya `/dev/ttyUSB0` atau `/dev/ttyACM0`).
3. Kontrol sesi langsung dari terminal logger:
   - `S <id>` — ganti `session_id` (contoh: `S Ideal_S1`, default `S1`)
   - `R` — mulai rekam otomatis tiap 15 detik
   - `P` — jeda rekaman
   - `C` — ambil satu sampel langsung
   - `Ctrl+C` — berhenti dan simpan file

## Format Output CSV

```text
timestamp,session_id,suhu_c,rh_pct,substrat_raw,label,status
```

- **Auto-label awal** memakai threshold nilai mentah ADC substrat:
  - `> 460` : `Kering`
  - `350 - 460` : `Ideal`
  - `< 350` : `Basah`
- Kalau pembacaan DHT22 gagal (`NaN`), baris tetap dicatat dengan `suhu_c`/`rh_pct` bernilai `NAN` dan `status` berisi `DHT_ERR` supaya mudah disaring saat cleaning data.
