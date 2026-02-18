#include <WiFiUdp.h>
#include <DMotor.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

#define LED 2  // On-board LED (GPIO2 for many ESP32 boards)

const char* apSSID = "ESP_SKID";
const char* apPassword = "12345678";

WiFiUDP udp;
ESP8266WebServer server(80); // HTTP server on port 80

unsigned int localUdpPort = 8080;
char packetBuffer[255]; // Buffer to hold incoming packets

IPAddress local_IP(192, 168, 1, 4);
IPAddress gateway(192, 168, 1, 1);
IPAddress subnet(255, 255, 255, 0);
IPAddress primaryDNS(8, 8, 8, 8);
IPAddress secondaryDNS(8, 8, 4, 4);


AF_DCMotor motor1(1);
AF_DCMotor motor2(2);
AF_DCMotor motor3(3);
AF_DCMotor motor4(4);

// Global variables
char command = 'k';
char prev_command = 'f';
int speed = 0;


const char* html = R"rawliteral(
<!DOCTYPE html>
<html>
  <head>
    <meta charset="UTF-8" />
    <title>Robot Controller</title>
    <meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no" />
    <style>
      * {
        box-sizing: border-box;
      }
      html, body {
        margin: 0;
        padding: 0;
        background: #0a1f44;
        color: white;
        font-family: sans-serif;
        height: 100vh;
        width: 100vw;
        display: flex;
        flex-direction: column;
        justify-content: center;
        align-items: center;
        overflow: hidden;
      }
      h2 {
        margin-top: 20px;
        margin-bottom: 5px;
      }
      #speedValue {
        font-size: 30px;
        margin-bottom: 30px;
      }
      #speedSlider {
        -webkit-appearance: none;
        width: 70%;
        height: 5px;
        border-radius: 10px;
        background: #fff;
        outline: none;
        transition: opacity 0.2s;
        margin-bottom: 50px;
      }
      #speedSlider::-webkit-slider-thumb {
        -webkit-appearance: none;
        appearance: none;
        width: 25px;
        height: 25px;
        border-radius: 50%;
        background: orange;
        cursor: pointer;
      }
      .grid {
        display: grid;
        grid-template-columns: repeat(3, 1fr);
        gap: 20px;
        width: 100%;
        margin-top: 30px;
      }
      button {
        width: 100%;
        aspect-ratio: 1;
        font-size: 35px;
        font-weight: bold;
        border: none;
        border-radius: 12px;
        background-color: transparent;
        color: white;
        cursor: pointer;
        transition: background-color 0.2s;
      }
      button:hover {
        background-color: rgba(255, 255, 255, 0.1);
      }
      button:active {
        background-color: rgba(255, 255, 255, 0.2);
      }
      button.center {
        color: orange;
      }
    </style>
  </head>
  <body>
    <h2>SPEED</h2>
    <div id="speedValue">150</div>
    <input
      type="range"
      min="50"
      max="250"
      step="10"
      value="150"
      id="speedSlider"
    />
    <div class="grid">
      <button onclick="send('q')">&#8598;</button> <!-- ↖ -->
      <button onclick="send('w')">&#8593;</button> <!-- ↑ -->
      <button onclick="send('e')">&#8599;</button> <!-- ↗ -->

      <button onclick="send('a')">&#8592;</button> <!-- ← -->
      <button class="center" onclick="send('k')">&#9711;</button> <!-- stop -->
      <button onclick="send('d')">&#8594;</button> <!-- → -->

      <button onclick="send('z')">&#8601;</button> <!-- ↙ -->
      <button onclick="send('s')">&#8595;</button> <!-- ↓ -->
      <button onclick="send('c')">&#8600;</button> <!-- ↘ -->
    </div>

    <script>
      const slider = document.getElementById("speedSlider");
      const speedValue = document.getElementById("speedValue");

      slider.addEventListener("input", () => {
        speedValue.textContent = slider.value;
      });

      function send(cmd) {
        const speed = slider.value;
        fetch(`/cmd?dir=${cmd}&speed=${speed}`);
      }




      let lastTouchEnd = 0;
      document.addEventListener('touchend', function (event) {
        const now = new Date().getTime();
        if (now - lastTouchEnd <= 300) {
          event.preventDefault(); // Prevent double-tap
        }
        lastTouchEnd = now;
      }, false);

    </script>
  </body>
</html>
)rawliteral";


