// =====================================================================
//  Hardware:
//    Servo A        → Left Servo  (brighter button)
//    Servo B        → Right Servo  (dimmer button)
//    LED:     Common ANODE → 5V (VCC)
//             R leg → 180Ω → Pin 3
//             G leg → 100Ω → Pin 5
//             B leg → 100Ω → Pin 6
// =====================================================================

#include <Servo.h>

// ── Pin definitions ──────────────────────────────────────────────────
#define PIN_SERVO_A   9
#define PIN_SERVO_B   10

#define LED_R         3    // PWM — red channel
#define LED_G         5    // PWM — green channel
#define LED_B_PIN     6    // PWM — blue channel (B_PIN avoids clash with Servo B)

// Angles for the regular positions used throughout code 
#define A_REST        87   // relaxed, arm raised
#define A_READY       60   // leaning forward, poised
#define A_PRESS       35   // finger fully down on button
#define A_LED         115

#define B_REST        95   // relaxed, arm raised
#define B_READY       130  // leaning forward, poised
#define B_PRESS       147  // finger fully down on button
#define B_LED         70   

// ── LED brightness levels  (warm-white palette) ───────────────────────
//   0 = Off  |  1 = Dim  |  2 = Mid  |  3 = Full
int ledLevel = 0;

const uint8_t WARM[5][3] = {
  {   0,   0,   0 },   // 0 – Off
  {  18,   8,   2 },   // 1 – Dim        faint amber glow
  {  55,  30,  10 },   // 2 – Mid        warm yellow-white
  {  85,  65,  35 },   // 3 – Full       blazing warm white
  { 100, 100, 100 }    // 4 - MAX 
};

Servo servoA;
Servo servoB;

// Apply current ledLevel to the physical LED
void applyLED() {
  analogWrite(LED_R,     255 - WARM[ledLevel][0]);
  analogWrite(LED_G,     255 - WARM[ledLevel][1]);
  analogWrite(LED_B_PIN, 255 - WARM[ledLevel][2]);
}

void LEDtest(){
  for (int i = 0; i < 5; i++){
    ledLevel = i;
  applyLED();
  delay(1000);
  }
}
// Raw RGB override (used for the finale colour seizure)
void setLEDRaw(uint8_t r, uint8_t g, uint8_t b) {
  analogWrite(LED_R,     255 - r);
  analogWrite(LED_G,     255 - g);
  analogWrite(LED_B_PIN, 255 - b);
}

// Servo movement functions for consistent style and LED control

// Smooth sweep - stepDelay controls timing: 5=quick  15=normal  25=slower (any timing can be used)
void sweep(Servo &srv, int fromAngle, int toAngle, int stepDelay) {
  int step = (fromAngle < toAngle) ? 1 : -1;
  for (int pos = fromAngle; pos != toAngle + step; pos += step) {
    srv.write(pos);
    delay(stepDelay);
  }
}

// Instant snap with optional settle
void snap(Servo &srv, int angle, int settleMs = 150) {
  srv.write(angle);
  delay(settleMs);
}

// Emotion wiggle at a position  
void wiggle(Servo &srv, int center, int amount, int reps, int speed = 70) {
  for (int i = 0; i < reps; i++) {
    srv.write(center + amount);
    delay(speed);
    srv.write(center - amount);
    delay(speed);
  }
  srv.write(center);
  delay(80);
}

// Physical button press + advance LED one step UP  (Servo A's button)
// Based on the supplied pressButton signature — adapted as a named wrapper
void pressButton(Servo &srv, int pressAngle, int returnAngle,
                 int holdMs = 100, int returnMs = 220) {
  srv.write(pressAngle);
  delay(holdMs);
  ledLevel = (ledLevel + 1) % 5;   // Off→Dim→Mid→Full→Off→…
  applyLED();
  srv.write(returnAngle);
  delay(returnMs);
}

void pressA(int holdMs = 100, int returnMs = 120) {
  pressButton(servoA, A_PRESS, A_READY, holdMs, returnMs);
}

void pressDown(Servo &srv, int pressAngle, int returnAngle,
               int holdMs = 100, int returnMs = 220) {
  srv.write(pressAngle);
  delay(holdMs);
  ledLevel = (ledLevel - 1) % 5;   // +3 mod 4 == −1 mod 4
  applyLED();
  srv.write(returnAngle);
  delay(returnMs);
}

void pressB(int holdMs = 100, int returnMs = 120) {
  pressDown(servoB, B_PRESS, B_READY, holdMs, returnMs);
}

void blowout() {
  setLEDRaw(  0,  30, 180);   delay(200);   // deep blue surge
  setLEDRaw( 60, 120, 180);   delay(120);   // blue climbing
  setLEDRaw(180, 180, 180);   delay(80);   // almost there—
  setLEDRaw(255, 255, 255);   delay(40);   // ✦ POP ✦
  ledLevel = 0;                            // anchor fade math to MAX
  applyLED();                              // then nothing
}

