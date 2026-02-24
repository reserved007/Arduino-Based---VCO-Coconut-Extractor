/*

VCO Extractor


*/


#include <dht.h> 
#include <LiquidCrystal_I2C.h>
#include <Wire.h> 

LiquidCrystal_I2C lcd(0x27,20,4);  // set the LCD address to 0x27 for a 20 chars and 4 line display
// Include library


#define laser 2
#define sensor 3
#define relay4 4        //Fan
#define relay3 5        //Ultrasonic
#define relay2 6        //Solenoid Valve
#define relay1 7        //Heater
#define outPin 8        // Defines pin number to which the sensor is connected
#define ACFan 9         // AC Fan

#define setBtn A0
#define UpBtn A1        // Defines pin number to which the sensor is connected

dht DHT;                // Creates a DHT object
unsigned long currentTime;
unsigned long lastTime;


int buttonState1;                     // the current reading from the input pin
int lastButtonState1 = LOW;           // the previous reading from the input pin
int buttonState2;                     // the current reading from the input pin
int lastButtonState2 = LOW;           // the previous reading from the input pin
// milliseconds, will quickly become a bigger number than can be stored in an int.
unsigned long lastDebounceTime1 = 0;  // the last time the output pin was toggled
unsigned long debounceDelay1 = 50;    // the debounce time; increase if the output flickers
unsigned long lastDebounceTime2 = 0;  // the last time the output pin was toggled
unsigned long debounceDelay2 = 50;    // the debounce time; increase if the output flickers
int i,j,k;
bool start = false;
bool thermo = false;
bool thermo2 = false;

bool level = false;
bool level1 = false;
bool level2 = false;
bool heater = false;
extern volatile unsigned long timer0_millis;
//bool value ;
bool settle = false;
bool extract = false;
bool debug = false;
bool debug_print = true;

void setup() {
  Serial.begin(9600);
  lcd.init();                      // initialize the lcd 
  lcd.backlight();

  lcd.setCursor(2,0);
  lcd.print("VCO EXTRACTOR");
  lcd.setCursor(5,1);
  lcd.print("MACHINE");
  if(debug_print) Serial.println("VCO Extractor");

  pinMode(relay1,OUTPUT); // Heater
  pinMode(relay2,OUTPUT); // Solenoid Valve
  pinMode(relay3,OUTPUT); // Ultrasonic
  pinMode(relay4,OUTPUT); // Fan
  pinMode(laser, OUTPUT);
  pinMode(ACFan, OUTPUT);
  pinMode(sensor, INPUT);
  pinMode(setBtn, INPUT_PULLUP);
  pinMode(UpBtn, INPUT_PULLUP);
  
  digitalWrite(relay1,HIGH);
  digitalWrite(relay2,HIGH);
  digitalWrite(relay3,LOW);
  digitalWrite(relay4,LOW);
  digitalWrite(laser, HIGH);
  digitalWrite(ACFan, HIGH);
  delay(3000);
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Set Time(min)");
  lcd.setCursor(0,1);
  lcd.print(i);
  if(debug_print)Serial.println("Set Time:");

}

