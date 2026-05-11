int RPwm = 11; int RDir = 13; int LPwm = 3; int LDir = 12;
int LSens = A2; int RSens = A4; int MSens = A3; int LFSens = A5; int RFSens = 4;
int LLine = A0; int RLine = A1;

unsigned long escapeStartTime = 0;
int escapeState = 0;   
int escapeTurnDir = 0; 
int lastSeenDir = 1;   

void setup() {
  pinMode(RPwm, OUTPUT); pinMode(RDir, OUTPUT); pinMode(LPwm, OUTPUT); pinMode(LDir, OUTPUT);
  pinMode(LSens, INPUT); pinMode(RSens, INPUT); pinMode(MSens, INPUT); pinMode(LFSens, INPUT); pinMode(RFSens, INPUT);
  pinMode(LLine, INPUT); pinMode(RLine, INPUT);
}

void loop() {
  unsigned long currentMillis = millis();
  bool leftLine = digitalRead(LLine); bool rightLine = digitalRead(RLine);
  
  
  if ((leftLine || rightLine) && escapeState == 0) { 
    escapeState = 1; 
    escapeStartTime = currentMillis;
    if (leftLine) escapeTurnDir = 1; 
    else escapeTurnDir = 2;         
  }
  
  if (escapeState == 1) {
    setMotors(255, LOW, 255, LOW); 
    if (currentMillis - escapeStartTime >= 150) {
      escapeState = 2; 
      escapeStartTime = currentMillis;
    }
    return; 
  } 
  else if (escapeState == 2) {
    if (escapeTurnDir == 1) setMotors(255, HIGH, 255, LOW); 
    else setMotors(255, LOW, 255, HIGH); 
    
    if (currentMillis - escapeStartTime >= 150) {
      escapeState = 0; 
    }
    return;
  }
  
  bool leftDetect = digitalRead(LSens); bool rightDetect = digitalRead(RSens); 
  bool midDetect = digitalRead(MSens); bool leftFrontDetect = digitalRead(LFSens); bool rightFrontDetect = digitalRead(RFSens);
  
  
  if (rightDetect || rightFrontDetect) lastSeenDir = 1;
  else if (leftDetect || leftFrontDetect) lastSeenDir = 2;

 
  if (rightDetect && (midDetect || rightFrontDetect || leftFrontDetect)) {
    setMotors(255, HIGH, 100, HIGH); 
  } 
  else if (leftDetect && (midDetect || leftFrontDetect || rightFrontDetect)) {
    setMotors(100, HIGH, 255, HIGH); 
  } 
 
  else if (midDetect || leftFrontDetect || rightFrontDetect) {
    setMotors(255, HIGH, 255, HIGH); 
  } 
  
  else if (rightDetect) {
    setMotors(255, HIGH, 255, LOW); 
  } 
  else if (leftDetect) {
    setMotors(255, LOW, 255, HIGH); 
  } 
  
  else {
    
    if (lastSeenDir == 1) setMotors(110, HIGH, 110, LOW); 
    else setMotors(110, LOW, 110, HIGH); 
  }
}

void setMotors(int leftSpeed, bool leftDir, int rightSpeed, bool rightDir) {
  analogWrite(LPwm, leftSpeed); digitalWrite(LDir, leftDir);
  analogWrite(RPwm, rightSpeed); digitalWrite(RDir, rightDir);
}