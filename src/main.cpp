#include <Arduino.h>
#include <LiquidCrystal.h>

// LCD Pin-Definitionen (RS, E, D4, D5, D6, D7)
const int rs = 1, en = 2, d4 = 3, d5 = 4, d6 = 5, d7 = 6;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

// Sensor Pin-Definition
const int sensorPin = 7; 

// Pumpe/Relais Pin-Definition
const int pumpPin = 8; 

// Deine Kalibrierungswerte
const int AirValue = 7257;   // Messwert komplett in der Luft (Trocken)
const int WaterValue = 3300; // Messwert komplett im Wasser (Nass)

// Schwellenwert für das Gießen (unter 10%)
const int dryThreshold = 10;

void setup() {
  // Seriellen Monitor starten
  Serial.begin(115200);
  
  // Warten bis der serielle Port bereit ist (wichtig für ESP32-S2 natives USB)
  while (!Serial) {
    delay(10); 
  }
  delay(500);

  // Pumpen-Pin als Ausgang definieren
  pinMode(pumpPin, OUTPUT);
  // Pumpe zu Beginn sicherheitshalber AUSschalten
  // Hinweis: Viele Relaismodule sind "Low-Level-Triggered" (schalten bei LOW ein).
  // Wenn deine Pumpe sofort dauerhaft läuft, ändere dies hier in HIGH.
  digitalWrite(pumpPin, LOW); 

  // LCD initialisieren (16 Spalten, 2 Zeilen)
  lcd.begin(16, 2);
  
  Serial.println("\n--- System Start mit Pumpensteuerung ---");
  
  lcd.setCursor(0, 0);
  lcd.print("System Ready");
  lcd.setCursor(0, 1);
  lcd.print("Pump Pin: GPIO 8");
  delay(2000);
  lcd.clear();
}

void loop() {
  // Rohwert vom Sensor lesen
  int rawValue = analogRead(sensorPin);
  
  // Rohwert in Prozent umrechnen (0% = Trocken, 100% = Nass)
  int moisturePercent = map(rawValue, AirValue, WaterValue, 0, 100);
  
  // Begrenzung der Werte zwischen 0 und 100%
  moisturePercent = constrain(moisturePercent, 0, 100);
  
  // Variable für den Pumpenstatus (für die Anzeige)
  String pumpStatus = "OFF";

  // ==========================================
  // LOGIK FÜR DIE WASSERPUMPE
  // ==========================================
  if (moisturePercent < dryThreshold) {
    // Wenn die Feuchtigkeit unter 10% fällt -> Pumpe AN
    // (Falls dein Relais umgekehrt schaltet, hier LOW statt HIGH eintragen)
    digitalWrite(pumpPin, HIGH); 
    pumpStatus = "ON "; // Leerzeichen, um das "F" von "OFF" zu überschreiben
  } else {
    // Wenn genug Feuchtigkeit vorhanden ist -> Pumpe AUS
    digitalWrite(pumpPin, LOW);
    pumpStatus = "OFF";
  }

  // ==========================================
  // SIMULTANE AUSGABE: 1. Serieller Monitor
  // ==========================================
  Serial.print("Raw: ");
  Serial.print(rawValue);
  Serial.print(" | Moist: ");
  Serial.print(moisturePercent);
  Serial.print("% | Pump: ");
  Serial.println(pumpStatus); // trim() entfernt evtl. Leerzeichen im Monitor

  // ==========================================
  // SIMULTANE AUSGABE: 2. LCD Display
  // ==========================================
  // Zeile 1: Feuchtigkeit anzeigen
  lcd.setCursor(0, 0);
  lcd.print("Moisture: ");
  lcd.print(moisturePercent);
  lcd.print("%   "); // Überschreibt alte Ziffernreste

  // Zeile 2: Pumpenstatus anzeigen
  lcd.setCursor(0, 1);
  lcd.print("Pump State: ");
  lcd.print(pumpStatus);
  
  // Jede Sekunde aktualisieren
  delay(1000);
}