// Animation Scenes for servo movements and LED control
void scene_1(){
  snap(servoA, A_LED);
  
  pressA(120, 120);
  pressA(120, 120);
  pressA(120, 120);   

  wiggle(servoA, A_LED, 6, 3, 50);           
  sweep(servoA, A_LED, A_REST, 15);
  delay(100);

  wiggle(servoB, B_REST, 12, 3, 55);           

  pressB(80, 120);
  pressB(80, 120);
  snap(servoB, B_REST, 200);
  pressDown(servoB, B_PRESS, B_REST, 200, 300);
       
  delay(300);
}

void scene_2(){
  wiggle(servoA, A_REST, 7, 2, 65);
  sweep(servoA, A_REST, A_READY, 14);

  pressA(110, 150);
  pressA(110, 120);
  pressA(110, 120);
  pressA(110, 120);
  snap(servoB, 30);
  sweep(servoA, A_READY, A_REST, 20);
  wiggle(servoA, A_REST, 3, 3);
  delay(100);

  wiggle(servoB, B_REST, 7, 2, 100);           
  sweep(servoB, B_REST, B_READY, 3);          

  pressB(150, 150);  
  pressB(150, 150);   
  pressB(200, 100);

  sweep(servoB, B_READY, B_REST, 5);   
  wiggle(servoB, B_REST, 5, 2, 120);
  wiggle(servoB, B_LED, 3, 3, 80);       
  delay(100);

  sweep(servoA, A_REST, A_READY, 12);
  wiggle(servoA, A_READY, 6, 2, 50);           

  pressA(100, 100);   
  pressA(100, 100);   

  sweep(servoA, A_READY, A_LED, 5);
  delay(100);

  sweep(servoB, B_REST, B_READY, 5);
  pressB(90, 80);    
  snap(servoA, A_REST);
  sweep(servoB, B_READY, B_REST, 20);
  delay(150);
}
 
void scene_3(){
  ledLevel = 2;
  sweep(servoA, A_REST, A_READY, 9);
  pressA(80, 80);  
  pressButton(servoA, A_PRESS, A_REST, 200, 100);  
  delay(50);

  sweep(servoB, B_REST, B_READY, 7);

  pressB(65, 130);   pressB(65, 130);
  pressA(65, 130);   pressB(65, 120);   pressA(65, 100); 
  pressB(55, 110);   pressA(55, 110);   
  pressB(55, 90);    pressB(45,  90);
  pressDown(servoB, B_PRESS, B_LED, 40, 120);      

  servoA.write(A_REST);
  servoB.write(B_REST);
  delay(50);
  wiggle(servoA, A_REST, 5, 4, 50);
  wiggle(servoB, B_REST, 10, 3, 100);
}

void scene_4(){
  sweep(servoA, A_REST, 130, 10);
  servoA.write(A_PRESS);
  delay(100);
  for (int i = 0; i < 5; i++){
    ledLevel += 1; 
    applyLED();   
    delay(200);
  }
  snap(servoB, B_PRESS);

  // color sequence for LED chaos
  const uint8_t RAINBOW[7][3] = {
    { 85,   0,   0 },   // Red
    { 85,  37,   0 },   // Orange
    {  0,  85,   0 },   // Green
    {  0,  60,  85 },   // Cyan
    { 30,   0,  85 },   // Violet
    { 85,   0,  47 },   // Hot pink
    {  0,   0,  85 }    // Blue 
  };

  // Fast colour seizure — servos twitch in horror
  for (int cycle = 0; cycle < 5; cycle++) {
    for (int c = 0; c < 6; c++) {
      setLEDRaw(RAINBOW[c][0], RAINBOW[c][1], RAINBOW[c][2]);
      delay(80);
      if( cycle == 4){
        servoA.write((c % 2 == 0) ? 120 : 130);
        servoB.write((c % 2 == 0) ?  30 : 50);
      }
    }
    if (cycle == 0){
      servoA.write(A_LED);
      servoB.write(B_LED);
    } else if (cycle == 2){
      servoA.write(A_REST);
      servoB.write(B_REST);      
    }
  }
  pressA(300, 100);
  blowout();

  sweep(servoA, A_REST, A_LED, 22);
  sweep(servoB, B_REST, B_LED, 22);
}

void setup() {
  servoA.attach(PIN_SERVO_A);
  servoB.attach(PIN_SERVO_B);

  pinMode(LED_R,     OUTPUT);
  pinMode(LED_G,     OUTPUT);
  pinMode(LED_B_PIN, OUTPUT);

  applyLED();                   // LED off at start

  snap(servoA, A_REST, 500);   // both servos wake to rest
  snap(servoB, B_REST, 500);
  delay(1500);                  // dramatic opening pause

  //LEDtest();
  scene_1();
  scene_2();
  scene_3();
  scene_4();
}

void loop(){

}
