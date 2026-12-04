Proyecto IoT – Monitoreo de condiciones ambientales

Descripción del proyecto

Este proyecto consiste en desarrollar un sistema de Internet de las Cosas (IoT) utilizando un ESP32, capaz de medir y monitorear las condiciones ambientales mediante sensores y enviar la información a una plataforma online llamada ThingSpeak.

El sistema mide la temperatura, la humedad y la luminosidad del ambiente. Además, utiliza un LED como actuador que se activa automáticamente dependiendo de las condiciones detectadas.

Componentes utilizados

- ESP32: es el microcontrolador encargado de procesar la información y conectar el sistema a Internet.
- Sensor DHT22: mide la temperatura y la humedad del ambiente.
- Sensor LDR: detecta la intensidad de la luz.
- LED: funciona como actuador y se enciende o apaga según las mediciones.
- WiFi: permite transmitir los datos a Internet.
- ThingSpeak: plataforma online que recibe, almacena y permite visualizar los datos mediante gráficos.

Funcionamiento

1. El ESP32 se conecta a una red WiFi.
2. Los sensores DHT22 y LDR obtienen información del ambiente.
3. Cada 30 segundos se realizan nuevas mediciones.
4. El sistema analiza los valores obtenidos.
5. Si la temperatura supera los 28 °C o la luminosidad es inferior a 1000, el LED se enciende. De lo contrario, permanece apagado.
6. Las mediciones se muestran en el monitor serie.
7. Los datos se envían mediante una solicitud HTTP POST a ThingSpeak, donde quedan almacenados para su consulta.

Envío de datos a ThingSpeak

La información se organiza en tres campos:

- Field 1: temperatura (°C).
- Field 2: humedad (%).
- Field 3: luminosidad (valor analógico del LDR).

ThingSpeak permite consultar las mediciones y observar los cambios ambientales mediante gráficos.

Simulación

El proyecto se desarrolla y prueba utilizando Wokwi, un simulador online que permite representar el circuito electrónico y comprobar el funcionamiento del código sin necesidad de contar físicamente con todos los componentes.

Objetivo

El objetivo principal es aplicar los conceptos de Internet de las Cosas mediante un sistema capaz de recopilar información del ambiente, tomar decisiones automáticamente y transmitir los datos a una plataforma online para su almacenamiento y visualización.
