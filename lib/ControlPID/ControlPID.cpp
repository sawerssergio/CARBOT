#include "ControlPID.h"
#include <Arduino.h> // Para millis()

ControlPID::ControlPID(float _kp, float _ki, float _kd, float _min, float _max) {
    kp = _kp;
    ki = _ki;
    kd = _kd;
    salidaMin = _min;
    salidaMax = _max;
    
    errorPrevio = 0;
    integral = 0;
    tiempoPrevio = millis();
}

void ControlPID::reiniciar() {
    errorPrevio = 0;
    integral = 0;
    tiempoPrevio = millis();
}

void ControlPID::sintonizar(float _kp, float _ki, float _kd) {
    kp = _kp;
    ki = _ki;
    kd = _kd;
}

float ControlPID::calcular(float referencia, float medicionActual) {
    unsigned long tiempoActual = millis();
    float dt = (tiempoActual - tiempoPrevio) / 1000.0; // Delta tiempo en segundos
    
    if (dt <= 0) return 0; // Evitar división por cero o llamadas muy rápidas

    float error = referencia - medicionActual;
    
    // Término Proporcional
    float P = kp * error;
    
    // Término Integral
    integral += error * dt;
    float I = ki * integral;
    
    // Término Derivativo
    float derivada = (error - errorPrevio) / dt;
    float D = kd * derivada;
    
    // Calcular Salida Total
    float salida = P + I + D;
    
    // Limitar salida (Anti-windup simple)
    if (salida > salidaMax) {
        salida = salidaMax;
        // Anti-windup: evitar que la integral crezca indefinidamente si ya saturamos
        integral -= error * dt; 
    } else if (salida < salidaMin) {
        salida = salidaMin;
        integral -= error * dt;
    }
    
    errorPrevio = error;
    tiempoPrevio = tiempoActual;
    
    return salida;
}
