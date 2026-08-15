# ESP32 RC Autíčko (WiFi Ovládání s Captive Portal)

Tento projekt slouží k bezdrátovému ovládání RC autíčka pomocí chytrého telefonu. Po připojení k Wi-Fi síti se automaticky otevře webové rozhraní (tzv. Captive Portal) optimalizované pro ovládání na šířku.

## 🚗 Vlastnosti projektu

* **Univerzálnost**: Kód je plně kompatibilní **se všemi typy desek ESP32 vybavenými Wi-Fi**.


* **Captive Portal**: Po připojení k Wi-Fi síti autíčka telefon sám vyvolá zobrazení ovládací stránky.


* **Optimalizace pro šířku**: Uživatelské rozhraní v HTML/CSS je přizpůsobeno pro horizontální držení telefonu.


* **Centrální nastavení (`Settings.h`)**: Piny pro motory, LED diody, buzzer a údaje o Wi-Fi jsou přehledně spravovány na jednom místě.



---

## 📂 Struktura souborů

Projekt se skládá z následujících souborů:

* **`main.ino`** – Hlavní spouštěcí soubor (zajišťuje Wi-Fi AP, DNS server a hlavní smyčku).


* **`Settings.h`** – Konfigurační soubor pro piny a Wi-Fi.


* **`Motors.h` & `Motors.cpp**` – Ovládací třída pro motory využívající moderní ESP32 PWM (LEDC) API.


* **`WebServerHandler.h` & `WebServerHandler.cpp**` – HTML/JS rozhraní a logika HTTP serveru.



---

## ⚙️ Konfigurace (`Settings.h`)

Veškerá hardwarová a síťová nastavení se nacházejí v souboru `Settings.h`:

```cpp
#ifndef SETTINGS_H
#define SETTINGS_H

// Definice pinů pro motory[cite: 12]
#define IN1 25[cite: 12]
#define IN2 26[cite: 12]
#define IN3 27[cite: 12]
#define IN4 14[cite: 12]
#define ENA 32[cite: 12]
#define ENB 33[cite: 12]
// --- Doplňky ---[cite: 12]
#define LED_PIN 2       // Například vestavěná dioda nebo externí LED[cite: 12]
#define BUZZER_PIN 13   // Pin pro aktivní buzzer[cite: 12]

// Konfigurace sítě[cite: 12]
#define AP_SSID "ESP32_RC"[cite: 12]
#define AP_PASS "12345678"[cite: 12]

#endif

```

---

## 🚀 Jak to spustit

1. Otevři složku projektu v **Arduino IDE**.
2. Nahraj kód do své desky ESP32.


3. Na mobilním telefonu vyhledej Wi-Fi síť **`ESP32_RC`** a připoj se pomocí hesla **`12345678`**.


4. Telefon sám nabídne otevření ovládací stránky (Captive Portal).
