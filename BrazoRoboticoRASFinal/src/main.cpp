#include <Arduino.h>
#include "BrazoRobotico.h"

// Pines GPIO asignados en la ESP32: Base(13), Hombro(12), Codo(14), Pinza(27)
BrazoRobotico brazo(13, 12, 14, 27);

void mostrarMenu() {
    Serial.println("\n================================================");
    Serial.println("   CONTROL BRAZO ROBOTICO 4-DOFkit - IEEE RAS      ");
    Serial.println("   Autores: David ANdres Galindo, Miguel Angel Lopez");
    Serial.println("================================================");
    Serial.println("Comandos disponibles por Monitor Serie:");
    Serial.println("  B<angulo> -> Mover Base   (ej: B120)");
    Serial.println("  H<angulo> -> Mover Hombro (ej: H100)");
    Serial.println("  C<angulo> -> Mover Codo   (ej: C60)");
    Serial.println("  P<angulo> -> Mover Pinza  (ej: P35 cierra, P105 abre)");
    Serial.println("  M<b,h,c,p>-> Mover todo   (ej: M90,120,60,40)");
    Serial.println("  R         -> Ejecutar rutina Pick & Place");
    Serial.println("  O         -> Ir a posicion Home (90°)");
    Serial.println("  S         -> Ver estado actual (Telemetria)");
    Serial.println("  ?         -> Mostrar este menu");
    Serial.println("================================================\n");
}

void procesarComandoSerial(String linea) {
    linea.trim();
    if (linea.length() == 0) return;

    char comando = toupper(linea.charAt(0));
    String argumentos = linea.substring(1);

    switch (comando) {
        case 'B':
            brazo.moverBase(argumentos.toInt());
            brazo.imprimirEstado();
            break;
        case 'H':
            brazo.moverHombro(argumentos.toInt());
            brazo.imprimirEstado();
            break;
        case 'C':
            brazo.moverCodo(argumentos.toInt());
            brazo.imprimirEstado();
            break;
        case 'P':
            brazo.moverPinza(argumentos.toInt());
            brazo.imprimirEstado();
            break;
        case 'M': {
            // Formato esperado: M90,110,70,40
            int q1, q2, q3, q4;
            if (sscanf(argumentos.c_str(), "%d,%d,%d,%d", &q1, &q2, &q3, &q4) == 4) {
                Serial.printf("[CMD] Moviendo a vector (%d, %d, %d, %d)...\n", q1, q2, q3, q4);
                brazo.moverArticulaciones(q1, q2, q3, q4);
                brazo.imprimirEstado();
            } else {
                Serial.println("[ERROR] Formato invalido. Usa: M<base>,<hombro>,<codo>,<pinza> (ej. M90,120,60,40)");
            }
            break;
        }
        case 'R':
            brazo.ejecutarRutinaPickAndPlace();
            break;
        case 'O':
            brazo.irAHome();
            break;
        case 'S':
            brazo.imprimirEstado();
            break;
        case '?':
            mostrarMenu();
            break;
        default:
            Serial.println("[ERROR] Comando no reconocido. Envia '?' para ver la lista.");
            break;
    }
}

void setup() {
    Serial.begin(115200);
    delay(1000);
    
    brazo.inicializar();
    mostrarMenu();
    brazo.imprimirEstado();
}

void loop() {
    // Lectura del puerto serie
    if (Serial.available() > 0) {
        String entrada = Serial.readStringUntil('\n');
        procesarComandoSerial(entrada);
    }
}