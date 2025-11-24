#include "BluetoothSerial.h"
BluetoothSerial BT;

// ===== Pines ESP32 =====
int IN1 = 25;   // Motor izquierdo avance
int IN2 = 26;   // Motor izquierdo retroceso
int ENA = 32;   // PWM motor izquierdo

int IN3 = 27;   // Motor derecho avance
int IN4 = 14;   // Motor derecho retroceso
int ENB = 33;   // PWM motor derecho

int pwmIzq = 0;       // Velocidad actual motor izquierdo
int pwmDer = 0;       // Velocidad actual motor derecho
int pwmMax = 255;     // Máximo PWM

// ==================== Objetivos ====================
int targetIzq = 0;    
int targetDer = 0;    

// Configuración de la rampa
int stepMotor = 5;      
unsigned long rampInterval = 10; // ms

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
}

void loop() {
  // Leer comandos del Bluetooth
  if (BT.available()) {
    char cmd = BT.read();
    Serial.println(cmd);

    switch (cmd) {
      case 'F': adelante(); break;
      case 'B': atras(); break;
      case 'R': derecha(); break;
      case 'L': izquierda(); break;
      case 'S': StopMotores(); break;
    }
  }

  // ==================== Rampa Izquierdo ====================
  static unsigned long lastRampIzq = 0;
  if (millis() - lastRampIzq >= rampInterval) {
    lastRampIzq = millis();

    if (pwmIzq < targetIzq) {
      pwmIzq += stepMotor;
      if (pwmIzq > targetIzq) pwmIzq = targetIzq;
    } else if (pwmIzq > targetIzq) {
      pwmIzq -= stepMotor;
      if (pwmIzq < targetIzq) pwmIzq = targetIzq;
    }

    analogWrite(ENA, pwmIzq);

    if (pwmIzq == 0) {
      digitalWrite(IN1, LOW);
      digitalWrite(IN2, LOW);
    }
  }

  // ==================== Rampa Derecho ====================
  static unsigned long lastRampDer = 0;
  if (millis() - lastRampDer >= rampInterval) {
    lastRampDer = millis();

    if (pwmDer < targetDer) {
      pwmDer += stepMotor;
      if (pwmDer > targetDer) pwmDer = targetDer;
    } else if (pwmDer > targetDer) {
      pwmDer -= stepMotor;
      if (pwmDer < targetDer) pwmDer = targetDer;
    }

    analogWrite(ENB, pwmDer);

    if (pwmDer == 0) {
      digitalWrite(IN3, LOW);
      digitalWrite(IN4, LOW);
    }
  }
}

// ==================== FUNCIONES ====================
void adelante() {
  // Ambos motores hacia adelante
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  targetIzq = pwmMax;
  targetDer = pwmMax;
}

void atras() {
  // Ambos motores hacia atrás
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  targetIzq = pwmMax;
  targetDer = pwmMax;
}

void StopMotores() {
  targetIzq = 0;
  targetDer = 0;
}

void derecha() {
  // Solo motor izquierdo avanza
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  targetIzq = pwmMax;
  targetDer = 0;
}

void izquierda() {
  // Solo motor derecho avanza
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  targetDer = pwmMax;
  targetIzq = 0;
}

