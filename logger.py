import csv
import datetime
import os
import sys
import threading
import serial

if len(sys.argv) != 3:
    print("Pemakaian: python logger.py <PORT> <NAMA_FILE.csv>")
    sys.exit(1)

PORT = sys.argv[1]
OUTFILE = sys.argv[2]
BAUD = 115200
HEADER = ["timestamp", "session_id", "suhu_c", "rh_pct",
          "substrat_raw", "label", "status"]

ser = serial.Serial(PORT, BAUD, timeout=1)

def kirim_perintah():
    """Meneruskan ketikan dari terminal ke ESP32."""
    for baris in sys.stdin:
        ser.write(baris.encode("utf-8"))

threading.Thread(target=kirim_perintah, daemon=True).start()

sudah_ada = os.path.exists(OUTFILE) and os.path.getsize(OUTFILE) > 0
with open(OUTFILE, "a", newline="", encoding="utf-8") as f:
    writer = csv.writer(f)
    if not sudah_ada:
        writer.writerow(HEADER)
        f.flush()
    print(f"Mencatat ke {OUTFILE}. Ketik perintah, Ctrl+C untuk berhenti.")
    try:
        while True:
            baris = ser.readline().decode("utf-8", errors="ignore").strip()
            if not baris:
                continue
            if baris.startswith("DATA,"):
                bagian = baris.split(",")
                if len(bagian) == 7:
                    ts = datetime.datetime.now().isoformat(timespec="seconds")
                    writer.writerow([ts] + bagian[1:])
                    f.flush()
                    print(baris)
            else:
                print(baris)
    except KeyboardInterrupt:
        print("\nBerhenti. File tersimpan.")
    finally:
        ser.close() 