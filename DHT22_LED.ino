#include <DHT.h>

#define DHTPIN 2  
#define DHTTYPE DHT22
#define LEDPIN 13

DHT dht(DHTPIN, DHTTYPE);

unsigned long now;
unsigned long prev;
float h;
float t;

void setup() 
{ 
   Serial.begin(9600);
   Serial.println("Test DHT22 sensor");
   dht.begin(); 
   pinMode(LEDPIN, OUTPUT);
}

void loop() 
{
  now = millis();

  if ((now - prev) > 2000)
  {  
    prev = now;

    h = dht.readHumidity();
    t = dht.readTemperature();

    if (isnan(h) || isnan(t)) 
    {
       Serial.println("Read failed!");
       return;
    }

    Serial.print("Temperature is ");
    Serial.print(t);
    Serial.println(" Celsius");

    Serial.print("Humidity is ");
    Serial.print(h);
    Serial.println(" percentage");

    if (t > 35)
    {
        digitalWrite(LEDPIN, HIGH);
        Serial.println("LED ON");
    }
    else
    {
        digitalWrite(LEDPIN, LOW);
        Serial.println("LED OFF");
    }
  }
}