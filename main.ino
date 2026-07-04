#include <FastLED.h>
#include <WiFi.h>
#include <WebServer.h> 

#define LED_PIN      13
#define NUM_LEDS     192  
#define BRIGHTNESS   50
#define COLOR_ORDER  GRB   
#define BUZZER_PIN   4    

const int buttonsA[] = {35, 32, 33, 25, 26, 27}; 
const int buttonsB[] = {23, 22, 21, 19, 18, 5}; 

CRGB leds[NUM_LEDS];

// Wi-Fi Credentials (Access Point)
const char* ssid = "Reaction_Game";
const char* password = "password123"; 

// Create the WebServer on port 80
WebServer server(80);

// String to hold the results for the webpage
String webMessage = "Ready to play!<br>Select a mode and click 'Start Game'.";

int roundsCompleted = 0;   
int activeTarget = 0;     
bool isGroupATurn = true;

// State tracking variables
bool gameActive = false; 
bool gameOver = false; 

// Game Modes & Settings
enum GameMode { CLASSIC, HARDCORE, WHAC_A_MOLE, DEMO };
GameMode currentMode = CLASSIC;

int totalRounds = 10;       
unsigned long turnStartTime = 0;
unsigned long playerATotalTime = 0;
unsigned long playerBTotalTime = 0;
int penaltyTime = 200; 

// Accuracy Tracking Variables
int playerAPresses = 0;
int playerACorrect = 0;
int playerBPresses = 0;
int playerBCorrect = 0;

// Variable for Demo Mode auto-play speed
unsigned long demoDelay = 500; 

// Helper Function: Updates the live scoreboard on the webpage during gameplay
void updateLiveWebMessage() {
  String modeName = (currentMode == CLASSIC) ? "Classic Mode" : (currentMode == HARDCORE) ? "Hardcore Mode" : (currentMode == DEMO) ? "Demo Mode" : "Whac-A-Mole";
  String penText = (currentMode == HARDCORE) ? ("<br><span style='font-size: 16px; color: #ffaa00;'>Penalty: " + String(penaltyTime) + "ms per mistake</span>") : "";
  if (currentMode == DEMO) penText = "<br><span style='font-size: 16px; color: #aaaaaa;'>Auto-playing endless simulation...</span>";

  // Calculate stats safely
  float timeA = playerATotalTime / 1000.0;
  float timeB = playerBTotalTime / 1000.0;
  float accA = (playerAPresses > 0) ? ((float)playerACorrect / playerAPresses) * 100.0 : 0.0;
  float accB = (playerBPresses > 0) ? ((float)playerBCorrect / playerBPresses) * 100.0 : 0.0;

  // Build the Stats HTML
  String statsHtml = "<br><br><div style='background: #222; padding: 15px; border-radius: 8px; border: 1px solid #444; text-align: left; display: inline-block;'>";
  if (currentMode == WHAC_A_MOLE) {
    statsHtml += "<span style='color: #cc66ff;'><b>Live Stats:</b></span><br>";
    statsHtml += "Time: " + String(timeA, 1) + "s | Accuracy: " + String(accA, 1) + "%";
  } else {
    statsHtml += "<span style='color: #00ffcc;'><b>Player A:</b></span> " + String(timeA, 1) + "s | Acc: " + String(accA, 1) + "%<br>";
    statsHtml += "<span style='color: #00ffcc;'><b>Player B:</b></span> " + String(timeB, 1) + "s | Acc: " + String(accB, 1) + "%";
  }
  statsHtml += "</div>";

  String roundInfo = (currentMode == DEMO) ? ("Round: " + String(roundsCompleted + 1)) : ("Round: " + String(roundsCompleted + 1) + " / " + String(totalRounds));
  
  webMessage = "Game in progress... ⏳<br>Mode: <b>" + modeName + "</b><br>" + roundInfo + penText + statsHtml;
}

