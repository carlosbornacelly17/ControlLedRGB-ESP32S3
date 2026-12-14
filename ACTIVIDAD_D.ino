#include <WiFi.h>

const char* ssid = "x";
const char* password = "x";

WiFiServer server(80);
String header;

int selR = 0;
int selG = 0;
int selB = 1;

const int pinR = 6;
const int pinG = 2;
const int pinB = 1;

unsigned long currentTime = millis();
unsigned long previousTime = 0;
const long timeoutTime = 2000;

void setup() {
  Serial.begin(115200);

  pinMode(pinR, OUTPUT);
  pinMode(pinG, OUTPUT);
  pinMode(pinB, OUTPUT);

  //Comun de led rgb a 3.3V
  digitalWrite(pinR, HIGH);
  digitalWrite(pinG, HIGH);
  digitalWrite(pinB, HIGH);

  Serial.print("Conectando a ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi conectado.");
  Serial.println("IP del ESP32:");
  Serial.println(WiFi.localIP());
  server.begin();
}

void loop() {
  WiFiClient client = server.available();

  if (client) {
    currentTime = millis();
    previousTime = currentTime;
    Serial.println("Nuevo cliente.");
    String currentLine = "";

    while (client.connected() && currentTime - previousTime <= timeoutTime) {
      currentTime = millis();
      if (client.available()) {
        char c = client.read();
        Serial.write(c);
        header += c;
        if (c == '\n') {
          if (currentLine.length() == 0) {

            client.println("HTTP/1.1 200 OK");
            client.println("Content-type:text/html");
            client.println("Connection: close");
            client.println();

            Serial.print("HEADER COMPLETO -> ");
            Serial.println(header);

            //Seleccion de color
            if (header.indexOf("GET /set?r=1 & g=0 & b=0 & modo=fijo") >= 0) {
              selR = 1; selG = 0; selB = 0;
              digitalWrite(pinR, LOW); digitalWrite(pinG, HIGH); digitalWrite(pinB, HIGH);

            } else if (header.indexOf("GET /set?r=0 & g=1 & b=0 & modo=fijo") >= 0) {
              selR = 0; selG = 1; selB = 0;
              digitalWrite(pinR, HIGH); digitalWrite(pinG, LOW); digitalWrite(pinB, HIGH);

            } else if (header.indexOf("GET /set?r=0 & g=0 & b=1 & modo=fijo") >= 0) {
              selR = 0; selG = 0; selB = 1;
              digitalWrite(pinR, HIGH); digitalWrite(pinG, HIGH); digitalWrite(pinB, LOW);

            } else if (header.indexOf("GET /set?r=1 & g=1 & b=0 & modo=fijo") >= 0) {
              selR = 1; selG = 1; selB = 0;
              digitalWrite(pinR, LOW); digitalWrite(pinG, LOW); digitalWrite(pinB, HIGH);

            } else if (header.indexOf("GET /set?r=0 & g=1 & b=1 & modo=fijo") >= 0) {
              selR = 0; selG = 1; selB = 1;
              digitalWrite(pinR, HIGH); digitalWrite(pinG, LOW); digitalWrite(pinB, LOW);

            } else if (header.indexOf("GET /set?r=1 & g=0 & b=1 & modo=fijo") >= 0) {
              selR = 1; selG = 0; selB = 1;
              digitalWrite(pinR, LOW); digitalWrite(pinG, HIGH); digitalWrite(pinB, LOW);

            } else if (header.indexOf("GET /set?r=1 & g=1 & b=1 & modo=fijo") >= 0) {
              selR = 1; selG = 1; selB = 1;
              digitalWrite(pinR, LOW); digitalWrite(pinG, LOW); digitalWrite(pinB, LOW);

            } else if (header.indexOf("GET /set?r=0 & g=0 & b=0 & modo=fijo") >= 0) {
              selR = 0; selG = 0; selB = 0;
              digitalWrite(pinR, HIGH); digitalWrite(pinG, HIGH); digitalWrite(pinB, HIGH);

            //MODO PERSONALIZADO
            } else if (header.indexOf("GET /set?modo=fijo") >= 0) {

              if (selR == 1 && selG == 0 && selB == 0) {
                digitalWrite(pinR, LOW); digitalWrite(pinG, HIGH); digitalWrite(pinB, HIGH);
              } else if (selR == 0 && selG == 1 && selB == 0) {
                digitalWrite(pinR, HIGH); digitalWrite(pinG, LOW); digitalWrite(pinB, HIGH);
              } else if (selR == 0 && selG == 0 && selB == 1) {
                digitalWrite(pinR, HIGH); digitalWrite(pinG, HIGH); digitalWrite(pinB, LOW);
              } else if (selR == 1 && selG == 1 && selB == 0) {
                digitalWrite(pinR, LOW); digitalWrite(pinG, LOW); digitalWrite(pinB, HIGH);
              } else if (selR == 0 && selG == 1 && selB == 1) {
                digitalWrite(pinR, HIGH); digitalWrite(pinG, LOW); digitalWrite(pinB, LOW);
              } else if (selR == 1 && selG == 0 && selB == 1) {
                digitalWrite(pinR, LOW); digitalWrite(pinG, HIGH); digitalWrite(pinB, LOW);
              } else if (selR == 1 && selG == 1 && selB == 1) {
                digitalWrite(pinR, LOW); digitalWrite(pinG, LOW); digitalWrite(pinB, LOW);
              } else {
                digitalWrite(pinR, HIGH); digitalWrite(pinG, HIGH); digitalWrite(pinB, HIGH);
              }

            //MODO PARPADEANTE
            } else if (header.indexOf("GET /set?modo=parpadeo") >= 0) {

              for (int i = 0; i < 5; i++) {
                if (selR == 1 && selG == 0 && selB == 0) {
                  digitalWrite(pinR, LOW); digitalWrite(pinG, HIGH); digitalWrite(pinB, HIGH);
                } else if (selR == 0 && selG == 1 && selB == 0) {
                  digitalWrite(pinR, HIGH); digitalWrite(pinG, LOW); digitalWrite(pinB, HIGH);
                } else if (selR == 0 && selG == 0 && selB == 1) {
                  digitalWrite(pinR, HIGH); digitalWrite(pinG, HIGH); digitalWrite(pinB, LOW);
                } else if (selR == 1 && selG == 1 && selB == 0) {
                  digitalWrite(pinR, LOW); digitalWrite(pinG, LOW); digitalWrite(pinB, HIGH);
                } else if (selR == 0 && selG == 1 && selB == 1) {
                  digitalWrite(pinR, HIGH); digitalWrite(pinG, LOW); digitalWrite(pinB, LOW);
                } else if (selR == 1 && selG == 0 && selB == 1) {
                  digitalWrite(pinR, LOW); digitalWrite(pinG, HIGH); digitalWrite(pinB, LOW);
                } else if (selR == 1 && selG == 1 && selB == 1) {
                  digitalWrite(pinR, LOW); digitalWrite(pinG, LOW); digitalWrite(pinB, LOW);
                } else {
                  digitalWrite(pinR, HIGH); digitalWrite(pinG, HIGH); digitalWrite(pinB, HIGH);
                }
                delay(400);

                digitalWrite(pinR, HIGH); digitalWrite(pinG, HIGH); digitalWrite(pinB, HIGH);
                delay(400);
              }

            //MODO TORNASOL
            } else if (header.indexOf("GET /set?modo=tornasol") >= 0) {

              if (selR == 1 && selG == 0 && selB == 0) {
                //Rojo, Magenta y Amarillo
                digitalWrite(pinR, LOW); digitalWrite(pinG, HIGH); digitalWrite(pinB, HIGH); delay(400);
                digitalWrite(pinR, LOW); digitalWrite(pinG, HIGH); digitalWrite(pinB, LOW);  delay(400);
                digitalWrite(pinR, LOW); digitalWrite(pinG, HIGH); digitalWrite(pinB, HIGH); delay(400);
                digitalWrite(pinR, LOW); digitalWrite(pinG, LOW);  digitalWrite(pinB, HIGH); delay(400);
                digitalWrite(pinR, LOW); digitalWrite(pinG, HIGH); digitalWrite(pinB, HIGH); delay(400);

              } else if (selR == 0 && selG == 1 && selB == 0) {
                //Verde, Cian y Amarillo
                digitalWrite(pinR, HIGH); digitalWrite(pinG, LOW); digitalWrite(pinB, HIGH); delay(400);
                digitalWrite(pinR, HIGH); digitalWrite(pinG, LOW); digitalWrite(pinB, LOW);  delay(400);
                digitalWrite(pinR, HIGH); digitalWrite(pinG, LOW); digitalWrite(pinB, HIGH); delay(400);
                digitalWrite(pinR, LOW);  digitalWrite(pinG, LOW); digitalWrite(pinB, HIGH); delay(400);
                digitalWrite(pinR, HIGH); digitalWrite(pinG, LOW); digitalWrite(pinB, HIGH); delay(400);

              } else if (selR == 0 && selG == 0 && selB == 1) {
                //Azul, Cian y Magenta
                digitalWrite(pinR, HIGH); digitalWrite(pinG, HIGH); digitalWrite(pinB, LOW); delay(400);
                digitalWrite(pinR, HIGH); digitalWrite(pinG, LOW);  digitalWrite(pinB, LOW); delay(400);
                digitalWrite(pinR, HIGH); digitalWrite(pinG, HIGH); digitalWrite(pinB, LOW); delay(400);
                digitalWrite(pinR, LOW);  digitalWrite(pinG, HIGH); digitalWrite(pinB, LOW); delay(400);
                digitalWrite(pinR, HIGH); digitalWrite(pinG, HIGH); digitalWrite(pinB, LOW); delay(400);

              } else if (selR == 1 && selG == 1 && selB == 0) {
                //Amarillo, Rojo y Verde
                digitalWrite(pinR, LOW);  digitalWrite(pinG, LOW);  digitalWrite(pinB, HIGH); delay(400);
                digitalWrite(pinR, LOW);  digitalWrite(pinG, HIGH); digitalWrite(pinB, HIGH); delay(400);
                digitalWrite(pinR, LOW);  digitalWrite(pinG, LOW);  digitalWrite(pinB, HIGH); delay(400);
                digitalWrite(pinR, HIGH); digitalWrite(pinG, LOW);  digitalWrite(pinB, HIGH); delay(400);
                digitalWrite(pinR, LOW);  digitalWrite(pinG, LOW);  digitalWrite(pinB, HIGH); delay(400);

              } else if (selR == 0 && selG == 1 && selB == 1) {
                //Cian, Verde y Azul
                digitalWrite(pinR, HIGH); digitalWrite(pinG, LOW);  digitalWrite(pinB, LOW);  delay(400);
                digitalWrite(pinR, HIGH); digitalWrite(pinG, LOW);  digitalWrite(pinB, HIGH); delay(400);
                digitalWrite(pinR, HIGH); digitalWrite(pinG, LOW);  digitalWrite(pinB, LOW);  delay(400);
                digitalWrite(pinR, HIGH); digitalWrite(pinG, HIGH); digitalWrite(pinB, LOW);  delay(400);
                digitalWrite(pinR, HIGH); digitalWrite(pinG, LOW);  digitalWrite(pinB, LOW);  delay(400);

              } else if (selR == 1 && selG == 0 && selB == 1) {
                // Magenta, Rojo y Azul
                digitalWrite(pinR, LOW);  digitalWrite(pinG, HIGH); digitalWrite(pinB, LOW);  delay(400);
                digitalWrite(pinR, LOW);  digitalWrite(pinG, HIGH); digitalWrite(pinB, HIGH); delay(400);
                digitalWrite(pinR, LOW);  digitalWrite(pinG, HIGH); digitalWrite(pinB, LOW);  delay(400);
                digitalWrite(pinR, HIGH); digitalWrite(pinG, HIGH); digitalWrite(pinB, LOW);  delay(400);
                digitalWrite(pinR, LOW);  digitalWrite(pinG, HIGH); digitalWrite(pinB, LOW);  delay(400);

              } else if (selR == 1 && selG == 1 && selB == 1) {
                //Recorre los 3 colores primarios y vuelve al blanco
                digitalWrite(pinR, LOW);  digitalWrite(pinG, HIGH); digitalWrite(pinB, HIGH); delay(400);
                digitalWrite(pinR, HIGH); digitalWrite(pinG, LOW);  digitalWrite(pinB, HIGH); delay(400);
                digitalWrite(pinR, HIGH); digitalWrite(pinG, HIGH); digitalWrite(pinB, LOW);  delay(400);
                digitalWrite(pinR, LOW);  digitalWrite(pinG, LOW);  digitalWrite(pinB, LOW);  delay(400);

              } else {
                //Apagado y blanco
                digitalWrite(pinR, HIGH); digitalWrite(pinG, HIGH); digitalWrite(pinB, HIGH); delay(400);
                digitalWrite(pinR, LOW);  digitalWrite(pinG, LOW);  digitalWrite(pinB, LOW);  delay(400);
                digitalWrite(pinR, HIGH); digitalWrite(pinG, HIGH); digitalWrite(pinB, HIGH); delay(400);
              }
            } else {
              Serial.println("SIN COINCIDENCIA EN EL HEADER");
            }

            //HTML
            client.println("<!DOCTYPE html><html>");
            client.println("<head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">");
            client.println("<link rel=\"icon\" href=\"data:,\">");
            client.println("<style>html { font-family: Helvetica; display: inline-block; margin: 0px auto; text-align: center;}");
            client.println(".button { border: none; color: white; padding: 16px 40px;");
            client.println("text-decoration: none; font-size: 20px; margin: 6px; cursor: pointer; border-radius: 8px;}");
            client.println(".mbtn { background-color: #4CAF50; border: none; color: white; padding: 14px 30px;");
            client.println("font-size: 18px; margin: 6px; cursor: pointer; border-radius: 8px;}</style>");

            client.println("<script>");
            client.println("function setColor(r,g,b){ fetch('/set?r='+r+'&g='+g+'&b='+b+'&modo=fijo'); }");
            client.println("function setModo(m){ fetch('/set?modo='+m); }");
            client.println("</script></head>");

            client.println("<body><h1>Control LED RGB</h1>");
            client.println("<p>Para la clase de MicroC con NRC 2242</p>");

            client.println("<h3>Elige un color</h3>");
            client.println("<p><button class=\"button\" style=\"background-color:#ff0000\" onclick=\"setColor(1,0,0)\">Rojo</button>");
            client.println("<button class=\"button\" style=\"background-color:#00aa00\" onclick=\"setColor(0,1,0)\">Verde</button></p>");
            client.println("<p><button class=\"button\" style=\"background-color:#0000ff\" onclick=\"setColor(0,0,1)\">Azul</button>");
            client.println("<button class=\"button\" style=\"background-color:#cccc00\" onclick=\"setColor(1,1,0)\">Amarillo</button></p>");
            client.println("<p><button class=\"button\" style=\"background-color:#00aaaa\" onclick=\"setColor(0,1,1)\">Cian</button>");
            client.println("<button class=\"button\" style=\"background-color:#aa00aa\" onclick=\"setColor(1,0,1)\">Magenta</button></p>");
            client.println("<p><button class=\"button\" style=\"background-color:#999999\" onclick=\"setColor(1,1,1)\">Blanco</button>");
            client.println("<button class=\"button\" style=\"background-color:#333333\" onclick=\"setColor(0,0,0)\">Apagado</button></p>");

            client.println("<h3>Modo</h3>");
            client.println("<p><button class=\"mbtn\" onclick=\"setModo('fijo')\">a. Personalizado (fijo)</button></p>");
            client.println("<p><button class=\"mbtn\" onclick=\"setModo('parpadeo')\">b. Parpadeante</button></p>");
            client.println("<p><button class=\"mbtn\" onclick=\"setModo('tornasol')\">c. Tornasol</button></p>");

            client.println("<div class=\"team-box\">");
            client.println("<h3>Equipo de Trabajo</h3>");
            client.println("<p>Estudiantes de ingenieria electronica de octavo semestre de la universidad del norte</p>");
            client.println("<p>Integrante 1: X</p>");
            client.println("<p>Integrante 2: Y</p>");
            client.println("<p>Integrante 3: Z</p>");
            client.println("</div>");

            client.println("</body></html>");
            client.println();
            break;
          } else {
            currentLine = "";
          }
        } else if (c != '\r') {
          currentLine += c;
        }
      }
    }
    header = "";
    client.stop();
    Serial.println("Cliente desconectado.");
    Serial.println("");
  }
}
