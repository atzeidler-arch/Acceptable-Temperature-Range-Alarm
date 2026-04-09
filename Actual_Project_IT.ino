/*  DOCUMENTATION
 *   
 *   Hawthorne, Daniel. 2018. IT105 Sensor Package: IT105_Sensor.ino.
 *   West Point, NY
 *   I used the code from our first sensor lab to record the temperature of the room at any given time.
 *   I adjusted the code to what I needed for the project but the general shell is the code from the lab.
 *  
 *   Arduino Project Hub: Use a Buzzer Module (Piezo Speaker) Using Arduino Uno. c2018. [cited 2019 APR 22].
 *   At this website I learned how to utilize the buzzer for my project. On this site they listed the code I needed
 *   to make the buzzer work and from there I manipulated the tone and duration of the buzzer along with when it went off.
 *   Available from: https://create.arduino.cc/projecthub/SURYATEJA/use-a-buzzer-module-piezo-speaker-using-arduino-uno-89df45
 */


#include <LiquidCrystal.h>
#include <Wire.h>

//pins used on the LCD panel
LiquidCrystal lcd(8, 9, 4, 5, 6, 7);

//global to track modes
volatile int mode_flag = 0;
/*  0: temp/user_rgb
    1: text/user_rgb
    2: temp/temp_rgb
    3: text/temp_rgb
    4: text/temp */

//globals to track inputs
const byte key_none = 0;
const byte key_select = 1;
const byte key_left = 2;
const byte key_up = 3;
const byte key_right = 4;
const byte key_down = 5;
volatile int lcd_key = 0;

//globals for rgb led
const byte led_power_pin = 2;
const byte led_red_pin = 11;
const byte led_green_pin = 10;
const byte led_blue_pin = 3;
volatile int red = 0;
volatile int green = 0;
volatile int blue = 0;
volatile int rgb_flag = 0; //0: red, 1: green, 2: blue

//global for temp sensor
const byte temp_sensor_pin = 1;

//globals for auto temp
volatile double high_temp = 78.0;
volatile double low_temp = 68.0;

//globals for scrolling text
const char scrolling_text[] = "My awesome sensor 2018! ";
const unsigned long scroll_speed = 500; //millis per character
volatile int text_index = 0;
volatile unsigned long seconds = 0;



//happens first, local scope
void setup(){
    
    //start the lcd library
    lcd.begin(16, 2);
    //set the pin modes for the rgb led
    pinMode(10,OUTPUT);
    pinMode(3,OUTPUT);
    pinMode(2,OUTPUT);
    pinMode(11,OUTPUT);
    
    disp_rgb(1);
}

//loops constantly after setup
void loop() {
    
    //read input
    lcd_key = read_LCD_buttons();

    //handle mode changes, other inputs handled in individual functions
    if(lcd_key == key_select){
        //clear the led
        red = 0;
        green = 0;
        blue = 0;
        set_led_rgb();
        //increment the mode flag
        mode_flag ++;
        //if in the last mode, return to the first
        if(mode_flag >=5) mode_flag = 0;
        //debounce, only at action
        delay(200);
    }

    //execute mode functions, default 0
    switch(mode_flag){
        //0: temp over user rgb
        case 0:{
            //update the entire row 0 with the temperature data
            temp(0);
            //conditionally update row 1, depending on key input
            user_rgb(1);
            break;
        }
        //1: text over user rgb
        case 1:{
            scroll_text(0);
            user_rgb(1);
            break;
        }
        //2: temp over temp rgb
        case 2:{
            temp(0);
            temp_rgb(1);
            break;
        }
        //3: text over temp rgb
        case 3:{
            scroll_text(0);
            temp_rgb(1);
            break;
        }
        //4: text over temp
        case 4:{
            scroll_text(0);
            temp(1);
        }
    }
}

int read_LCD_buttons(){
    int key, raw_key;
    raw_key = analogRead(0);
    
    key = 0;
    
    //raw vals v1.1: 0, 144, 329, 504, 741 | approx 50 
    if(raw_key < 50){
        key = key_right;
    } else if(raw_key < 250){
        key = key_up;
    } else if(raw_key < 450){
        key = key_down;
    } else if(raw_key < 650){
        key = key_left;
    } else if(raw_key < 850){
        key = key_select;
    }
    return key;
}

void temp(int row){ 
    lcd.setCursor(0, row);
    lcd.print("Temp: ");
    lcd.print(get_temp(), 1);
    lcd.print(" F      "); 
}