// Function to handle what the web browser sees
void handleRoot() {
  String html = "<html><head><meta charset='UTF-8'><meta name='viewport' content='width=device-width, initial-scale=1.0'>";
  
  // Only auto-refresh if the game is active
  if (gameActive) {
    html += "<meta http-equiv='refresh' content='2'>";
  }
  
  html += "<style>body{font-family: Arial, sans-serif; text-align: center; margin-top: 50px; background-color: #222; color: #fff;} ";
  html += "h1{color: #00ffcc;} .stats{font-size: 22px; background: #333; padding: 20px; border-radius: 10px; display: inline-block; line-height: 1.6; margin-bottom: 20px;}";
  html += ".btn{background-color: #00ffcc; color: #222; border: none; padding: 15px 30px; font-size: 18px; font-weight: bold; border-radius: 5px; cursor: pointer; display: inline-block; margin-top: 10px;} .btn:hover{background-color: #00ccaa;}";
  html += ".btn-stop{background-color: #ff4444; color: #fff; margin-top: 20px;} .btn-stop:hover{background-color: #cc0000;}";
  html += ".btn-menu{background-color: #888; color: #fff;} .btn-menu:hover{background-color: #aaa;}";
  html += ".input-box{font-size: 18px; padding: 8px; width: 120px; text-align: center; border-radius: 5px; border: 1px solid #00ffcc; background: #444; color: #fff; margin-left: 10px;}";
  html += ".mode-select{font-size: 18px; padding: 8px; width: 250px; text-align: center; border-radius: 5px; border: 1px solid #00ffcc; background: #444; color: #fff; margin-bottom: 15px;}</style>";

  // JavaScript to dynamically show/hide settings
  html += "<script>";
  html += "function updateForm() {";
  html += "  var mode = document.getElementById('mode') ? document.getElementById('mode').value : null;";
  html += "  if(!mode) return;";
  html += "  var penaltyDiv = document.getElementById('penalty-div');";
  html += "  var evenHint = document.getElementById('even-hint');";
  html += "  var roundsInput = document.getElementById('rounds-div');";
  
  html += "  if(mode === 'hardcore') { penaltyDiv.style.display = 'block'; }";
  html += "  else { penaltyDiv.style.display = 'none'; }";
  
  html += "  if(mode === 'whacamole' || mode === 'demo') { evenHint.style.display = 'none'; }"; 
  html += "  else { evenHint.style.display = 'block'; }";
  
  html += "  if(mode === 'demo') { roundsInput.style.display = 'none'; }"; 
  html += "  else { roundsInput.style.display = 'block'; }";
  
  html += "}";
  html += "window.onload = updateForm;"; 
  html += "</script>";
  html += "</head><body>";
  
  html += "<h1>⚡ Reaction Game ⚡</h1>";
  html += "<div class='stats'>" + webMessage + "</div><br>";

  // --- STATE 1: GAME IS ACTIVELY PLAYING ---
  if (gameActive) {
    html += "<br><a href='/stop' style='text-decoration: none;'><button class='btn btn-stop'>⏹ Stop Game & Return to Menu</button></a>";
  } 
  // --- STATE 2: GAME OVER SCREEN ---
  else if (gameOver) {
    html += "<br><a href='/restart' style='text-decoration: none;'><button class='btn'>🔄 Play Again</button></a><br>";
    html += "<a href='/reset' style='text-decoration: none;'><button class='btn btn-menu' style='margin-top: 15px;'>🏠 Main Menu (Change Settings)</button></a>";
  }
  // --- STATE 3: MAIN MENU (SETUP) ---
  else {
    html += "<form action='/start' method='GET'>";
    html += "<div style='margin-bottom: 15px;'>";
    
    html += "<label style='font-size: 18px; display: block; margin-bottom: 5px;'>Game Mode: </label>";
    html += "<select name='mode' id='mode' class='mode-select' onchange='updateForm()'>";
    html += "<option value='classic'>Classic Mode (No Penalty)</option>";
    html += "<option value='hardcore'>Hardcore Mode (Time Penalty)</option>";
    html += "<option value='whacamole'>1-Player Whac-A-Mole</option>";
    html += "<option value='demo'>Demo Mode (Endless Auto-Play)</option>";
    html += "</select><br><br>";

    html += "<div id='rounds-div'>";
    html += "<label style='font-size: 18px;'>Total Rounds: </label>";
    html += "<input type='number' name='rounds' class='input-box' value='" + String(totalRounds) + "' min='2' max='100'><br>";
    html += "<div id='even-hint'><small style='color: #aaa;'>Must be an EVEN number for 2-player modes</small></div><br>";
    html += "</div>";

    html += "<div id='penalty-div'>";
    html += "<label style='font-size: 18px;'>Hardcore Penalty (ms): </label>";
    html += "<input type='number' name='penalty' class='input-box' value='" + String(penaltyTime) + "' min='0' max='5000'>";
    html += "</div>";
    
    html += "</div>";
    
    html += "<button type='submit' class='btn'>🚀 Start New Game</button>";
    html += "</form>";
  }
  
  html += "</body></html>";
  
  server.send(200, "text/html", html);
}

// Resets back to the clean Main Menu
void handleReset() {
  gameOver = false;
  gameActive = false;
  webMessage = "Ready to play!<br>Select a mode and click 'Start Game'.";
  FastLED.clear();
  FastLED.show();
  
  server.sendHeader("Location", "/");
  server.send(303);
}

