#include "WebServerHandler.h"
#include "Settings.h"

const char HTML_PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no">
  <title>ESP32 RC</title>
  <style>
    body { 
      font-family: sans-serif; text-align: center; background-color: #1a1a1a; color: #fff; 
      margin: 0; padding: 0; user-select: none;
      width: 100vh;
      height: 100vw;
      transform-origin: top left;
      transform: rotate(90deg) translateY(-100vw);
      display: flex; flex-direction: row; justify-content: center; align-items: center; gap: 20px;
    }
    .control-grid { 
      display: grid; grid-template-columns: repeat(3, 80px); grid-gap: 8px; 
    }
    button { 
      height: 60px; font-size: 14px; font-weight: bold; border: none; border-radius: 12px; 
      background-color: #3498db; color: white; box-shadow: 0 4px #2980b9; 
    }
    button:active { transform: translateY(4px); box-shadow: 0 0 #2980b9; background-color: #2980b9; }
    
    .side-panel { display: flex; flex-direction: column; gap: 10px; width: 160px; }
    .action-btn { background-color: #e67e22; box-shadow: 0 4px #d35400; height: 40px; }
    .action-btn:active { background-color: #d35400; }
    
    .slider-container { background: #2c3e50; padding: 8px; border-radius: 10px; }
    input[type=range] { width: 100%; height: 8px; }
  </style>
  <script>
    function sendCmd(cmd) { fetch('/' + cmd); }
    function updateSpeed(val) { fetch('/speed?value=' + val); document.getElementById('speedVal').innerText = val; }
  </script>
</head>
<body>
  <div class="side-panel">
    <div class="slider-container">
      <div style="font-size: 13px;">Rychlost: <span id="speedVal">200</span></div>
      <input type="range" min="50" max="255" value="200" oninput="updateSpeed(this.value)">
    </div>
    <button class="action-btn" onclick="sendCmd('svetla')">Světla</button>
    <button class="action-btn" onclick="sendCmd('klakson')">Klakson</button>
  </div>

  <div class="control-grid">
    <div></div>
    <button onmousedown="sendCmd('forward')" onmouseup="sendCmd('stop')" ontouchstart="sendCmd('forward')" ontouchend="sendCmd('stop')">&#9650;</button>
    <div></div>
    <button onmousedown="sendCmd('left')" onmouseup="sendCmd('stop')" ontouchstart="sendCmd('left')" ontouchend="sendCmd('stop')">&#9668;</button>
    <button onmousedown="sendCmd('stop')" ontouchstart="sendCmd('stop')" style="background-color: #c0392b; box-shadow: 0 4px #962d22;">STOP</button>
    <button onmousedown="sendCmd('right')" onmouseup="sendCmd('stop')" ontouchstart="sendCmd('right')" ontouchend="sendCmd('stop')">&#9658;</button>
    <div></div>
    <button onmousedown="sendCmd('backward')" onmouseup="sendCmd('stop')" ontouchstart="sendCmd('backward')" ontouchend="sendCmd('stop')">&#9660;</button>
    <div></div>
  </div>
</body>
</html>
)rawliteral";

int currentSpeed = 200;

void setupServer(WebServer &server, CarMotors &motors) {
  server.onNotFound([&]() {
    server.sendHeader("Location", "/", true);
    server.send(302, "text/plain", "");
  });

  server.on("/", [&]() { server.send(200, "text/html", HTML_PAGE); });

  server.on("/speed", [&]() {
    if (server.hasArg("value")) currentSpeed = server.arg("value").toInt();
    server.send(200, "text/plain", "OK");
  });

  server.on("/forward", [&]() { motors.forward(currentSpeed); server.send(200, "text/plain", "OK"); });
  server.on("/backward", [&]() { motors.backward(currentSpeed); server.send(200, "text/plain", "OK"); });
  server.on("/left", [&]() { motors.left(currentSpeed); server.send(200, "text/plain", "OK"); });
  server.on("/right", [&]() { motors.right(currentSpeed); server.send(200, "text/plain", "OK"); });
  server.on("/stop", [&]() { motors.stop(); server.send(200, "text/plain", "OK"); });

  server.on("/svetla", [&]() {digitalWrite(LED_PIN, !digitalRead(LED_PIN)); server.send(200, "text/plain", "OK"); });
  server.on("/klakson", [&]() {digitalWrite(BUZZER_PIN, HIGH); // Zapne klakson
  delay(200);                     // Počká 200 milisekund
  digitalWrite(BUZZER_PIN, LOW);  // Vypne klakson
  server.send(200, "text/plain", "OK"); });
}