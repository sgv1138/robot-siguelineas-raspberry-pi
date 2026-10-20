#include <stdio.h>
#include <stdlib.h>
#include <wiringPi.h>
#include <wiringPiSPI.h>
#include <softPwm.h>

#define SPI_CHANNEL 0
#define CHAN_CONFIG_SINGLE 8
#define RANGO_PWM          100
#define MOTOR_IZQ_PIN      23
#define MOTOR_DER_PIN      1

// PINES MOTOR PASO A PASO
#define CLK    28
#define GIRO   29

#define UMBRAL_LINEA       250
#define UMBRAL_OBSTACULO   400 

// VALORES DE MOVIMIENTO
#define VALOR_ATRAS_DER    6
#define VALOR_ATRAS_IZQ    24
#define VALOR_AVANCE_DER   24
#define VALOR_AVANCE_IZQ   6

void setup() {
    wiringPiSetup();
    wiringPiSPISetup(SPI_CHANNEL, 1000000);
    softPwmCreate(MOTOR_IZQ_PIN, 0, RANGO_PWM);
    softPwmCreate(MOTOR_DER_PIN, 0, RANGO_PWM);
    pinMode(CLK, OUTPUT);
    pinMode(GIRO, OUTPUT);
}

int analogReadMCP3008(int analogChannel) {
    unsigned char buffer[3] = {1};
    buffer[1] = (CHAN_CONFIG_SINGLE + analogChannel) << 4;
    wiringPiSPIDataRW(SPI_CHANNEL, buffer, 3);
    return ((buffer[1] & 3) << 8) + buffer[2];
}

void maniobraObstaculo() {
    int f, i;
    printf("--- Iniciando maniobra de evasión ---\n");

    // 1. Ir hacia atrás durante 0,5 s
    printf("1. Yendo hacia atrás...\n");
    softPwmWrite(MOTOR_IZQ_PIN, VALOR_ATRAS_IZQ);
    softPwmWrite(MOTOR_DER_PIN, VALOR_ATRAS_DER);
    delay(500);

    // 2. Parar motores DC
    softPwmWrite(MOTOR_IZQ_PIN, 0);
    softPwmWrite(MOTOR_DER_PIN, 0);
    delay(100); // Pequeña pausa de estabilidad

    // 3. Rampa de aceleración del motor paso a paso (20 Hz -> 80 Hz)
    printf("2. Acelerando motor paso a paso...\n");
    digitalWrite(GIRO, HIGH);
    for (f = 20; f <= 80; f+=5) {
        float periodo = 1000.0 / f;
        int delay_pulso = (int)(periodo / 2.0);
        
        // Enviamos 5 pulsos por cada frecuencia para que la rampa sea visible
        for (i = 0; i < 5; i++) {
            digitalWrite(CLK, HIGH);
            delay(delay_pulso);
            digitalWrite(CLK, LOW);
            delay(delay_pulso);
        }
    }

    // 4. Ir hacia adelante durante 0,5 s
    printf("3. Yendo hacia adelante...\n");
    softPwmWrite(MOTOR_IZQ_PIN, VALOR_AVANCE_IZQ);
    softPwmWrite(MOTOR_DER_PIN, VALOR_AVANCE_DER);
    delay(500);
    
    printf("--- Maniobra completada ---\n");
}

int main() {
    setup();
    printf("Sistema listo. Esperando obstáculo...\n");

    while(1) {
        int obsIzq = analogReadMCP3008(0);
        int obsDer = analogReadMCP3008(1);

        if (obsIzq > UMBRAL_OBSTACULO || obsDer > UMBRAL_OBSTACULO) {
            // Si detecta algo, ejecuta la secuencia completa
            maniobraObstaculo();
        } 
        else {
            // Lógica normal de sigue-líneas
            int sensorIzq = analogReadMCP3008(2);
            int sensorDer = analogReadMCP3008(7);
            
            if (sensorIzq > UMBRAL_LINEA && sensorDer > UMBRAL_LINEA) {
                softPwmWrite(MOTOR_IZQ_PIN, VALOR_AVANCE_IZQ);
                softPwmWrite(MOTOR_DER_PIN, VALOR_AVANCE_DER);
            }
            else if (sensorIzq <= UMBRAL_LINEA && sensorDer > UMBRAL_LINEA) {
                softPwmWrite(MOTOR_IZQ_PIN, 0);
                softPwmWrite(MOTOR_DER_PIN, VALOR_AVANCE_DER);
            }
            else if (sensorIzq > UMBRAL_LINEA && sensorDer <= UMBRAL_LINEA) {
                softPwmWrite(MOTOR_IZQ_PIN, VALOR_AVANCE_IZQ);
                softPwmWrite(MOTOR_DER_PIN, 0);
            }
            else {
                softPwmWrite(MOTOR_IZQ_PIN, 0);
                softPwmWrite(MOTOR_DER_PIN, 0);
            }
            delay(20); 
        }
    }
    return 0;
}
