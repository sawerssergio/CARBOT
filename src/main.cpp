#include <Arduino.h>
#include "MotorCC.h"
#include "ControlPID.h"

// --- Definición de Pines ---
// Ajusta estos pines según tus conexiones reales en el ESP32
const int PIN_MOTOR_PWM = 25;  // Pin ENA del driver L298N
const int PIN_MOTOR_DIR1 = 26; // Pin IN1
const int PIN_MOTOR_DIR2 = 27; // Pin IN2

// Encoder (Simulado para el ejemplo si no tienes uno conectado)
// Si tienes encoder, conecta las fases A y B a pines que soporten interrupción
const int PIN_ENCODER_A = 34; // Solo entrada
const int PIN_ENCODER_B = 35; // Solo entrada

// --- Objetos Globales ---
// Canal PWM 0, Frecuencia 20kHz, Resolución 8 bits
MotorCC motor1(PIN_MOTOR_PWM, PIN_MOTOR_DIR1, PIN_MOTOR_DIR2, 0, 20000, 8);

// PID: kp=1.0, ki=0.1, kd=0.05, SalidaMin=-255, SalidaMax=255
ControlPID pidVelocidad(2.0, 5.0, 0.1, -255, 255);

// --- Variables del Sistema ---
volatile long cuentasEncoder = 0; // 'volatile' porque se usa en interrupción
unsigned long tiempoUltimaMedicion = 0;
const int INTERVALO_PID = 50; // Calcular PID cada 50ms

// Velocidad deseada (Setpoint) en cuentas por segundo (o RPM según calibración)
float velocidadObjetivo = 0; 

// --- Interrupciones ---
void IRAM_ATTR interrupcionEncoder() {
    // Lectura simple de cuadratura
    if (digitalRead(PIN_ENCODER_B) == LOW) {
        cuentasEncoder++;
    } else {
        cuentasEncoder--;
    }
}

void setup() {
    Serial.begin(115200);
    Serial.println("Iniciando Sistema de Control CARBOT-ANT...");

    // Iniciar Motor
    motor1.iniciar();

    // Configurar Encoder
    pinMode(PIN_ENCODER_A, INPUT);
    pinMode(PIN_ENCODER_B, INPUT);
    attachInterrupt(digitalPinToInterrupt(PIN_ENCODER_A), interrupcionEncoder, RISING);

    Serial.println("Sistema Listo. Escribe una velocidad (-255 a 255) en el monitor serie.");
}

void loop() {
    // 1. Leer comandos del usuario por puerto serie
    if (Serial.available() > 0) {
        // Formato esperado: un número entero
        // Ejemplo: "100" para velocidad 100, "-50" para reversa
        float nuevoObjetivo = Serial.parseFloat();
        if (Serial.read() == '\n') { // Consumir el salto de línea si existe
            velocidadObjetivo = nuevoObjetivo;
            Serial.print("Nueva Velocidad Objetivo: ");
            Serial.println(velocidadObjetivo);
        }
    }

    // 2. Bucle de Control (Se ejecuta cada INTERVALO_PID milisegundos)
    if (millis() - tiempoUltimaMedicion >= INTERVALO_PID) {
        // A. Calcular velocidad real (Estimación simple)
        // Nota: En un sistema real, mejor medir deltaCuentas / deltaTiempo
        // Aquí reiniciamos cuentas para simplificar el ejemplo de velocidad instántanea
        long cuentasActuales = cuentasEncoder;
        cuentasEncoder = 0; // Reset para medir en el siguiente intervalo
        
        // Convertir cuentas a "Velocidad" (unidades arbitraris por intervalo)
        // Para RPM reales necesitarías: (cuentas * 60000) / (PPR * INTERVALO_PID)
        float velocidadMida = (float)cuentasActuales; 
        
        // B. Calcular PID
        // Si NO tienes encoder, el PID no funcionará bien porque velocidadMida será 0.
        // En ese caso, para probar solo el motor, comenta la linea del PID y usa:
        // float salidaControl = velocidadObjetivo; 
        
        float salidaControl = pidVelocidad.calcular(velocidadObjetivo, velocidadMida);

        // C. Aplicar al Motor
        motor1.fijarVelocidad((int)salidaControl);

        // D. Debug (Telemetría para ver en Serial Plotter)
        Serial.print("Obj:");
        Serial.print(velocidadObjetivo);
        Serial.print(" Real:");
        Serial.print(velocidadMida);
        Serial.print(" PWM:");
        Serial.println(salidaControl);

        tiempoUltimaMedicion = millis();
    }
}
