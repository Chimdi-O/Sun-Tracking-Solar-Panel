#pragma once 
#include <Arduino.h>
#include <Servo.h>
#define PIN 8




class ServoDriver{ 

    public: 
        ServoDriver();
        void begin();  
        int set(int position); 
        bool moving; 
        int servo_delay; 

    private: 
        Servo servo; 
        int _current_position = 83;

};