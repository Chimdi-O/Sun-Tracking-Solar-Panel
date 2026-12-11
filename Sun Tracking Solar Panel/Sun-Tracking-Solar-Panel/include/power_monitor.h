#pragma once
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_INA219.h>

// solar panel should be in parallel with a 10k resistor

struct Reading{ 
    float bus_voltage; //  V
    float shunt_voltage; // mV
    float current; // mA 
    float power; // mW 
};



class PowerMonitor{
    public: 
        PowerMonitor(); 
        bool begin(TwoWire *theWire = &Wire); 
        int takeReading(int unused );
        float readings[4]; //[panel current, nano poewr, sensor power, servo power]
        int panel_current; 
        int nano_power; 
        int sensor_power; 
        int servo_power; 
        //void powerSave(bool enable); 
       

    private: 
        Adafruit_INA219 _sensors[4] = { 
            Adafruit_INA219(0x43), 
            Adafruit_INA219(0x42),
            Adafruit_INA219(0x41), 
            Adafruit_INA219(0x40)
        }; 

        bool _initialised; 
        //bool isValidChannel(uint8_t channel); 
};

