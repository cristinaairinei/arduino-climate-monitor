#include <LiquidCrystal_74HC595.h>
#include <DHT.h>

// LCD configuration using the shift register
LiquidCrystal_74HC595 lcd(2, 4, 3, 4, 5, 0, 1, 2, 3);

// DHT11 sensor configuration
#define DHTPIN 5
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

void setup() {
    lcd.begin(16, 2);
    lcd.clear();
    lcd.print("Climate Logger");
    lcd.setCursor(0, 1);
    lcd.print("Initializing...");

    dht.begin();
    delay(2000);
    lcd.clear();
}

void loop() {
    float humidity = dht.readHumidity();
    float temperature = dht.readTemperature();

    // check for sensor errors
    if (isnan(humidity) || isnan(temperature)) {
        lcd.setCursor(0, 0);
        lcd.print("Sensor Error!   ");
        lcd.setCursor(0, 1);
        lcd.print("Check DHT wires ");
        delay(2000);
        return;
    }

    // row 1: temperature
    lcd.setCursor(0, 0);
    lcd.print("Temp: ");
    lcd.print(temperature, 1);
    lcd.print((char)223);
    lcd.print("C       ");

    // row 2: humidity
    lcd.setCursor(0, 1);
    lcd.print("Humid: ");
    lcd.print(humidity, 1);
    lcd.print("%       ");

    // update every 2.5 seconds
    delay(2500);
}