void handleStopGame() {
  gameActive = false;
  gameOver = false; 
  webMessage = "Game aborted. Ready to play!<br>Select a mode and click 'Start Game'.";
  FastLED.clear();
  FastLED.show();
  digitalWrite(BUZZER_PIN, LOW);
  Serial.println("Game manually stopped by user.");
  
  server.sendHeader("Location", "/");
  server.send(303);
}

// Reusable logic to start the round, used by both /start and /restart
void startGameRoutine() {
  roundsCompleted = 0;
  playerATotalTime = 0;
  playerBTotalTime = 0;
  playerAPresses = 0;
  playerACorrect = 0;
  playerBPresses = 0;
  playerBCorrect = 0;
  isGroupATurn = true;
  gameActive = true;
  gameOver = false;
  
  digitalWrite(BUZZER_PIN, HIGH);
  delay(200);
  digitalWrite(BUZZER_PIN, LOW);
  
  pickRandomTarget();
  turnStartTime = millis();

  // Set the initial web message layout immediately
  updateLiveWebMessage();
  
  server.sendHeader("Location", "/");
  server.send(303);
}

// Bypasses the form and instantly plays again with existing settings
void handleRestart() {
  Serial.println("Restarting game with same settings...");
  startGameRoutine();
}

void handleStartGame() {
  if (server.hasArg("mode")) {
    String mode = server.arg("mode");
    if (mode == "hardcore") currentMode = HARDCORE;
    else if (mode == "whacamole") currentMode = WHAC_A_MOLE;
    else if (mode == "demo") currentMode = DEMO;
    else currentMode = CLASSIC;
  }

  // Handle Rounds depending on Mode
  if (server.hasArg("rounds")) {
    totalRounds = server.arg("rounds").toInt();
    if (totalRounds < 2) totalRounds = 2; 
    
    // Throw error if classic/hardcore receives an odd number of rounds
    if (currentMode != WHAC_A_MOLE && currentMode != DEMO && totalRounds % 2 != 0) {
      String errHtml = "<html><head><meta charset='UTF-8'><meta name='viewport' content='width=device-width, initial-scale=1.0'>";
      errHtml += "<style>body{background-color: #222; color: #fff; font-family: Arial; text-align: center; margin-top: 50px;}";
      errHtml += "a{color: #00ffcc; text-decoration: none; font-size: 20px; border: 1px solid #00ffcc; padding: 10px 20px; border-radius: 5px; display: inline-block; margin-top: 20px;}</style></head>";
      errHtml += "<body><h2 style='color:#ff4444;'>⚠️ Error: Odd Number of Rounds!</h2>";
      errHtml += "<p style='font-size: 18px;'>Classic and Hardcore modes are 2-player games.</p>";
      errHtml += "<p style='font-size: 18px;'>You must enter an <b>EVEN</b> number of rounds so both players get equal turns.</p>";
      errHtml += "<a href='/'>⬅ Go Back to Menu</a></body></html>";
      
      server.send(200, "text/html", errHtml);
      return; 
    }
  }

  if (server.hasArg("penalty")) {
    penaltyTime = server.arg("penalty").toInt();
    if (penaltyTime < 0) penaltyTime = 0; 
  }

  Serial.println("Game started via Wi-Fi!");
  if(currentMode == CLASSIC) Serial.println("Mode: Classic Mode");
  if(currentMode == HARDCORE) Serial.println("Mode: Hardcore Mode");
  if(currentMode == WHAC_A_MOLE) Serial.println("Mode: Whac-A-Mole");
  if(currentMode == DEMO) Serial.println("Mode: Demo Mode (Endless)");
  
  startGameRoutine();
}

void setup() {
  Serial.begin(115200);
  
  Serial.println("\nStarting Wi-Fi Access Point...");
  WiFi.softAP(ssid, password);
  IPAddress IP = WiFi.softAPIP();
  Serial.print("Wi-Fi Started! Connect your phone to network: ");
  Serial.println(ssid);
  Serial.print("Then open your browser and go to IP: ");
  Serial.println(IP); 

  server.on("/", handleRoot);
  server.on("/start", handleStartGame);
  server.on("/stop", handleStopGame); 
  server.on("/reset", handleReset);     
  server.on("/restart", handleRestart); 
  server.begin();

  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  FastLED.addLeds<WS2812B, LED_PIN, COLOR_ORDER>(leds, NUM_LEDS);
  FastLED.setBrightness(BRIGHTNESS);
  FastLED.setMaxPowerInVoltsAndMilliamps(5, 300);

  for (int i = 0; i < 6; i++) {
    pinMode(buttonsA[i], INPUT_PULLUP);
    pinMode(buttonsB[i], INPUT_PULLUP);
  }

  randomSeed(analogRead(34)); 
  FastLED.clear();
  FastLED.show();
}

