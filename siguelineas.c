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
#define VALOR_NEUTRO       0
#define VALOR_AVANCE_IZQ   6
#define VALOR_AVANCE_DER   24
#define VALOR_ATRAS_IZQ    0
#define VALOR_ATRAS_DER    0

#define UMBRAL_LINEA       250 // Para CNY70
#define UMBRAL_OBSTACULO   400 // Para GP2xx

void setup() {
    wiringPiSetup();
    wiringPiSPISetup(SPI_CHANNEL, 1000000);
    softPwmCreate(MOTOR_IZQ_PIN, 0, RANGO_PWM);
    softPwmCreate(MOTOR_DER_PIN, 0, RANGO_PWM);
}

int analogReadMCP3008(int analogChannel) {
    unsigned char buffer[3] = {1};
    buffer[1] = (CHAN_CONFIG_SINGLE + analogChannel) << 4;
    wiringPiSPIDataRW(SPI_CHANNEL, buffer, 3);
    return ((buffer[1] & 3) << 8) + buffer[2];
}

void moverMotores(int velIzq, int velDer) {
    softPwmWrite(MOTOR_IZQ_PIN, velIzq);
    softPwmWrite(MOTOR_DER_PIN, velDer);
}

int main() {
    setup();
    printf("Iniciando Siguelineas con deteccion de entorno...\n");

    while(1) {
        // 1. Leer sensores de obstáculos (Canales 0 y 1)
        int obsIzq = analogReadMCP3008(0);
        int obsDer = analogReadMCP3008(1);

        // Si hay un obstáculo, el robot se detiene y espera
        if (obsIzq > UMBRAL_OBSTACULO || obsDer > UMBRAL_OBSTACULO) {
            moverMotores(VALOR_NEUTRO, VALOR_NEUTRO);
            delay(100);
            continue; // Vuelve al inicio del bucle sin ejecutar el siguelíneas
        }

        // 2. Si no hay obstáculos, ejecuta lógica del siguelíneas (canales 2 y 7)
        int sensorIzq = analogReadMCP3008(2);
        int sensorDer = analogReadMCP3008(7);

        int lineaIzq = (sensorIzq > UMBRAL_LINEA) ? 1 : 0;  // si el valor es mayor sera 1, si no 0; 1= blanco 0= negro
        int lineaDer = (sensorDer > UMBRAL_LINEA) ? 1 : 0;

        if (lineaIzq == 1 && lineaDer == 1) {                   // blanco y blanco
            moverMotores(VALOR_AVANCE_IZQ, VALOR_AVANCE_DER);   // AVANZA
        }
        else if (lineaIzq == 0 && lineaDer == 1) {              // negro y blanco
            moverMotores(VALOR_AVANCE_IZQ, VALOR_ATRAS_DER);    // GIRA HACIA LA DERECHA
        }
        else if (lineaIzq == 1 && lineaDer == 0) {              // blanco y negro
            moverMotores(VALOR_ATRAS_IZQ, VALOR_AVANCE_DER);    // GIRA HACIA LA IZQUIERDA
        }
        else if (lineaIzq == 0 && lineaDer == 0) {              // negro y negro
            moverMotores(VALOR_ATRAS_IZQ, VALOR_ATRAS_DER);     // PARA
        }

        delay(50);
    }
    return 0;
}
