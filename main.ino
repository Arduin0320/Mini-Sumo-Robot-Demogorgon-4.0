// --- Configurarea Pinilor ---

// Driver Motoare N20 (ex: TB6612FNG)
const int AIN1 = 2;
const int AIN2 = 3;
const int PWMA = 9;  // PWM Motor Stânga
const int BIN1 = 4;
const int BIN2 = 5;
const int PWMB = 10; // PWM Motor Dreapta

// Senzori de Linie (QTR sau similar, semnal digital)
const int lineLeftPin = 6;
const int lineRightPin = 7;

// Senzori IR pentru Inamic (Semnal digital, activ pe LOW)
const int irLeftPin = A0;
const int irFrontLeftPin = A1;
const int irFrontRightPin = A2;
const int irRightPin = A3;

// Modul Start/Stop și Status
const int startModulePin = 8;
const int statusLEDPin = 13;

void setup() {
  // Inițializare pini motoare
  pinMode(AIN1, OUTPUT); pinMode(AIN2, OUTPUT); pinMode(PWMA, OUTPUT);
  pinMode(BIN1, OUTPUT); pinMode(BIN2, OUTPUT); pinMode(PWMB, OUTPUT);

  // Inițializare pini senzori
  pinMode(lineLeftPin, INPUT); 
  pinMode(lineRightPin, INPUT);
  pinMode(irLeftPin, INPUT); 
  pinMode(irFrontLeftPin, INPUT);
  pinMode(irFrontRightPin, INPUT); 
  pinMode(irRightPin, INPUT);

  // Inițializare modul control
  pinMode(startModulePin, INPUT_PULLUP);
  pinMode(statusLEDPin, OUTPUT);

  // 1. Așteptare semnal Start (LOW = activ)
  while(digitalRead(startModulePin) == HIGH) {
    digitalWrite(statusLEDPin, LOW); // Stare de așteptare
  }

  // 2. Delay reglementar de 5 secunde
  digitalWrite(statusLEDPin, HIGH); // LED aprins indică armarea
  delay(5000);
  digitalWrite(statusLEDPin, LOW);
}

void loop() {
  // Oprire de urgență / Modul Stop
  if(digitalRead(startModulePin) == HIGH) {
    setMotors(0, 0);
    return; // Întrerupe bucla principală
  }

  // Citire stare senzori de linie (Presupunem HIGH = linie albă detectată)
  bool lineLeft = digitalRead(lineLeftPin); 
  bool lineRight = digitalRead(lineRightPin);

  // Citire stare senzori IR (Presupunem LOW = obstacol/inamic detectat)
  bool enemyLeft = digitalRead(irLeftPin); 
  bool enemyFrontLeft = digitalRead(irFrontLeftPin);
  bool enemyFrontRight = digitalRead(irFrontRightPin);
  bool enemyRight = digitalRead(irRightPin);

  // --- Ierarhia de Decizie ---

  // Prioritatea 1: Evitarea ieșirii din ring
  if (lineLeft || lineRight) {
    // Frânare și retragere rapidă
    setMotors(-200, -200);
    delay(300);
    // Pivotare pentru a reveni în centru
    if (lineLeft) {
      setMotors(200, -200); // Rotește dreapta
    } else {
      setMotors(-200, 200); // Rotește stânga
    }
    delay(250);
  }
  // Prioritatea 2: Urmărirea și atacarea inamicului
  else if (!enemyFrontLeft || !enemyFrontRight) {
    // Inamicul este în față, aplică cuplu maxim
    setMotors(255, 255);
  }
  else if (!enemyLeft) {
    // Inamicul este pe flancul stâng, pivotare spre stânga
    setMotors(-150, 150);
  }
  else if (!enemyRight) {
    // Inamicul este pe flancul drept, pivotare spre dreapta
    setMotors(150, -150);
  }
  // Prioritatea 3: Rutina de căutare
  else {
    // Rotație pe loc pentru a scana perimetrul (Search state)
    setMotors(120, -120);
  }
}

// Funcție pentru controlul driver-ului H-Bridge
void setMotors(int leftSpeed, int rightSpeed) {
  // Control Motor Stânga
  if (leftSpeed >= 0) {
    digitalWrite(AIN1, HIGH);
    digitalWrite(AIN2, LOW);
    analogWrite(PWMA, leftSpeed);
  } else {
    digitalWrite(AIN1, LOW);
    digitalWrite(AIN2, HIGH);
    analogWrite(PWMA, -leftSpeed); // Valoare absolută pentru PWM
  }

  // Control Motor Dreapta
  if (rightSpeed >= 0) {
    digitalWrite(BIN1, HIGH);
    digitalWrite(BIN2, LOW);
    analogWrite(PWMB, rightSpeed);
  } else {
    digitalWrite(BIN1, LOW);
    digitalWrite(BIN2, HIGH);
    analogWrite(PWMB, -rightSpeed);
  }
}
