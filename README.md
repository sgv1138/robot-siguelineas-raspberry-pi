# Robot siguelíneas con Raspberry Pi

Robot móvil diseñado, montado y programado desde cero en la asignatura de **Robótica** del Grado en Ingeniería Electrónica de Comunicaciones (Universidad Complutense de Madrid, curso 2025-26). El robot sigue una línea negra, detecta obstáculos con sensores infrarrojos y, en la prueba de torneo, revienta un globo con una lanceta movida por un motor paso a paso.

Incluye además la programación de un brazo robótico industrial (Dobot Magician) en lenguaje ACL.

<p align="center">
  <img src="media/siguelineas.gif" width="260" alt="Robot recorriendo el circuito siguelíneas">
  &nbsp;&nbsp;
  <img src="media/torneo_globo.gif" width="260" alt="Robot detectando y reventando el globo">
</p>
<p align="center"><em>Izquierda: prueba siguelíneas. Derecha: prueba de torneo (detección y explosión del globo).</em></p>

## Hardware

| Componente | Uso |
|---|---|
| Raspberry Pi 2 | Control del robot (C + wiringPi) |
| MCP3008 (ADC 10 bits, SPI) | Lectura de los sensores analógicos |
| 2 × CNY70 | Detección de la línea negra en el suelo |
| 2 × Sharp GP2Y0A41SK0F | Detección de obstáculos / globo (4–30 cm) |
| 2 × servos de rotación continua | Tracción, controlados por PWM software |
| Motor paso a paso + driver | Lanceta horizontal de 20 cm para reventar el globo |
| 2 × powerbank | Alimentación de la Raspberry y de motores/sensores |

<p align="center">
  <img src="media/robot_frontal.jpg" width="300" alt="Vista frontal del robot">
  <img src="media/robot_superior.jpg" width="300" alt="Vista superior del robot">
</p>

<p align="center"><img src="media/robots_competicion.jpg" width="500" alt="Robots preparados para la competición"></p>

## Programas

| Archivo | Qué hace |
|---|---|
| [`src/movimiento_recto.c`](src/movimiento_recto.c) | Calibración de los servos para que el robot avance en línea recta |
| [`src/evasion_obstaculos.c`](src/evasion_obstaculos.c) | Avanza y gira para esquivar obstáculos detectados a menos de ~15 cm |
| [`src/siguelineas.c`](src/siguelineas.c) | Sigue la línea con los CNY70 y se detiene si hay un obstáculo delante |
| [`src/torneo_globo.c`](src/torneo_globo.c) | Siguelíneas + maniobra de ataque: retrocede, acelera el motor paso a paso y embiste el globo |

### Lógica del siguelíneas

Cada CNY70 se lee por un canal del MCP3008 y se compara con un umbral (250) para saber si ve blanco o negro:

| Izquierdo | Derecho | Acción |
|---|---|---|
| blanco | blanco | avanzar |
| negro | blanco | corregir: se para una rueda y el robot gira para volver a la línea |
| blanco | negro | corregir hacia el otro lado |
| negro | negro | parar |

Antes de cada decisión se leen los dos sensores Sharp; si alguno supera el umbral de obstáculo (400), se interrumpe el siguelíneas.

### Calibración del sensor de distancia

La respuesta del GP2Y0A41SK0F no es lineal, así que se midió el valor del ADC a distintas distancias para fijar los umbrales:

<p align="center"><img src="media/calibracion_gp2y0a41.png" width="520" alt="Curva de calibración del sensor Sharp"></p>

## Compilar y ejecutar

En la Raspberry Pi, con [wiringPi](https://github.com/WiringPi/WiringPi) instalado y SPI activado (`sudo raspi-config` → Interface Options → SPI):

```bash
make                 # compila todos los programas en bin/
sudo ./bin/siguelineas
```

Pines (numeración wiringPi): servo izquierdo 23, servo derecho 1, motor paso a paso CLK 28 / dirección 29. Sensores en el MCP3008: Sharp en los canales 0 y 1, CNY70 en los canales 2 y 7.

## Brazo robótico Dobot Magician

Programa en ACL ([`brazo-dobot/transporte_cubo.acl`](brazo-dobot/transporte_cubo.acl)) para que el brazo recoja un cubo y lo deposite en otra posición, usando el laboratorio remoto ReNoLabs de la UCM. Se definen puntos de aproximación y de agarre por separado y se alternan velocidades (30 para traslados, 10 para precisión). Detalles en el [informe](brazo-dobot/informe_dobot.pdf).

## Documentación

- [Informe de la práctica de sensores](docs/informe_sensores.pdf): interruptor con pull-down, LDR, ultrasonidos HC-SR04, CNY70 y GP2Y0A41SK0F con el MCP3008.
- [Informe de la práctica del Dobot](brazo-dobot/informe_dobot.pdf).

## Autores

Sergio García Varona y Adrián Conejero Bandera.

Licencia [MIT](LICENSE).
