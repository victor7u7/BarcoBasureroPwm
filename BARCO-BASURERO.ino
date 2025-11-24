#include "BluetoothSerial.h"
BluetoothSerial BT;

// ===== Pines ESP32 =====
int IN1 = 25;   // Motor principal avance
int IN2 = 26;   // Motor principal avance
int ENA = 32;   // Control de velocidad para los motores de avance
int IN3 = 27;   // Banda control
int IN4 = 14;   // Banda control
int ENB = 33;   // Control de velocidad banda

int pwmMotor = 0;       // Velocidad actual motor
int pwmBanda = 0;       // Velocidad actual banda
int pwmMax = 250;       // Máximo PWM

// ==================== Objetivos ====================
int targetMotor = 0;    // PWM objetivo motor
int targetBanda = 0;    // PWM objetivo banda

// Configuración de la rampa
int stepMotor = 1;      
unsigned long rampMotorInterval = 10; // ms
int stepBanda = 1;
unsigned long rampBandaInterval = 5; // ms

void setup() {
  Serial.begin(9600);
  BT.begin("BarcoBasurero");

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENA, OUTPUT);

  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENB, OUTPUT);

  StopMotores();
  bandaDesactivada();
}

void loop() {
  // Leer comandos del Bluetooth
  if (BT.available()) {
    char cmd = BT.read();
    Serial.println(cmd);

    switch (cmd) {
      case 'F': adelante(); break;
      case 'B': atras(); break;
      case 'S': StopMotores(); break;
      case 'X': bandaActiva(); break;
      case 'x': bandaDesactivada(); break;
    }
  }

  // ==================== Rampa Motor ====================
  static unsigned long lastMotorRamp = 0;
  if (millis() - lastMotorRamp >= rampMotorInterval) {
    lastMotorRamp = millis();

    if (pwmMotor < targetMotor) {
      pwmMotor += stepMotor;
      if (pwmMotor > targetMotor) pwmMotor = targetMotor;
    } 
    else if (pwmMotor > targetMotor) {
      pwmMotor -= stepMotor;
      if (pwmMotor < targetMotor) pwmMotor = targetMotor;
    }

    analogWrite(ENA, pwmMotor);

    // Apaga pines si pwmMotor llegó a 0
    if (pwmMotor == 0) {
      digitalWrite(IN1, LOW);
      digitalWrite(IN2, LOW);
    }
  }

  // ==================== Rampa Banda ====================
  static unsigned long lastBandaRamp = 0;
  if (millis() - lastBandaRamp >= rampBandaInterval) {
    lastBandaRamp = millis();

    if (pwmBanda < targetBanda) {
      pwmBanda += stepBanda;
      if (pwmBanda > targetBanda) pwmBanda = targetBanda;
    } 
    else if (pwmBanda > targetBanda) {
      pwmBanda -= stepBanda;
      if (pwmBanda < targetBanda) pwmBanda = targetBanda;
    }

    analogWrite(ENB, pwmBanda);

    // Apaga pines si pwmBanda llegó a 0
    if (pwmBanda == 0) {
      digitalWrite(IN3, LOW);
      digitalWrite(IN4, LOW);
    }
  }
}

// ==================== FUNCIONES ====================
void adelante() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  targetMotor = pwmMax;   // objetivo al máximo
}

void atras() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  targetMotor = pwmMax;   // objetivo al máximo
}

void StopMotores() {
  targetMotor = 0;        // la rampa bajará poco a poco
}

void bandaActiva() {
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  targetBanda = pwmMax;   // objetivo al máximo
}

void bandaDesactivada() {
  targetBanda = 0;        // la rampa bajará poco a poco
}

