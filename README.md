# Moonlight Matter C6

Dieses Projekt implementiert eine native **Matter-kompatible RGB-Leuchte** auf Basis des **Seeed Studio XIAO ESP32C6**. Die Steuerung erfolgt über Matter (z.B. Apple Home, Google Home, Alexa) oder lokal über einen Touch-Sensor.

## Features

*   **Matter Native:** Vollständige Integration in Matter-Ökosysteme.
*   **RGB-Steuerung:** Unterstützung für Farben (HSV/RGB) und Farbtemperatur (Mireds).
*   **Sanftes Dimmen:** Implementiertes Fading für Helligkeits- und Farbübergänge.
*   **Intelligente Lokale Steuerung:** Ein Touch-Sensor an Pin `D3` ermöglicht:
    *   **Einzel-Klick:** Ein-/Ausschalten (Toggle).
    *   **Doppel-Tipp:** Farbe weiter-schalten (6 Presets).
    *   **Triple-Tipp:** Wechsel zwischen Weißton- und Farbmodus.
    *   **Gedrückt halten:** Stufenloses Dimmen (Richtung kehrt sich bei jedem Halt um).
*   **WS2812 LEDs:** Steuerung von NeoPixel-LEDs an Pin `D1`.
*   **Persistenz:** Speichert den letzten Zustand automatisch über Matter.

## Hardware-Setup

*   **Board:** Seeed Studio XIAO ESP32C6 (oder kompatible ESP32-C6 Boards).
*   **LEDs:** WS2812B (NeoPixel) an Pin `D1`.
*   **Sensor:** Touch-Button an Pin `D3`.

## Software & Build

Das Projekt basiert auf **PlatformIO** mit dem **pioarduino** Core für volle Matter-Unterstützung unter Arduino 3.x.

### Konfiguration (`platformio.ini`)

*   **Plattform:** `https://github.com/pioarduino/platform-espressif32.git`
*   **Partitionen:** Nutzt `huge_app.csv`, um ausreichend Platz für den Matter-Stack zu schaffen.
*   **Build Flags:** `-D ARDUINO_MATTER_LIGHT` aktiviert die Licht-Funktionalität.

### Kompilieren und Flashen

1.  PlatformIO in VS Code öffnen.
2.  Board `seeed_xiao_esp32c6` auswählen.
3.  Build & Upload ausführen.

## Inbetriebnahme

Nach dem Flashen gibt die serielle Konsole (`115200 Baud`) eine **QR-Code URL** aus. Diese kann genutzt werden, um das Gerät in eine Matter-kompatible App einzubinden.

---

*Entwickelt für den ESP32-C6 mit pioarduino.*