void scroll_text(int row){
    //local var to hold the text to be displayed
    char scrolled_text[16];
    int j = 0;
    //first position, given row
    lcd.setCursor(0, row);
    //first run
    if(seconds == 0){
        seconds = millis() / scroll_speed;
    }
    //if a second has passed since the last entry
    if(seconds < (millis() / scroll_speed)){
        j = text_index;
        //shift text
        for (int i = 0; i <= 15; i ++){
            //keep the text_index in bounds
            if(j >= strlen(scrolling_text)){
                j = 0;
            }
            scrolled_text[i] = scrolling_text[j];
            j ++;
        }
        //display text
        lcd.print(scrolled_text);
        //increment
        if(text_index >= strlen(scrolling_text)){
            text_index = 0;
        } else {
            text_index ++;
        }
        //update seconds
        seconds = millis() / scroll_speed;
    }
}

void user_rgb(int row){
    //check for button input from the LCD
    switch (lcd_key){
        case key_left:{
            red += 5;
            rgb_flag = 0;
            break;
        }
        case key_up:{
            green += 5;
            rgb_flag = 1;
            break;
        }
        case key_right:{
            blue += 5;
            rgb_flag = 2;
            break;
        }
        case key_down:{
            if(rgb_flag==0){
                red -= 5;
            }
            if(rgb_flag==1){
                green -= 5;
            }
            if(rgb_flag==2){
                blue -= 5;
            }
            break;
        }
    }
    //if any key is pressed
    if(lcd_key != key_none){
        disp_rgb(row);
        //debounce, only at action
        delay(200);
    }
}

void disp_rgb(int row){
    //update the led
    set_led_rgb();
    //update the row
    lcd.setCursor(0, row);
    lcd.print("R");
    lcd.print(red);
    lcd.print(" G");
    lcd.print(green);
    lcd.print(" B");
    lcd.print(blue);
    lcd.print("        ");
}

void temp_rgb(int row){
    //local vars
    double mid, temp, diff;
    temp = get_temp();
    
    //first entry
    if(high_temp == 0 && low_temp == 0){
        high_temp = temp + 1;
        low_temp = temp - 1;
    }

    //calc the diff and mid
    mid = (high_temp + low_temp) / 2;
    diff = high_temp - low_temp;
    
    //lowest | blue 000020
    if(temp <= low_temp){
        red = 0;
        green = 0;
        blue = 50;
        int buzzer = A0;
        pinMode(buzzer, OUTPUT);
        tone(buzzer, 1300); 
        delay(200);
        tone(buzzer, 1200);
        delay(200);        
        noTone(buzzer);     
        delay(1);    
    }
   
    //mid 1/5 | green 002000
    if (temp > 68.0 and temp < 78.0) {
        red = 0;
        green = 30;
        blue = 0;
   
    }
   
    //highest | red 200000
    if(temp >= high_temp){
        red = 50;
        green = 0;
        blue = 0;
        int buzzer = A0;
        pinMode(buzzer, OUTPUT);
        tone(buzzer, 1300); 
        delay(200);
        tone(buzzer, 1200);
        delay(200);        
        noTone(buzzer);     
        delay(1);    
    }
    
    //update the led
    set_led_rgb();
    
    //update display
    lcd.setCursor(0, row);
    lcd.print("Lo: ");
    lcd.print(low_temp, 1);
    lcd.print(" Hi:");
    lcd.print(high_temp, 1); 
}

double get_temp(){
    int reading;
    double volt_supply = 5.0; //use 3.3 for 3.3 volt supply
    double voltage;
    double sum_c = 0.0;
    double temp_c;
    double temp_f;

    //take 100 temp samples
    for(int i = 0; i < 100; i++){
      //read the temp_sensor_pin
      reading = analogRead(temp_sensor_pin);
  
      //convert to voltage
      voltage = reading / 1024.0 * volt_supply;
  
      //sum and convert to Celsius at 10 mv per degree
      sum_c = sum_c + ((voltage - 0.5) * 100.0);

      delay(1);
    }

    //average the Celsius samples
    temp_c = (sum_c / 100);
  
    //convert to Fahrenheit
    temp_f = (temp_c * 9.0 / 5.0) + 32.0;

    //return temp_f
    return temp_f;
}

void set_led_rgb(){
    //set power if we have colors, otherwise disable it
    if(red > 0 || green > 0 || blue > 0){
        digitalWrite(led_power_pin, HIGH);
    } else {
        digitalWrite(led_power_pin, LOW);
    }
    //correct oob values
    if(red > 255) red = 255;
    if(red < 0) red = 0;
    if(green > 255) green = 255;
    if(green < 0) green = 0;
    if(blue > 255) blue = 255;
    if(blue < 0) blue = 0;
    //set the led rgb
    analogWrite(led_red_pin,(255-red));
    analogWrite(led_green_pin,(255-green));
    analogWrite(led_blue_pin,(255-blue));
}
