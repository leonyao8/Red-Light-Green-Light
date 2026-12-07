#include "mbed.h"
#include "stdlib.h"     /* srand, rand */
#include <chrono>
#include <climits>
#include <cstdint>
#include "LCD_DISCO_F429ZI.h"
#include "TS_DISCO_F429ZI.h"
#include <cstdio>
#include <time.h>
#include <string>
#include "DebouncedInterrupt.h"
using namespace std;

//LCD_DISCO_F429ZI LCD; this didnt work, even when i tried drawing a rectangle, so i opted not to do this
//TS_DISCO_F429ZI TS;
// DigitalIn userButton(BUTTON1);
DigitalIn motionsensor(PC_14);
DigitalOut piezo(PG_1);
float min_freq = 200;
float max_freq = 2000;
bool sound_on = true;

Ticker piezo_ticker;

void TickerISR() { piezo = !piezo; }

void StopBuzzer() {
  piezo_ticker.detach();
  piezo = 0;
}

void BuzzHz(int freq) { piezo_ticker.attach(&TickerISR, 1.0 / max_freq); }

DigitalOut redLED(PG_7);
DigitalOut greenLED(PG_6);

DebouncedInterrupt button1(PC_8);
DebouncedInterrupt button2(PC_4);


const float DISTANCE_THRES = 0.5f;
enum RedLightGreenLightState{
    RED_LIGHT,
    GREEN_LIGHT
};

RedLightGreenLightState gamestate = RED_LIGHT;

bool gameon = false;
bool win = false;

void switchgameon(){
    gameon = true; 
    BuzzHz(max_freq + (1 * (max_freq - min_freq)));
    thread_sleep_for(500);       
}

void ButtonISR(){
    if(gameon == false){
        gameon = true;
        gamestate = RED_LIGHT;
        redLED = 1;
        greenLED = 0;
    }
}

void ButtonISR2(){
    if(gamestate == GREEN_LIGHT){
        win = true;
    }
}

int main()
{
    win = false;
    gameon = false;
   //piezoBuzzer.period(1/2000);
   //piezoBuzzer = 0;
    redLED = 0;
    greenLED = 0;
    //srand((unsigned) time(NULL));
    //distanceSensor.set_reference_voltage(3);
    float aInput, volt;
    uint16_t dInput;
    //distanceSensor.set_reference_voltage(1);

    // char start[10]; was suppose to be for the LCD
    // sprintf(start, "START!");

    // TS_StateTypeDef tsState;
    // uint16_t tsX, tsY;

    button1.attach(&ButtonISR, IRQ_FALL, 100, false); //extbutton1
    button2.attach(&ButtonISR2, IRQ_FALL, 100, false); //extbutton2
    //userButton.fall(&switchgameon);
    while (true) {
        if(gameon == false){
            thread_sleep_for(100);
            //aInput = motionsensor.read();
            //printf(" normalized : %.6f \n", aInput);
        }else{
            //float distance = distanceSensor.read();
            //dInput = motionsensor.read_u16();
            //aInput = motionsensor.read();
            //volt = motionsensor.read_voltage();
            //float calculated = (6762/(aInput-9))-4;
            //float calculated = -0.00342 * (1/distanceSensor.read()) + 4.88;
            //printf(" digital : 0x%04X \n", dInput);
            //printf(" normalized : %.6f \n", aInput);
            //printf(" voltage : %.6f \n\n\n", volt);
            int random = rand() % 5 + 1; //2 random times for both LEDs so its less predictable
            int random2 = rand() % 5 + 1;

            //printf("calculated: %.6f \n\n\n\n", calculated);

            if(gameon == true){
                switch(gamestate){
                    case RED_LIGHT:
                        // if(distance  DISTANCE_THRES){
                        //     piezoBuzzer = 0.5;
                        //     thread_sleep_for(500);
                        //     piezoBuzzer =    0;
                        //BuzzHz(max_freq + (1 * (max_freq - min_freq)));
                        // }
                        for(int i = 0; i < 2; i++){
                            aInput = motionsensor.read();
                            if(aInput == 1 && gameon == true && !win){
                                BuzzHz(max_freq + (1 * (max_freq - min_freq)));
                                thread_sleep_for(500);
                                StopBuzzer();
                            }
                        }
                        thread_sleep_for(random2*1000/3);
                        gamestate = GREEN_LIGHT;
                        redLED = 0;
                        greenLED = 1;
                        break;
                    case GREEN_LIGHT:
                        thread_sleep_for(random*500);
                        if(win == true && gamestate == GREEN_LIGHT){ //you win
                            printf("YOU WIN!\n");
                            redLED = 1;
                            greenLED = 1;
                            BuzzHz(max_freq + (1 * (min_freq - min_freq)));
                            thread_sleep_for(3000);  
                            StopBuzzer();
                            gameon = false;
                            redLED = 0;
                            greenLED = 0;
                            win = false;
                            gamestate = RED_LIGHT;
                            break;
            }
                        if(gameon == true){
                            gamestate = RED_LIGHT;
                            greenLED = 0;
                            redLED = 1;
                        }else{
                            greenLED = 0;
                            redLED = 0;
                        }
                        break;
                }
            }
        }
    }
}

