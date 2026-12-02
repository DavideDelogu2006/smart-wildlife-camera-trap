#include <LiquidCrystal.h>

//==========================
// DISPLAY LCD
// RS, E, D4, D5, D6, D7
//==========================
LiquidCrystal lcd(2, 3, 4, 5, 6, 7);

//==========================
// PIN SENSORI
//==========================
const int trigPin = 10;
const int echoPin = 11;

const int ldrPin = A0;
const int tempPin = A1;

//==========================
// PIN OUTPUT
//==========================
const int buzzer = 9;
const int greenLed = 12;
const int redLed = 13;

//==========================
// SETUP
//==========================
void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(greenLed, OUTPUT);
  pinMode(redLed, OUTPUT);

  pinMode(buzzer, OUTPUT);

  lcd.begin(16,2);
  Serial.begin(9600);

  lcd.setCursor(0,0);
  lcd.print("SMART CAMERA");
  lcd.setCursor(0,1);
  lcd.print("Starting...");
  delay(2000);
  lcd.clear();
}

//==========================
// LOOP
//==========================
void loop() {

  //-------------------------
  // LETTURA DISTANZA
  //-------------------------
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH);
  int distance = duration * 0.034 / 2;

  //-------------------------
  // LETTURA LUCE
  //-------------------------
  int lightLevel = analogRead(ldrPin);

  //-------------------------
  // LETTURA TEMPERATURA (Tarata su 3.3V)
  //-------------------------
  int sensorValue = analogRead(tempPin);
  // Usiamo 3.3V perché l'alimentazione del circuito è connessa ai 3.3V di Arduino
  float voltage = sensorValue * (3.3 / 1023.0); 
  float temperature = (voltage - 0.5) * 100.0;

  //-------------------------
  // SERIAL MONITOR
  //-------------------------
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.print(" cm | Light: ");
  Serial.print(lightLevel);
  Serial.print(" | Temp: ");
  Serial.print(temperature);
  Serial.println(" C");

  //-------------------------
  // RILEVAMENTO OGGETTO (Trigger)
  //-------------------------
  // Filtriamo anche letture errate o fuori portata (0) che il sensore a ultrasuoni a volte restituisce
  if(distance > 2 && distance <= 100){

      // Attiva il buzzer
      digitalWrite(buzzer, HIGH);

      // Modalità giorno (Luce sufficiente)
      if(lightLevel > 260){
          digitalWrite(greenLed, HIGH);
          digitalWrite(redLed, LOW);

          lcd.setCursor(0,0);
          lcd.print("DAY TRIGGER     "); // Spazi per pulire la riga
      }
      // Modalità notte (Scatta il "flash" o illuminatore IR simulato dal LED rosso)
      else{
          digitalWrite(redLed, HIGH);
          digitalWrite(greenLed, LOW);

          lcd.setCursor(0,0);
          lcd.print("NIGHT TRIGGER   ");
      }

      // Mostra i dati sul display
      lcd.setCursor(0,1);
      lcd.print("D:");
      lcd.print(distance);
      lcd.print("cm   "); // Spazi per cancellare cifre residue (es. se passa da 100cm a 9cm)
      
      lcd.setCursor(8,1);
      lcd.print("T:");
      lcd.print(temperature,0);
      lcd.print("C   ");
  }

  //-------------------------
  // STANDBY (Nessun animale rilevato)
  //-------------------------
  else{
      digitalWrite(buzzer, LOW);
      digitalWrite(greenLed, LOW);
      digitalWrite(redLed, LOW);

      lcd.setCursor(0,0);
      lcd.print("Scanning...     ");

      lcd.setCursor(0,1);
      lcd.print("Temp: ");
      lcd.print(temperature, 1);
      lcd.print("C      ");
  }

  delay(250); // Ottimo campionamento a 4Hz
}