
#include <WiFi.h>
#include "DHT.h"
#include "secrets.h"

// Configuracion de sensores y actuador
#define DHTPIN 4
#define DHTTYPE DHT22
#define LDR_PIN 34
#define ACTUATOR_PIN 2

// Configuracion de ThingSpeak
const char* server = "api.thingspeak.com";

// Inicializacion del sensor DHT22
DHT dht(DHTPIN, DHTTYPE);

// Control de tiempo con millis()
unsigned long previousMillis = 0;
const unsigned long interval = 30000;

// Funcion para enviar datos a ThingSpeak
void enviarAThingSpeak(float temp, float hum, int luz) {

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi desconectado");
    return;
  }

  WiFiClient client;

  if (client.connect(server, 80)) {

    String postStr = "field1=" + String(temp, 2);
    postStr += "&field2=" + String(hum, 2);
    postStr += "&field3=" + String(luz);

    client.println("POST /update HTTP/1.1");
    client.println("Host: api.thingspeak.com");
    client.println("Connection: close");
    client.println("X-THINGSPEAKAPIKEY: " + String(THINGSPEAK_API_KEY));
    client.println("Content-Type: application/x-www-form-urlencoded");
    client.print("Content-Length: ");
    client.println(postStr.length());
    client.println();
    client.print(postStr);

    client.setTimeout(3000);

    String statusLine = client.readStringUntil('\n');

    Serial.print("Respuesta HTTP: ");
    Serial.println(statusLine);

    while (client.connected() || client.available()) {
      String line = client.readStringUntil('\n');
      if (line == "\r" || line.length() == 0) {
        break;
      }
    }

    String respuesta = client.readStringUntil('\n');
    respuesta.trim();

    if (respuesta.length() > 0 && respuesta != "0") {
      Serial.print("Datos enviados. Entrada: ");
      Serial.println(respuesta);
    } else {
      Serial.println("ThingSpeak no registro los datos.");
    }

    client.stop();

  } else {
    Serial.println("Error de conexion con ThingSpeak");
  }
}

void setup() {

  Serial.begin(115200);

  pinMode(ACTUATOR_PIN, OUTPUT);
  pinMode(LDR_PIN, INPUT);

  dht.begin();

  Serial.println("Conectando a WiFi...");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConectado a WiFi!");
  Serial.println(WiFi.localIP());
}

void loop() {

  unsigned long currentMillis = millis();

  // Ejecutar mediciones cada 30 segundos
  if (currentMillis - previousMillis >= interval) {

    previousMillis = currentMillis;

    float humedad = dht.readHumidity();
    float temperatura = dht.readTemperature();
    int valorLDR = analogRead(LDR_PIN);

    // Verificar el funcionamiento del DHT22
    if (isnan(humedad) || isnan(temperatura)) {
      Serial.println("Error al leer el DHT22");
      return;
    }

    // Activar el LED si se cumple alguna condicion
    if (temperatura > 28.0 || valorLDR < 1000) {
      digitalWrite(ACTUATOR_PIN, HIGH);
      Serial.println("LED ACTIVADO");
    } else {
      digitalWrite(ACTUATOR_PIN, LOW);
      Serial.println("LED DESACTIVADO");
    }

    // Mostrar las mediciones
    Serial.print("Temperatura: ");
    Serial.print(temperatura);
    Serial.println(" °C");

    Serial.print("Humedad: ");
    Serial.print(humedad);
    Serial.println(" %");

    Serial.print("Luminosidad: ");
    Serial.println(valorLDR);

    // Enviar las mediciones a ThingSpeak
    enviarAThingSpeak(temperatura, humedad, valorLDR);
  }
}