void loop() {
  server.handleClient();

  if (!gameActive) return;

  // --- DEMO MODE AUTO-PLAY LOGIC ---
  if (currentMode == DEMO) {
    if (millis() - turnStartTime >= demoDelay) {
      
      // 15% chance for the demo to make a "mistake"
      if (random(100) < 15) {
        int wrongIdx = random(0, 6);
        while (wrongIdx == activeTarget) { 
          wrongIdx = random(0, 6); 
        }
        
        int simulatedWrongButton = isGroupATurn ? buttonsA[wrongIdx] : buttonsB[wrongIdx];
        handleWrongHit(simulatedWrongButton);
        
        turnStartTime = millis();
        demoDelay = random(600, 901); // Random delay between 0.6s and 0.9s
      } else {
        int simulatedButton = isGroupATurn ? buttonsA[activeTarget] : buttonsB[activeTarget];
        handleHit(simulatedButton); 
      }
    }
    return; 
  }
  
  int currentButton = -1;
  
  if (currentMode == WHAC_A_MOLE) {
    currentButton = (activeTarget < 6) ? buttonsA[activeTarget] : buttonsB[activeTarget - 6];
  } else {
    currentButton = isGroupATurn ? buttonsA[activeTarget] : buttonsB[activeTarget];
  }

  bool correctPressed = false;
  int wrongPinPressed = -1;

  if (currentMode == WHAC_A_MOLE) {
    for (int i = 0; i < 6; i++) {
      if (digitalRead(buttonsA[i]) == LOW) {
        if (buttonsA[i] == currentButton) correctPressed = true;
        else if (wrongPinPressed == -1) wrongPinPressed = buttonsA[i];
      }
      if (digitalRead(buttonsB[i]) == LOW) {
        if (buttonsB[i] == currentButton) correctPressed = true;
        else if (wrongPinPressed == -1) wrongPinPressed = buttonsB[i];
      }
    }
  } else {
    const int* currentPlayerButtons = isGroupATurn ? buttonsA : buttonsB;
    for (int i = 0; i < 6; i++) {
      int checkPin = currentPlayerButtons[i];
      if (digitalRead(checkPin) == LOW) {
        if (checkPin == currentButton) {
          correctPressed = true;
          break;
        } else if (wrongPinPressed == -1) {
          wrongPinPressed = checkPin; 
        }
      }
    }
  }

  if (correctPressed) {
    handleHit(currentButton);
  } else if (wrongPinPressed != -1) {
    handleWrongHit(wrongPinPressed);
  }
}

void handleHit(int pin) {
  unsigned long turnDuration = millis() - turnStartTime;
  
  if (currentMode == WHAC_A_MOLE) {
    playerATotalTime += turnDuration;
    playerAPresses++;
    playerACorrect++;
  } else {
    if (isGroupATurn) {
      playerATotalTime += turnDuration;
      playerAPresses++;
      playerACorrect++;
    } else {
      playerBTotalTime += turnDuration;
      playerBPresses++;
      playerBCorrect++;
    }
  }

  digitalWrite(BUZZER_PIN, HIGH);
  fill_solid(leds, NUM_LEDS, CRGB::Green);
  FastLED.show();
  delay(150); 
  digitalWrite(BUZZER_PIN, LOW);
  
  FastLED.clear();
  FastLED.show();

  roundsCompleted++;
  
  while(digitalRead(pin) == LOW) {
    server.handleClient(); 
  } 
  delay(50); 

  // In DEMO mode, we skip the finishGame check so it loops endlessly
  if (currentMode != DEMO && roundsCompleted >= totalRounds) { 
    finishGame();
  } else {
    if (currentMode != WHAC_A_MOLE) isGroupATurn = !isGroupATurn; 
    
    pickRandomTarget();
    turnStartTime = millis(); 
    
    updateLiveWebMessage();
  }
}

void handleWrongHit(int pin) {
  if (currentMode == HARDCORE) {
    if (isGroupATurn) playerATotalTime += penaltyTime; 
    else playerBTotalTime += penaltyTime; 
  }

  if (currentMode == WHAC_A_MOLE) {
    playerAPresses++;
  } else {
    if (isGroupATurn) playerAPresses++;
    else playerBPresses++;
  }

  digitalWrite(BUZZER_PIN, HIGH);
  fill_solid(leds, NUM_LEDS, CRGB::Red);
  FastLED.show();
  delay(150); 
  digitalWrite(BUZZER_PIN, LOW);
  
  showTarget();

  updateLiveWebMessage();

  while(digitalRead(pin) == LOW) {
    server.handleClient(); 
  } 
  delay(50); 
}

