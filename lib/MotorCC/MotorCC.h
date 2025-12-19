#ifndef MOTOR_CC_H
#define MOTOR_CC_H

#include <Arduino.h>

class MotorCC {
private:
    int pinPWM;
    int pinDir1;
    int pinDir2;
    int canalPWM;
    int resolucion;
    int frecuencia;

public:
    // Constructor
    MotorCC(int pinPWM, int pinDir1, int pinDir2, int canal, int freq = 5000, int res = 8);

    // Inicializar pines y PWM
    void iniciar();

    // Establecer velocidad (-255 a 255 si es 8 bits)
    void fijarVelocidad(int velocidad);

    // Detener motor
    void detener();
};

#endif
