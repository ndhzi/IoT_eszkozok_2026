# IoT_eszkozok_2026
Nyíregyházi Egyetem - BAI0194 Hálózati Operációsrendszerek és IoT technológia
# Okos Kuka (Smart Trash Bin)

Egy ESP32-re és Wokwi szimulátorra épülő okos kuka projekt, amely ultrahangos szenzorral méri a telítettséget, piros LED-del jelez, ha megtelt, és MQTT-n keresztül küldi az adatokat.

🔗 **Wokwi szimuláció:** [Projekt megnyitása](https://wokwi.com/projects/482919346286118913)

## Főbb funkciók
* **Telítettség mérése:** HC-SR04 ultrahangos szenzorral számolja ki a telítettséget ($0\text{–}100\%$).
* **Helyi jelzés:** Ha a kuka eléri a $80\%$-os telítettséget, a piros LED világítani kezd.
* **MQTT adatátvitel:** A mért értékeket és a kuka állapotát Wi-Fi-n keresztül továbbítja a `broker.hivemq.com` szerverre.

## Bekötés
| Alkatrész | Láb | ESP32 láb |
| :--- | :--- | :--- |
| **HC-SR04** | `VCC` / `GND` | `5V` / `GND` |
| **HC-SR04** | `TRIG` / `ECHO` | `GPIO 5` / `GPIO 18` |
| **Piros LED** ($220\ \Omega$ ellenállással) | Anód / Katód | `GPIO 4` / `GND` |

## Használat
1. Nyisd meg a projektet a [Wokwi-n](https://wokwi.com/projects/482919346286118913), és indítsd el a szimulációt.
2. Kattints a HC-SR04 szenzorra, és a csúszkával állítsd a távolságot:
   * $100\text{ cm}$ vagy több: a kuka üres ($0\%$, `OK`).
   ![Wokwi áramkör](assets/working_empty.png.png)
   * $20\text{ cm}$ vagy kevesebb: a kuka tele ($80\%+$, LED világít, `FULL - needs emptying`).
   ![Wokwi áramkör](assets/working_full.png)
3. A **Serial Monitor**-ban (`115200 baud`) követheted az aktuális értékeket.

## Főbb beállítások a kódban (`sketch.ino`)
* `BIN_DEPTH_CM = 100.0` – A kuka mélysége cm-ben.
* `FULL_THRESHOLD = 80.0` – Telítettségi küszöbérték (%).
* `INTERVAL_MS = 300` – Mérések gyakorisága (ms).
* Szükséges könyvtárak: `WiFi`, `PubSubClient`.
