Proyecto IoT – Monitoreo ambiental con ESP32

1. Objetivo del proyecto

Desarrollar un sistema IoT capaz de monitorear las condiciones ambientales mediante sensores conectados a un ESP32, transmitir las mediciones a través de WiFi y visualizar los datos en la plataforma ThingSpeak.

2. Componentes utilizados

- ESP32: microcontrolador principal.
- Sensor DHT22: medición de temperatura y humedad.
- Sensor LDR: medición de luminosidad.
- LED: actuador de respuesta automática.
- ThingSpeak: plataforma de almacenamiento y visualización de datos.
- Wokwi: entorno de simulación del circuito.

3. Funcionamiento del sistema

El ESP32 se conecta a una red WiFi y recibe información de los sensores DHT22 y LDR.

El sensor DHT22 mide la temperatura en grados Celsius y la humedad relativa en porcentaje. El sensor LDR proporciona una lectura analógica relacionada con la luminosidad ambiental.

Las mediciones se realizan cada 30 segundos utilizando la función "millis()", evitando bloquear el ciclo principal "loop()" mediante esperas con "delay()".

Los datos obtenidos se transmiten mediante una solicitud HTTP POST a la plataforma ThingSpeak, donde se almacenan y representan gráficamente.

4. Condiciones de activación del LED

El LED conectado al GPIO 2 funciona automáticamente según las siguientes condiciones:

- Se activa cuando la temperatura supera los 28 °C.
- También se activa cuando la lectura analógica del LDR es inferior a 1000.
- Permanece apagado cuando ninguna de las dos condiciones se cumple.

El sistema utiliza el operador lógico OR ("||"), por lo que alcanza con que una de las condiciones sea verdadera para activar el LED.

5. Envío y visualización de datos

Los datos se envían al canal de ThingSpeak número 3597203.

La información se organiza en tres campos:

- Field 1: temperatura.
- Field 2: humedad.
- Field 3: luminosidad.

ThingSpeak permite consultar las mediciones y observar sus variaciones mediante gráficos.

6. Control del tiempo

Se utiliza la función "millis()" para establecer un intervalo de 30.000 milisegundos entre mediciones y envíos.

Este método permite que el ESP32 continúe ejecutando otras instrucciones mientras controla el tiempo transcurrido.

7. Simulación del proyecto

El circuito fue desarrollado y probado en Wokwi.

Para reproducir la simulación:

1. Abrir el proyecto en Wokwi.
2. Verificar las conexiones del ESP32, DHT22, LDR y LED.
3. Comprobar la configuración de las bibliotecas necesarias.
4. Iniciar la simulación.
5. Observar las mediciones en el monitor serie.
6. Consultar los datos enviados a ThingSpeak.

8. Archivos del repositorio

- "sketch.ino": código principal del ESP32.
- "diagram.json": conexiones y componentes del circuito.
- "libraries.txt": bibliotecas necesarias para la simulación.
- ".gitignore": exclusión de archivos privados y temporales.
- "README.md": documentación del proyecto.

9. Seguridad

Las credenciales de conexión y las claves privadas de ThingSpeak deben mantenerse fuera del repositorio público.

El archivo de credenciales local se excluye mediante ".gitignore".

10. Configuración de credenciales

Para ejecutar el proyecto, es necesario configurar las credenciales de conexión:

1. Copiar el archivo "secrets.example.h".
2. Crear una copia llamada "secrets.h".
3. Completar los datos de conexión WiFi y la clave de escritura de ThingSpeak.
4. Guardar el archivo en la misma carpeta que "sketch.ino".

El archivo "secrets.h" no se incluye en el repositorio público para proteger las credenciales.

11. Enlaces del proyecto

- Repositorio GitHub: https://github.com/Benidiaz22/Proyecto-IoT
- Canal ThingSpeak: https://thingspeak.mathworks.com/channels/3597203
- Proyecto Wokwi: https://wokwi.com/projects/482933538650414081

12. Conclusión

El proyecto permite monitorear variables ambientales mediante un ESP32, procesar las mediciones de dos sensores y transmitir los datos a una plataforma IoT para su visualización. Además, incorpora un actuador que responde automáticamente a determinadas condiciones ambientales.

Mediante esta simulación se aplicaron conceptos de programación, electrónica, conectividad WiFi y comunicación entre dispositivos IoT.
