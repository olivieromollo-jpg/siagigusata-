/*
 * Progetto: Controllo LED con SRF05 e NewPing
 * Scheda: Arduino Uno R4
 * Linguaggio: C / C++ (Arduino IDE)
 * * Requisiti:
 * 1. > 500mm: LED Piena potenza (255)
 * 2. < 100mm: LED Spento (0)
 * 3. 100-500mm: Proporzionale
 * 4. Stampa seriale ogni 1 secondo
 */

#include <NewPing.h>

// --- DEFINIZIONE PIN ---
#define TRIGGER_PIN  12
#define ECHO_PIN     11
#define LED_PIN      7     // Pin PWM (~)

// --- PARAMETRI SISTEMA ---
#define MAX_DISTANCE_CM 200 // Distanza massima di scansione libreria (cm)
#define SOGLIA_MIN_MM   100 // Sotto questa distanza: LED SPENTO
#define SOGLIA_MAX_MM   500 // Sopra questa distanza: LED MASSIMO

// Inizializzazione Oggetto NewPing
NewPing sonar(TRIGGER_PIN, ECHO_PIN, MAX_DISTANCE_CM);

// Variabili globali per il timing
unsigned long previousMillis = 0;
const long interval = 1000; // 1000 ms = 1 secondo

void setup() {
  // Configurazione velocità seriale
  Serial.begin(9600);
  
  // Configurazione Pin LED
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  // --- 1. ACQUISIZIONE DATI ---
  
  // Legge il tempo di eco in microsecondi (uS)
  unsigned int uS = sonar.ping(); 
  
  // Calcolo distanza in mm
  // Velocità del suono ~ 343 m/s = 0.343 mm/uS
  // Distanza = (Tempo * Velocità) / 2
  // Formula intera per efficienza: (uS * 343) / 2000
  unsigned long distance_mm = (uS * 343) / 2000;

  // GESTIONE ECCEZIONE: Se NewPing restituisce 0, significa "fuori portata" (lontano)
  // Per la logica del progetto, "fuori portata" equivale a > 500mm -> Luce accesa
  if (uS == 0) {
    distance_mm = SOGLIA_MAX_MM + 1; // Imposta un valore fittizio alto
  }

  // --- 2. ELABORAZIONE LOGICA (PWM) ---
  int pwmValue = 0;

  if (distance_mm >= SOGLIA_MAX_MM) {
    // Nessun oggetto entro 500mm -> Piena potenza
    pwmValue = 255;
  } 
  else if (distance_mm <= SOGLIA_MIN_MM) {
    // Oggetto vicinissimo (<100mm) -> Spento
    pwmValue = 0;
  } 
  else {
    // Zona Proporzionale (100mm - 500mm)
    // Mappa: 100mm->0 (spento) ... 500mm->255 (max)
    pwmValue = map(distance_mm, SOGLIA_MIN_MM, SOGLIA_MAX_MM, 0, 255);
  }

  // --- 3. ATTUAZIONE ---
  analogWrite(LED_PIN, pwmValue);

  // --- 4. STAMPA SERIALE (TIMER 1 SECONDO) ---
  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis; // Reset timer

    Serial.print("Distanza oggetto: ");
    Serial.print(distance_mm);
    Serial.print(" mm");
    Serial.print("\t | \t");
    Serial.print("Intensita' Segnale (PWM): ");
    Serial.println(pwmValue);
  }

  // Piccolo ritardo per stabilità del sensore (NewPing consiglia ~29ms minimo tra i ping)
  delay(30); 
}