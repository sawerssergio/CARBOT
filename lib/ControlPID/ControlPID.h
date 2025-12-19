#ifndef CONTROL_PID_H
#define CONTROL_PID_H

class ControlPID {
private:
    float kp; // Ganancia Proporcional
    float ki; // Ganancia Integral
    float kd; // Ganancia Derivativa
    
    float errorPrevio;
    float integral;
    float tiempoPrevio; // Para calcular deltaT

    float salidaMin;
    float salidaMax;

public:
    ControlPID(float _kp, float _ki, float _kd, float _min, float _max);
    
    // Método principal para calcular la salida
    float calcular(float referencia, float medicionActual);
    
    // Reiniciar variables internas
    void reiniciar();
    
    // Actualizar ganancias en tiempo real
    void sintonizar(float _kp, float _ki, float _kd);
};

#endif
