#include <WiFi.h>
#include "DHT.h"

// Configuracion de los sensores y actuador
#define DHTPIN 4
#define DHTTYPE DHT22
#define LDR_PIN 34
#define ACTUATOR_PIN 2

// Datos de conexion WiFi
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// Configuracion de ThingSpeak
const char* server = "api.thingspeak.com";
String writeAPIKey = "YO2QJR4TR4KIXMX7";

// Inicializacion del sensor DHT22
DHT dht(DHTPIN, DHTTYPE);

// Control de tiempo con millis()
unsigned long previousMillis = 0;
const unsigned long interval = 30000;

// ------------------------------------------------

void setup() {
  Serial.begin(115200);

  // Configuracion de los pines
  pinMode(ACTUATOR_PIN, OUTPUT);
  pinMode(LDR_PIN, INPUT);

  // Inicio del sensor
  dht.begin();

  // Conexion WiFi
  Serial.print("Conectando a WiFi...");
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConectado a WiFi!");
  Serial.print("Direccion IP: ");
  Serial.println(WiFi.localIP());
}

// ------------------------------------------------

void loop() {

  unsigned long currentMillis = millis();

  // Cada 30 segundos se leen los sensores
  if (currentMillis - previousMillis >= interval) {

    previousMillis = currentMillis;

    // Lectura de los sensores
    float humedad = dht.readHumidity();
    float temperatura = dht.readTemperature();
    int valorLDR = analogRead(LDR_PIN);

    // Comprobar si el DHT22 funciona correctamente
    if (isnan(humedad) || isnan(temperatura)) {
      Serial.println("Error al leer el DHT22");
      return;
    }

    // Condicion para activar el LED
    if (temperatura > 28.0 || valorLDR < 1000) {

      digitalWrite(ACTUATOR_PIN, HIGH);
      Serial.println("LED ACTIVADO");

    } else {

      digitalWrite(ACTUATOR_PIN, LOW);
      Serial.println("LED DESACTIVADO");
    }

    // Mostrar las mediciones en el monitor serie
    Serial.print("Temperatura: ");
    Serial.print(temperatura);
    Serial.println(" °C");

    Serial.print("Humedad: ");
    Serial.print(humedad);
    Serial.println(" %");

    Serial.print("Luminosidad: ");
    Serial.println(valorLDR);

    // Enviar las tres mediciones a ThingSpeak
    enviarAThingSpeak(temperatura, humedad, valorLDR);
  }
}

// ------------------------------------------------

// Funcion para enviar los datos a ThingSpeak
void enviarAThingSpeak(float temp, float hum, int luz) {

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi desconectado");
    return;
  }

  WiFiClient client;

  if (client.connect(server, 80)) {

    // Preparar los tres campos que se enviaran
    String postStr = "field1=" + String(temp, 2);
    postStr += "&field2=" + String(hum, 2);
    postStr += "&field3=" + String(luz);

    // Enviar la solicitud HTTP POST
    client.println("POST /update HTTP/1.1");
    client.println("Host: api.thingspeak.com");
    client.println("Connection: close");
    client.println("X-THINGSPEAKAPIKEY: " + writeAPIKey);
    client.println("Content-Type: application/x-www-form-urlencoded");
    client.print("Content-Length: ");
    client.println(postStr.length());
    client.println();
    client.print(postStr);

    // Esperar la respuesta del servidor
    client.setTimeout(3000);

    String statusLine = client.readStringUntil('\n');

    Serial.print("Respuesta HTTP: ");
    Serial.println(statusLine);

    // Leer los encabezados HTTP
    while (client.connected() || client.available()) {
      String line = client.readStringUntil('\n');

      if (line == "\r" || line.length() == 0) {
        break;
      }
    }

    // ThingSpeak devuelve un numero de entrada
    String respuesta = client.readStringUntil('\n');
    respuesta.trim();

    if (respuesta.length() > 0 && respuesta != "0") {
      Serial.print("Datos enviados correctamente. Entrada: ");
      Serial.println(respuesta);
    } else {
      Serial.println("ThingSpeak no registro los datos.");
    }

    client.stop();

  } else {
    Serial.println("Error de conexion con ThingSpeak");
  }
}
