#include <WiFi.h>
#include <HTTPClient.h>

// ---------- CONFIGURAÇÕES DO WIFI ----------
const char* ssid = "Jujugrau";
const char* password = "soulabubonica";

// ---------- CONFIGURAÇÕES DA API ----------
const char* serverName = "http:// 10.134.109.143:3000/api/sensor"; // IP do PC na mesma rede

// ---------- SENSOR ----------
const int sensorPin = 32;  // pino AO do sensor capacitivo

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("Iniciando ESP32 SoloSmart...");

  // ---------- CONEXÃO WIFI ----------
  WiFi.begin(ssid, password);
  Serial.print("Conectando ao Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWi-Fi conectado!");
  Serial.print("IP do ESP32: ");
  Serial.println(WiFi.localIP());
}

// ---------- FUNÇÃO PARA CLASSIFICAR UMIDADE ----------
String classificarUmidade(int valor) {
  if (valor < 30) return "Seco";
  if (valor < 60) return "Úmido";
  return "Molhado";
}

void loop() {
  // ---------- LEITURA DO SENSOR ----------
  int valor = analogRead(sensorPin);
  int umidade = map(valor, 0, 4095, 0, 100);  // converte para 0-100%
  String status = classificarUmidade(umidade);

  Serial.println("==================================");
  Serial.print("Valor bruto do sensor: ");
  Serial.println(valor);
  Serial.print("Umidade: ");
  Serial.print("% - Estado: ");
  Serial.println(status);

  // ---------- ENVIO PARA API ----------
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(serverName);
    http.addHeader("Content-Type", "application/json");

    String json = "{\"sensorId\":\"ESP32_1\", \"umidade\":" + String(umidade) + "}";
    int httpResponseCode = http.POST(json);

    if (httpResponseCode > 0) {
      Serial.println("Dados enviados com sucesso!");
      Serial.print("Código HTTP: ");
      Serial.println(httpResponseCode);
      String payload = http.getString();
      Serial.print("Resposta da API: ");
      Serial.println(payload);
    } else {
      Serial.print("Erro no envio: ");
      Serial.println(httpResponseCode);
    }

    http.end();
  } else {
    Serial.println("Wi-Fi desconectado!");
  }

  delay(5000); // envia a cada 5 segundos
}
