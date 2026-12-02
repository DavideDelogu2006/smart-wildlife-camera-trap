#include <LiquidCrystal.h>
#include <DHT.h>

// RS=2, E=3, D4=4, D5=5, D6=6, D7=7
LiquidCrystal lcd(2, 3, 4, 5, 6, 7);

// PIN SENSORI & OUTPUT
const int trigPin = 10; 
const int echoPin = 11;    
const int ldrPin = A0;   
const int buzzer = 9;    

#define DHTPIN 8      
#define DHTTYPE DHT11 
DHT dht(DHTPIN, DHTTYPE); 

// VARIABILI LOGICA MOVIMENTO
int lastDistance = 0; 
const int threshold = 2; // Sensibilità per intercettare il movimento oltre i 60cm

// SOGLIA TARATA SUI TUOI VALORI REALI
// Sotto 950 = GIORNO (es. 848) | Sopra 950 = NOTTE (es. 1048)
const int sogliaBuio = 950; 

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzer, OUTPUT);

  lcd.begin(16, 2);
  dht.begin(); 
  Serial.begin(9600); 

  // Prima calibrazione distanza
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH);
  lastDistance = duration * 0.034 / 2;

  lcd.setCursor(0, 0);
  lcd.print("SMART CAMERA    ");
  lcd.setCursor(0, 1);
  lcd.print("System Ready... ");
  Serial.println("--- SISTEMA AVVIATO ---");
  delay(1500);
  lcd.clear();
}

void loop() {
  // 1. Lettura Ultrasuoni
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  long duration = pulseIn(echoPin, HIGH);
  int distance = duration * 0.034 / 2;

  // Filtro letture sballate
  if (distance <= 0 || distance > 400) {
    distance = lastDistance; 
  }

  // Calcolo Variazione (Delta)
  int delta = abs(distance - lastDistance);

  // 2. Lettura Luce e Temperatura
  int lightLevel = analogRead(ldrPin);
  float temperatureC = dht.readTemperature();
  if (isnan(temperatureC)) {
    temperatureC = 0; 
  }

  // ================= RIGA 1 LCD: STATO LUCE E TEMPERATURA =================
  lcd.setCursor(0, 0);
  
  // LOGICA CORRETTA PER IL TUO CIRCUITO:
  // Se la lettura supera 950 significa che c'è buio (Notte)
  if (lightLevel >= sogliaBuio) {  
    lcd.print("Notte  ");
  } else {
    lcd.print("Giorno ");
  }
  
  lcd.print(" T:"); 
  lcd.print((int)temperatureC); 
  lcd.print("C    ");            

  // ================= RIGA 2 LCD & SERIALE: TRIGGER O STANDBY =================
  if (delta >= threshold) {
    // MOVIMENTO RILEVATO
    tone(buzzer, 1000, 150); 

    lcd.setCursor(0, 1);
    lcd.print("MOV! D:");
    lcd.print(distance);
    lcd.print("cm      "); 

    // Segnale Seriale per lo Smartphone Android via cavo OTG
    Serial.println("TRIGGER"); 
    
    delay(350); 
  } 
  else {
    // STANDBY
    noTone(buzzer);
    
    lcd.setCursor(0, 1);
    lcd.print("In ascolto...   "); 
  }

  // Aggiorna l'ultima distanza
  lastDistance = distance;

  delay(200); 
}