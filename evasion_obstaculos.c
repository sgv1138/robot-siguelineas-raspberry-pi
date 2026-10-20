#include <stdio.h>
#include <stdlib.h>
#include <wiringPi.h>
#include <wiringPiSPI.h>
#include <softPwm.h>

// Configuración de Pines y ADC
#define RANGE         100
#define PIN_DER       1    // Motor Derecho
#define PIN_IZQ       23   // Motor Izquierdo
#define SPI_CHAN      0    // Canal CE0 del SPI
#define CHAN_IZQ      1    // Sensor IR izquierdo (GP2Y0A41SK0F) en CH1 del MCP3008
#define CHAN_DER      2    // Sensor IR derecho (GP2Y0A41SK0F) en CH2 del MCP3008

// Umbral obtenido en la calibración (media/calibracion_gp2y0a41.png): 15 cm es aprox 220-270. 
// Si el valor sube, el objeto está más cerca.
#define UMBRAL_15CM   250 

// Lectura de un canal del MCP3008 por SPI
int readADC(int channel) {
    unsigned char buffer[3];
    buffer[0] = 1;                            // Start bit
    buffer[1] = (8 + channel) << 4;           // Single-ended
    buffer[2] = 0;
    wiringPiSPIDataRW(SPI_CHAN, buffer, 3);
    return ((buffer[1] & 3) << 8) + buffer[2]; // Valor 0-1023
}

void detener() {
    softPwmWrite(PIN_DER, 0);
    softPwmWrite(PIN_IZQ, 0);
}

void avanzar() {
    // Mismos valores PWM que movimiento_recto.c
    softPwmWrite(PIN_DER, 24); 
    softPwmWrite(PIN_IZQ, 6);
}

void girarIzquierda() {
    softPwmWrite(PIN_DER, 24);
    softPwmWrite(PIN_IZQ, 0);
}

void girarDerecha() {
    softPwmWrite(PIN_DER, 0);
    softPwmWrite(PIN_IZQ, 6);
}

void retroceder() {
    // Nota: Esto depende de si tu puente H permite reversa con un solo pin PWM.
    // Si no, esto simplemente detendrá el robot como precaución.
    softPwmWrite(PIN_DER, 0);
    softPwmWrite(PIN_IZQ, 0);
    printf("¡Obstáculo total! Retrocediendo...\n");
}

int main(void) {
    if (wiringPiSetup() == -1) return 1;
    if (wiringPiSPISetup(SPI_CHAN, 1000000) < 0) return 1;

    softPwmCreate(PIN_DER, 0, RANGE);
    softPwmCreate(PIN_IZQ, 0, RANGE);

    printf("Robot Iniciado. Control por IR activo.\n");

    while (1) {
        int valIzq = readADC(CHAN_IZQ);
        int valDer = readADC(CHAN_DER);

        // Lógica de decisión
        if (valIzq < UMBRAL_15CM && valDer < UMBRAL_15CM) {
            // Camino despejado
            avanzar();
        } 
        else if (valIzq >= UMBRAL_15CM && valDer >= UMBRAL_15CM) {
            // Obstáculo en ambos lados
            retroceder();
        } 
        else if (valIzq >= UMBRAL_15CM) {
            // Obstáculo a la izquierda, girar a la derecha
            girarDerecha();
        } 
        else if (valDer >= UMBRAL_15CM) {
            // Obstáculo a la derecha, girar a la izquierda
            girarIzquierda();
        }

        delay(100); // Pequeña pausa para estabilidad
    }

    return 0;
}

