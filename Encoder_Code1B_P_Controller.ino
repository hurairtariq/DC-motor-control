#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 4); // I2C address 0x27, 16 column and 4 rows

#define outputA 2
#define outputB 3
#define PPR 7   // Encoder pulses per revolution 7
#define GR 150.95  // Gear Ratio of motor 151
long counter = 0;
String currentDir ="";
int vin;
void setup() {
pinMode(outputA,INPUT);
pinMode(outputB,INPUT);
pinMode(8,INPUT_PULLUP);
pinMode(9,OUTPUT);
pinMode(10,OUTPUT);
Serial.begin(500000);
delay(2000);
lcd.init(); // initialize the lcd
lcd.backlight();
lcd.clear();                 // clear display
lcd.setCursor(0, 0);         // move cursor to   (0, 0)
lcd.print("refCount: ");        // print message at (0, 0)
lcd.setCursor(0, 1);         // move cursor to   (0, 0)
lcd.print("Count: ");        // print message at (0, 0)

attachInterrupt(digitalPinToInterrupt(outputA), COUNTER, RISING);
}
 
void loop() {
long y;
int pot=analogRead(A0);
long refCount=map(pot,1023,0,0,2000);
int kp=10;
long error=refCount-counter;
long vin=kp*error;
//Serial.println(vin);
//Serial.println("IDLE");
//bool dirButton=digitalRead(8);
y=map(vin,kp*refCount,0,255,50);
if(error>=0){
analogWrite(9,y); //Generate PWM Signal
digitalWrite(10,LOW);}
if(error<=0){
analogWrite(10,y);
digitalWrite(9,LOW);}
lcd.setCursor(10, 0);         // move cursor to   (0, 0)
lcd.print(refCount);        // print message at (0, 0)
lcd.setCursor(7, 1);         // move cursor to   (0, 0)
lcd.print(counter);        // print message at (0, 0)

}

void COUNTER()
{
 int x= digitalRead(outputB);
    if(x==0) 
    {
    counter ++;
    //currentDir ="CW";
    } 
    else
    {
    counter --;
    //currentDir ="ACW";
    }
//Serial.print("Direction: ");
//Serial.print(currentDir);
//Serial.print(" | Counter: ");
//Serial.println(counter);

//Serial.println(x); 
}