void pickRandomTarget() {
  if (currentMode == WHAC_A_MOLE) {
    activeTarget = random(0, 12);
  } else {
    activeTarget = random(0, 6); 
  }
  
  if (currentMode == DEMO) {
    demoDelay = random(800, 1101); // Random delay between 0.6s and 0.9s
  }
  
  showTarget();
}

void showTarget() {
  FastLED.clear();
  int startIdx;
  
  if (currentMode == WHAC_A_MOLE) {
    startIdx = activeTarget * 16;
  } else {
    startIdx = isGroupATurn ? (activeTarget * 16) : (96 + (activeTarget * 16));
  }
  
  fill_solid(&leds[startIdx], 16, CRGB::Blue);
  FastLED.show();
}

void finishGame() {
  gameActive = false;
  gameOver = true; 
  FastLED.clear(); 
  FastLED.show();
  delay(200);

  float finalA = playerATotalTime / 1000.0;
  float finalB = playerBTotalTime / 1000.0;
  
  float accuracyA = (playerAPresses > 0) ? ((float)playerACorrect / playerAPresses) * 100.0 : 0.0;
  float accuracyB = (playerBPresses > 0) ? ((float)playerBCorrect / playerBPresses) * 100.0 : 0.0;

  Serial.println("\n--- GAME OVER ---");

  webMessage = "<b>--- GAME OVER ---</b><br>";

  if (currentMode == WHAC_A_MOLE) {
    float avgTime = finalA / totalRounds;
    
    Serial.print("Total Time: "); Serial.print(finalA); Serial.println(" seconds");
    Serial.print("Accuracy: "); Serial.print(accuracyA); Serial.println("%");
    
    webMessage += "<span style='color: #cc66ff; font-size: 16px;'>Played: Whac-A-Mole (" + String(totalRounds) + " Rounds)</span><br><br>";
    webMessage += "Total Time: " + String(finalA) + " sec<br>";
    webMessage += "Avg Time / Target: " + String(avgTime, 2) + " sec<br>";
    webMessage += "Accuracy: " + String(accuracyA, 1) + "%<br>";

    fill_solid(leds, NUM_LEDS, CRGB::Purple); 
  } else {
    Serial.print("Player A Time: "); Serial.print(finalA); Serial.println(" seconds");
    Serial.print("Player A Accuracy: "); Serial.print(accuracyA); Serial.println("%");
    Serial.print("Player B Time: "); Serial.print(finalB); Serial.println(" seconds");
    Serial.print("Player B Accuracy: "); Serial.print(accuracyB); Serial.println("%");

    String modeName = (currentMode == HARDCORE) ? "Hardcore Mode" : "Classic Mode";
    String settingsUsed = "Rounds: " + String(totalRounds);
    if (currentMode == HARDCORE) settingsUsed += " | Penalty: " + String(penaltyTime) + "ms";

    webMessage += "<span style='color: #00ffcc; font-size: 16px;'>Played: " + modeName + " (" + settingsUsed + ")</span><br><br>";
    webMessage += "Player A Time: " + String(finalA) + " sec | Accuracy: " + String(accuracyA, 1) + "%<br>";
    webMessage += "Player B Time: " + String(finalB) + " sec | Accuracy: " + String(accuracyB, 1) + "%<br><br>";

    if (finalA < finalB) {
      fill_solid(&leds[0], 96, CRGB::Green); 
      Serial.println("Winner: Player A");
      webMessage += "<span style='color: #00ff00;'>WINNER: Player A 🏆</span>";
    } 
    else if (finalB < finalA) {
      fill_solid(&leds[96], 96, CRGB::Green); 
      Serial.println("Winner: Player B");
      webMessage += "<span style='color: #00ff00;'>WINNER: Player B 🏆</span>";
    } 
    else {
      fill_solid(leds, NUM_LEDS, CRGB::Yellow); 
      Serial.println("Result: TIE!");
      webMessage += "<span style='color: #ffff00;'>RESULT: TIE! 🤝</span>";
    }
  }
  
  FastLED.show(); 

  for(int i = 0; i < 3; i++) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(200);
    digitalWrite(BUZZER_PIN, LOW);
    delay(100);
    server.handleClient(); 
  }
}