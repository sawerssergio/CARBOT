#include "MotorCC.h"

MotorCC::MotorCC(int _pinPWM, int _pinDir1, int _pinDir2, int _canal, int _freq, int _res) {
    pinPWM = _pinPWM;
    pinDir1 = _pinDir1;
    pinDir2 = _pinDir2;
    canalPWM = _canal;
    frecuencia = _freq;
    resolucion = _res;
}

void MotorCC::iniciar() {
    pinMode(pinDir1, OUTPUT);
    pinMode(pinDir2, OUTPUT);
    
    // Configuración de PWM para ESP32 (API antigua ledc)
    // Nota: Si usas ESP32 Arduino Core 3.0+, la API ha cambiado a ledcAttach.
    // Usaremos la convención estándar compatible v2.x por ahora.
    ledcSetup(canalPWM, frecuencia, resolucion);
    ledcAttachPin(pinPWM, canalPWM);
}

void MotorCC::fijarVelocidad(int velocidad) {
    // Limitar la velocidad al rango de resolución 
    // Para 8 bits: -255 a 255
    int maxValor = (1 << resolucion) - 1; 

    if (velocidad > maxValor) velocidad = maxValor;
    if (velocidad < -maxValor) velocidad = -maxValor;

    if (velocidad > 0) {
        // Giro hacia adelante
        digitalWrite(pinDir1, HIGH);
        digitalWrite(pinDir2, LOW);
        ledcWrite(canalPWM, velocidad);
    } else if (velocidad < 0) {
        // Giro hacia atrás
        digitalWrite(pinDir1, LOW);
        digitalWrite(pinDir2, HIGH);
        ledcWrite(canalPWM, abs(velocidad));
    } else {
        detener();
    }
}

void MotorCC::detener() {
    digitalWrite(pinDir1, LOW);
    digitalWrite(pinDir2, LOW);
    ledcWrite(canalPWM, 0);
}