// Handler for root page
void handleRoot() {
  server.send(200, "text/html", html);
}

// Handler for movement commands
void handleCommand() {
  if (server.hasArg("dir") && server.hasArg("speed")) {
    String dir = server.arg("dir");
    String speed = server.arg("speed");

    if (dir == "k") {
      speed = "0";
    }

    String message = dir + " " + speed;
    int speed_int = 0;
    sscanf(message.c_str(), "%c %d", &command, &speed_int);
    setSpeed(speed_int);
    if (command != prev_command){
      executeCommand(command);
    }
    prev_command = command;

    server.send(200, "text/plain", "OK");
  } else {
    server.send(400, "text/plain", "Missing parameters");
  }
}


void setSpeed(int speed)
{
  motor1.setSpeed(speed);
  motor2.setSpeed(speed);
  motor3.setSpeed(speed);
  motor4.setSpeed(speed);
}
void executeCommand(char command)
{
  // 1 is right front
  // 3 is left front
  // 2 is right bottom
  // 4 is left bottom
  // switch statement
  switch (command)
  {
  case 'a':
    motor1.run(FORWARD); 
    motor2.run(FORWARD);
    motor3.run(BACKWARD);
    motor4.run(BACKWARD);
    break;
  case 'd':
    motor1.run(BACKWARD);
    motor2.run(BACKWARD);
    motor3.run(FORWARD);
    motor4.run(FORWARD);
    break;
  case 'w':
    // Forward m1 m2 right
    // m3 m4 left
    motor1.run(FORWARD); 
    motor2.run(BACKWARD);
    motor3.run(FORWARD); 
    motor4.run(BACKWARD);
    break;
  case 's':
    // backward 
    motor1.run(BACKWARD);
    motor2.run(FORWARD);
    motor3.run(BACKWARD);
    motor4.run(FORWARD);
    break;
  case 'q':
    // m1 m2 right
    // m3 m4 left
    motor1.run(BACKWARD);
    motor2.run(FORWARD);
    motor3.run(FORWARD);
    motor4.run(BACKWARD);
    break;
  case 'e':
    motor1.run(FORWARD);
    motor2.run(BACKWARD);
    motor3.run(BACKWARD);
    motor4.run(FORWARD);
    // CHANGED
    break;
  case 'z':
    motor1.run(FORWARD);
    motor2.run(BACKWARD);

    motor3.run(BACKWARD);
    motor4.run(FORWARD);
    // CHANGED
    break;
  case 'c':
    motor1.run(BACKWARD);
    motor2.run(FORWARD);

    motor3.run(FORWARD);  
    motor4.run(BACKWARD);

    // CHANGED
    break;
  default:
    stopMotors();
    break;
  }
}
void stopMotors()
{
  motor1.run(RELEASE);
  motor2.run(RELEASE);
  motor3.run(RELEASE);
  motor4.run(RELEASE);
}

void setup() {
  // Start serial communication
  Serial.begin(9600);
  delay(10);
  // Set initial speed of the motor & stop
  motor1.setSpeed(0);
  motor2.setSpeed(0);
  motor3.setSpeed(0);
  motor4.setSpeed(0);

  motor1.run(RELEASE);
  motor2.run(RELEASE);
  motor3.run(RELEASE);
  motor4.run(RELEASE);

  pinMode(LED, OUTPUT);

  // Configure static IP
  if (!WiFi.softAPConfig(local_IP, gateway, subnet)) {
    Serial.println("AP Config Failed!");
  }
  // Start access point
  WiFi.softAP(apSSID, apPassword);
  // Start UDP
  udp.begin(localUdpPort);
  // Setup server routes
  server.on("/", handleRoot);
  server.on("/cmd", handleCommand);
  server.begin();
}

void loop() {
  server.handleClient();

  // Handle incoming UDP packets
  int packetSize = udp.parsePacket();
  if (packetSize) {
    digitalWrite(LED, HIGH);
    delay(5);
    digitalWrite(LED, LOW);

    int len = udp.read(packetBuffer, 255);
    if (len > 0) {
      packetBuffer[len] = 0; // Null-terminate the received string
    }
    sscanf(packetBuffer, "%c %d", &command, &speed);
    setSpeed(speed);
    if (command != prev_command){
      executeCommand(command);
    }
    prev_command = command;
  }
  // delay in milliseconds: 100 microseconds
  delay(100);
}
