#include "BrazoRobotico.h"

BrazoRobotico::BrazoRobotico(int pBase, int pHombro, int pCodo, int pPinza) {
    pinBase = pBase;
    pinHombro = pHombro;
    pinCodo = pCodo;
    pinPinza = pPinza;

    // Posición inicial por defecto (Home)
    posBase = 90;
    posHombro = 90;
    posCodo = 90;
    posPinza = 90;
}

void BrazoRobotico::inicializar() {
    // Asignar los 4 timers PWM por hardware de la ESP32
    ESP32PWM::allocateTimer(0);
    ESP32PWM::allocateTimer(1);
    ESP32PWM::allocateTimer(2);
    ESP32PWM::allocateTimer(3);

    // Frecuencia estándar de 50Hz para servomotores
    servoBase.setPeriodHertz(50);
    servoHombro.setPeriodHertz(50);
    servoCodo.setPeriodHertz(50);
    servoPinza.setPeriodHertz(50);

    // Conectar pines con rango de pulso completo
    servoBase.attach(pinBase, PULSO_MIN, PULSO_MAX);
    servoHombro.attach(pinHombro, PULSO_MIN, PULSO_MAX);
    servoCodo.attach(pinCodo, PULSO_MIN, PULSO_MAX);
    servoPinza.attach(pinPinza, PULSO_MIN, PULSO_MAX);

    // Posicionar en Home al encender
    servoBase.write(posBase);
    servoHombro.write(posHombro);
    servoCodo.write(posCodo);
    servoPinza.write(posPinza);
}

void BrazoRobotico::interpolarServo(Servo &servo, int &posActual, int posObjetivo, int retardoMs) {
    while (posActual != posObjetivo) {
        if (posActual < posObjetivo) {
            posActual++;
        } else {
            posActual--;
        }
        servo.write(posActual);
        delay(retardoMs);
    }
}

void BrazoRobotico::moverBase(int angulo, int retardoMs) {
    int objetivo = constrain(angulo, MIN_BASE, MAX_BASE);
    interpolarServo(servoBase, posBase, objetivo, retardoMs);
}

void BrazoRobotico::moverHombro(int angulo, int retardoMs) {
    int objetivo = constrain(angulo, MIN_HOMBRO, MAX_HOMBRO);
    interpolarServo(servoHombro, posHombro, objetivo, retardoMs);
}

void BrazoRobotico::moverCodo(int angulo, int retardoMs) {
    int objetivo = constrain(angulo, MIN_CODO, MAX_CODO);
    interpolarServo(servoCodo, posCodo, objetivo, retardoMs);
}

void BrazoRobotico::moverPinza(int angulo, int retardoMs) {
    int objetivo = constrain(angulo, MIN_PINZA, MAX_PINZA);
    interpolarServo(servoPinza, posPinza, objetivo, retardoMs);
}

void BrazoRobotico::moverArticulaciones(int qBase, int qHombro, int qCodo, int qPinza, int retardoMs) {
    moverBase(qBase, retardoMs);
    moverHombro(qHombro, retardoMs);
    moverCodo(qCodo, retardoMs);
    moverPinza(qPinza, retardoMs);
}

void BrazoRobotico::irAHome(int retardoMs) {
    Serial.println("[INFO] Regresando a posicion Home (90, 90, 90, 90)...");
    moverHombro(90, retardoMs);
    moverCodo(90, retardoMs);
    moverBase(90, retardoMs);
    moverPinza(90, retardoMs);
    imprimirEstado();
}

void BrazoRobotico::ejecutarRutinaPickAndPlace() {
    Serial.println("\n--- INICIANDO RUTINA PICK & PLACE ---");

    Serial.println("Paso 1: Posicionando sobre zona de recoleccion...");
    moverPinza(105, 10);  // Abrir pinza
    moverBase(45, 15);    // Girar hacia el objeto
    moverHombro(125, 20); // Bajar hombro
    moverCodo(65, 20);    // Extender codo
    delay(400);

    Serial.println("Paso 2: Sujetando objeto...");
    moverPinza(35, 15);   // Cerrar pinza con firmeza
    delay(500);

    Serial.println("Paso 3: Elevando y trasladando a zona de entrega...");
    moverHombro(80, 20);  // Subir brazo para no arrastrar objeto
    moverCodo(90, 20);
    moverBase(140, 15);   // Girar al otro extremo
    delay(400);

    Serial.println("Paso 4: Bajando y soltando objeto...");
    moverHombro(115, 20);
    moverCodo(70, 20);
    moverPinza(105, 10);  // Abrir pinza
    delay(400);

    Serial.println("Paso 5: Retornando a Home...");
    irAHome(15);
    Serial.println("--- RUTINA FINALIZADA ---\n");
}

void BrazoRobotico::imprimirEstado() {
    Serial.printf("[TELEMETRIA] Base: %d° | Hombro: %d° | Codo: %d° | Pinza: %d°\n",
                  posBase, posHombro, posCodo, posPinza);
}