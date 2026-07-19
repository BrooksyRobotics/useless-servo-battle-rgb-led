# useless-servo-battle-rgb-led
Two servos fight over light level and the LED goes colorful when pushed to it's limits. 

Buttons are just props.  All the LED controls are driven by code and timing with servos.

## Hardware:
  
Positional servos needed to receive angle controls
- Servo A        → Left Servo  (brighter button)
- Servo B        → Right Servo  (dimmer button)

RGB LED: 4 leg - longest leg is common Anode (confirm your RGB is common anode or cathode)
  - R leg → Resistor 180Ω → Pin 3
  - Common ANODE → 5V (VCC) 
  - G leg → Resistor 100Ω → Pin 5
  - B leg → Resistor 100Ω → Pin 6

### Parts list with -- Amazon Affiliate links -- 
Arduino Starter kit used for several components
- ELEGOO Uno R3 Most Complete Starter kit: https://amzn.to/4rYCt2i
- RGB LED - https://amzn.to/4wUk4H2
- Metal MG90S Servo Micro - https://amzn.to/3TrWv9U

<img width="600" height="600" alt="useless RGB LED battle" src="https://github.com/user-attachments/assets/642e9129-f081-4d5a-b119-f0428926e51d" />
