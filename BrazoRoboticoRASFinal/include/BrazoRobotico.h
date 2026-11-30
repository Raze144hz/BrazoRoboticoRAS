#ifndef BRAZO_ROBOTICO_H
#define BRAZO_ROBOTICO_H

#include <Arduino.h>
#include <ESP32Servo.h>

class BrazoRobotico {
private:
    Servo servoBase;
    Servo servoHombro;
    Servo servoCodo;
    Servo servoPinza;

    // Pines GPIO de la ESP32
    int pinBase, pinHombro, pinCodo, pinPinza;

    // Posiciones actuales en grados
    int posBase, posHombro, posCodo, posPinza;

    // Límites mecánicos de seguridad, Ajustar según chasis físico
    const int MIN_BASE = 0,   MAX_BASE = 180;
    const int MIN_HOMBRO = 20, MAX_HOMBRO = 160;
    const int MIN_CODO = 30,   MAX_CODO = 150;
    const int MIN_PINZA = 30,  MAX_PINZA = 110; // 30 = cerrada, 110 = abierta

    // Ancho de pulso en microsegundos para servos tipos: SG90 / MG996R
    const int PULSO_MIN = 500;
    const int PULSO_MAX = 2400;

    // Método interno para interpolar movimiento suave
    void interpolarServo(Servo &servo, int &posActual, int posObjetivo, int retardoMs);

public:
    // Constructor
    BrazoRobotico(int pBase, int pHombro, int pCodo, int pPinza);

    // Métodos principales
    void inicializar();
    void irAHome(int retardoMs = 15);
    
    // Movimientos individuales seguros (con constrain)
    void moverBase(int angulo, int retardoMs = 15);
    void moverHombro(int angulo, int retardoMs = 15);
    void moverCodo(int angulo, int retardoMs = 15);
    void moverPinza(int angulo, int retardoMs = 10);

    // Movimiento coordinado por cinemática directa (q1, q2, q3, q4)
    void moverArticulaciones(int qBase, int qHombro, int qCodo, int qPinza, int retardoMs = 15);

    // Rutina automática demostrativa (Pick and Place)
    void ejecutarRutinaPickAndPlace();

    // Reporte de telemetría por Serial
    void imprimirEstado();
};

#endif