void loop() {

  int reading1 = digitalRead(setBtn);
  int reading2 = digitalRead(UpBtn);

  if(debug_print){
      //Serial.print(reading1);
      //Serial.println(reading2);
  }
  if (reading1 != lastButtonState1) {
    lastDebounceTime1 = millis();

  }

  if ((millis() - lastDebounceTime1) > debounceDelay1) {
    if (reading1 != buttonState1) {
      buttonState1 = reading1;

        if (buttonState1 == LOW) {
        /* Input Statement*/
          if(i<=0 | i > 59 ){
              start = false;
              lcd.setCursor(0,1);
              lcd.print("Data Invalid!");
              digitalWrite(relay2,HIGH);
              digitalWrite(relay3,LOW);
              delay(2000);
              lcd.clear();
              lcd.setCursor(0,0);
              lcd.print("Set Time(Min)");
              lcd.setCursor(0,1);
              lcd.print(i);
              if(debug_print) Serial.println("Set Time");
          
            }else{

              start = true;
              thermo = false;
              heater = true;
              timer0_millis=0;
              //digitalWrite(relay1,LOW); //heater
              //digitalWrite(relay2,LOW); //EV
              digitalWrite(relay3,HIGH);  // ultrasonic
              digitalWrite(relay4,HIGH);  // ultrasonic
              digitalWrite(ACFan, LOW);
              lcd.clear();         
              if(debug_print) Serial.println("Start");
            }
          }
        }
    }


  if (reading2 != lastButtonState2) {
    lastDebounceTime2 = millis();

  }

/* Increment Time*/
  if ((millis() - lastDebounceTime2) > debounceDelay2) {
    if (reading2 != buttonState2) {
      buttonState2 = reading2;

      if (buttonState2 == LOW) {
        /* Input Statement*/
        start = false;

        i++;
        lcd.clear();
        lcd.setCursor(0,0);
        lcd.print("Set Time(min)");
        lcd.setCursor(0,1);
        lcd.print(i);
          if(debug_print){
              Serial.print("Set Time:");
              Serial.println(i);
          }
        }
    }
  }


/* Main Loop */

 if(start){ 
 
  int readData = DHT.read11(outPin);

  int t = DHT.temperature;        // Read temperature
  float h = DHT.humidity;         // Read humidity
//  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Temp:");
  lcd.print(t);
  lcd.print((char)223);//shows degrees character
  lcd.print("C");
//  lcd.setCursor(12,0);
//  lcd.print("40Hz");

  //Serial.print("Temperature = ");
  //Serial.print(t);
  //Serial.print("°C | ");
  //Serial.print((t*9.0)/5.0+32.0);        // Convert celsius to fahrenheit
  //Serial.println("°F ");
  //Serial.print("Humidity = ");
  //Serial.print(h);
  //Serial.println("% ");
  //Serial.println("");

  //  delay(2000); // wait two seconds
  currentTime = millis();
  int Seconds = ( currentTime /1000 ); 
  int Minutes = ( millis()/1000 ) / 60;
  int Hours = ( ( millis()/1000 ) / 60 ) / 60;

  if(!thermo & !level){
      lcd.setCursor(0,1);
      //lcd.print(Hours);
      //lcd.print("Time(min):");
      lcd.print("Time Rem(min):");
      lcd.setCursor(15,1);
      //lcd.print(Minutes);
      lcd.print(i-Minutes);
      //lcd.print(":");
      //lcd.setCursor(7,1);
      //lcd.print(Seconds);
      if(debug_print){
        Serial.print("Minutes:");
        Serial.print(Minutes);
        Serial.print(",Seconds:");
        Serial.print(Seconds);
        Serial.print(",i:");
        Serial.print(i);
        Serial.print(",Countdown:");
        Serial.println(i-Minutes);
      }
  }
  
  if(Minutes >= i){
        digitalWrite(relay3, LOW);  
        if(debug_print)Serial.println("Stop");
        thermo = true;

  }
//    if(!debug){
        if(thermo & !settle){
          lcd.clear();
/*          lcd.setCursor(0,1);
          lcd.print("Settling.");
          lcd.clear();
          lcd.setCursor(0,1);
          lcd.print("Settling..");
          lcd.clear();
          lcd.setCursor(0,1);
          lcd.print("Settling...");
          lcd.clear();
          lcd.setCursor(0,1);
          lcd.print("Settling....");
          lcd.clear();
          lcd.setCursor(0,1);
          lcd.print("Settling.....");
          lcd.clear();
          lcd.setCursor(0,1);
          lcd.print("Settling......");  
          lcd.clear();
          lcd.setCursor(0,1);
          lcd.print("Settling.......");
          lcd.clear();
          lcd.setCursor(0,1);
          lcd.print("Settling........");
          lcd.clear();*/
          lcd.setCursor(0,1);
          lcd.print("Settling.........");
          if(debug_print) Serial.println("Settling.........");
          settle = true;
        }
//    }
  if(thermo & level){
      if(debug_print){
        Serial.print("Countdown:");
        Serial.println(i+1);
      }
      if(Minutes >= (i+1)){ // change 1 to 60 minutes
        thermo2 = true;  
        digitalWrite(relay1,HIGH);//heater OFF
        digitalWrite(relay2, LOW);//valve ON
        if(debug_print) Serial.println("Valve ON"); 
        level1 = true; 
        if(debug_print) Serial.println("For 60 min Finished.."); 
      //if(level1 & !extract){
        lcd.clear();
        lcd.setCursor(0,1);
        lcd.print("Extracting VCO...");   
       // delay(3000);
      //  extract  = true;
      //}

      
      }

  
  }

if(!debug){

    if(heater & !thermo2){
      if(t>35){
          //lcd.setCursor(0,0);
          //lcd.print("Heater OFF");
          digitalWrite(relay1, HIGH); //Heater OFF 
      }else if(t<35){
          digitalWrite(relay1, LOW);
          if(debug_print) Serial.println("HeaterOn");  
      }
    }else{
      digitalWrite(relay1, HIGH); //Heater OFF  
    }

 bool value = digitalRead(sensor);
// value = digitalRead(sensor);


    if(thermo & !thermo2){
    //   Serial.println("For 60 minutes Activation.."); 
    //   Serial.println("Clear VCO check for Solenoid ON"); 
    //     Serial.print("value:"); 
    //     Serial.println(value); 

        if (value == 1) {

        // digitalWrite(relay2, LOW);//valve ON
            if(debug_print) Serial.println("Level OFF"); 
            level = true;
        }else{
           level = false;
        //digitalWrite(relay2, HIGH); //valve OFF
            if(debug_print) Serial.println("Level ON");  
        }
      }
    }
 }
//END of Start

 bool value1 = digitalRead(sensor);

  if(!debug){

    if(thermo & thermo2){
      //   Serial.println("60 minutes OK.."); 
      //   Serial.println("Clear VCO check for Solenoid OFF"); 
      //     Serial.print("value1:"); 
      //     Serial.println(value1); 
          if (value1 == 1) {
        //    digitalWrite(relay2, LOW);//valve ON
        //    Serial.println("Level OFF"); 
              level1 = true;
          }else{
              level1 = false;
            //digitalWrite(relay2, HIGH); //valve OFF
            // Serial.println("Level ON");  
          }
    }


    if(level1){
        heater = false;
        thermo = false;
        thermo2 = false;
        
        level1 = false;
        level2 = true;
        settle  = false;        
        extract = false;
        start = false;
        if(debug_print) Serial.println("Valve OFF");  
       // digitalWrite(relay2,HIGH);// valve OFF
        digitalWrite(relay4,LOW); // Fan OFF
        digitalWrite(ACFan, HIGH); //AC Fan OFF
        if(debug_print) Serial.println("Heater OFF");
        timer0_millis=0;
/*        lcd.clear();
        lcd.setCursor(0,0);
        lcd.print("Completed!!");
        delay(3000);
        lcd.clear();
        lcd.setCursor(2,0);
        lcd.print("VCO EXTRACTOR");
        lcd.setCursor(5,1);
        lcd.print("MACHINE");
        delay(3000);       
        lcd.clear();
        lcd.setCursor(0,0);
        lcd.print("Set Time(Min)");
        lcd.setCursor(0,1);
        lcd.print(i);*/
    }

    bool value2 = digitalRead(sensor);

    while(level2){
      value2 = digitalRead(sensor);
        if (value2 == 1) {
        //  digitalWrite(relay2, LOW);//valve ON
        //  Serial.println("Level OFF"); 
        }else{
            digitalWrite(relay2, HIGH); //valve OFF
            //Serial.println("Valve OFF");  
            level2 = false;
            level = false;
            start = false;
            i = 0;
            lcd.clear();
            lcd.setCursor(0,0);
            lcd.print("Completed!!");
            delay(2000);
            lcd.clear();
            lcd.setCursor(2,0);
            lcd.print("VCO EXTRACTOR");
            lcd.setCursor(5,1);
            lcd.print("MACHINE");
            delay(2000);       
            lcd.clear();
            lcd.setCursor(0,0);
            lcd.print("Set Time(Min)");
            lcd.setCursor(0,1);
            lcd.print(i);   
            break;
        }
     }
  }else if(debug & start & thermo &level1){
            level2 = false;
            level = false;
            heater = false;
            thermo = false;
            thermo2 = false;
            
            level1 = false;
            settle  = false;        
            extract = false;
            start = false;
            i = 0;
            if(debug_print) Serial.println("Completed!!");
            delay(2000);
            if(debug_print) Serial.println("VCO EXTRACTOR MACHINE");
            delay(2000);       
            if(debug_print) {
              Serial.print("Set Time(Min):");
              Serial.println(i);   
            }
    
  }
  lastButtonState1 = reading1;
  lastButtonState2 = reading2;
}
