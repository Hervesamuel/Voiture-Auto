#include <Servo.h>

#define AIN1 22
#define AIN2 24
#define BIN1 28
#define BIN2 30
#define PWMA 5
#define PWMB 6

#define STBY 7

#define POMPE 10
#define BUZZER 11
#define FLAME 2

Servo monServo;

bool missionTerminee = false;

// Déclaration de fonction Stop
void stopMoteur() {
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, LOW);
  digitalWrite(BIN1, LOW);
  digitalWrite(BIN2, LOW);
  analogWrite(PWMA, 0);
  analogWrite(PWMB, 0);
}

// FONCTION DE NOTIFICATION
void notif_arriv_retour() {
  for(int i=0; i<1; i++){
    digitalWrite(BUZZER, HIGH);
    delay(1000);
    digitalWrite(BUZZER, LOW);
    delay(1000);
  }
}

//---------------- FONCTION VOID SETUP() ---------//

void setup() {

  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);
  pinMode(PWMA, OUTPUT);
  pinMode(PWMB, OUTPUT);
  pinMode(STBY, OUTPUT);

  pinMode(POMPE, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(STBY, HIGH);

  monServo.attach(9);

  pinMode(FLAME, INPUT);

  Serial.begin(9600);
}

//-------------- FONCTION VOID LOOP() ----------//

void loop() {

  int flamme = digitalRead(FLAME);
  Serial.println(flamme); // DEBUG

  // 🔥 PRIORITÉ SÉCURITÉ
  if (flamme == HIGH) {   // 🔁 SI ton capteur est inversé → change LOW en HIGH

    stopMoteur();
    digitalWrite(POMPE, LOW);

   /*  // 🚨 SIRENE ACTIVE TANT QUE FEU EXISTE

    while (digitalRead(FLAME) == LOW) {
      digitalWrite(BUZZER, HIGH);
      delay(200);
      digitalWrite(BUZZER, LOW);
      delay(200);
    } */

    unsigned long debut = millis();

    while (millis() - debut < 5000) {
      digitalWrite(BUZZER, HIGH);
      delay(200);
      digitalWrite(BUZZER, LOW);
      delay(200);
    }


    return; // important : sortir de loop
  }

  // PAS DE FEU → EXECUTER MISSION UNE SEULE FOIS

  if (missionTerminee == false) {

    // 🚗 AVANCER (2s)
    digitalWrite(AIN1, HIGH);
    digitalWrite(AIN2, LOW);
    digitalWrite(BIN1, HIGH);
    digitalWrite(BIN2, LOW);
    analogWrite(PWMA, 200);
    analogWrite(PWMB, 200);
    delay(5000);

    // ⛔ STOP
    stopMoteur();
    delay(2000);

    notif_arriv_retour();

    // OUVRIR ROBINET (servo)
    monServo.write(180); // ouvert
    delay(1000);

    // ACTIVER POMPE
    digitalWrite(POMPE, HIGH);
    delay(4000); // eau sort (stock)

    // NOTIF RESERVOIR VIDE
    for(int i=0; i<5; i++){
      digitalWrite(BUZZER, HIGH);
      delay(500);
      digitalWrite(BUZZER, LOW);
      delay(300);
    }

    // STOCK VIDE
    digitalWrite(POMPE, LOW);

    // FERMER ROBINET
    monServo.write(0);
    delay(1000);

    // 🔙 RECULER
    digitalWrite(AIN1, LOW);
    digitalWrite(AIN2, HIGH);
    digitalWrite(BIN1, LOW);
    digitalWrite(BIN2, HIGH);
    analogWrite(PWMA, 200);
    analogWrite(PWMB, 200);
    delay(5000);

    // ⛔ STOP FINAL
    stopMoteur();

    for(int i=0; i<2; i++){
      digitalWrite(BUZZER, HIGH);
      delay(200);
      digitalWrite(BUZZER, LOW);
      delay(200);
    }

    missionTerminee = true; // FIN mission
  }
}