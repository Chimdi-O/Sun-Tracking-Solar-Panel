#include "power_monitor.h"
#include <Arduino.h>

PowerMonitor::PowerMonitor()
    :_initialised{false}
    {} 

bool PowerMonitor::begin(TwoWire *the_wire){ 
    bool all_ok = true; 


    while (! _sensors[0].begin(the_wire)){ 
        Serial.print("where?"); 
        delay(100); 
    }
        _sensors[0].setCalibration_16V_400mA(); 
    if(! _sensors[1].begin(the_wire) ){ 
        all_ok = false;
    }else if (! _sensors[2].begin(the_wire)){ 
        all_ok = false; 
    }else if (! _sensors[3].begin(the_wire)){ 
        all_ok = false; 
    }
    Serial.print(all_ok);
    return all_ok;

}  

int PowerMonitor::takeReading(int unused){ 
    _sensors[1].getp
    Serial.print("Panel: ");
    readings[0] =  _sensors[0].getShuntVoltage_mV()/0.1; 
    Serial.print(readings[0]); 
    Serial.print(" mA ");
    Serial.print("  Servo: ");
    readings[1] = _sensors[1].getBusVoltage_V() * _sensors[1].getCurrent_mA(); 
    Serial.print(readings[1]); 
    Serial.print(" mW "); 
    Serial.print("  Tracking System: ");
    readings[2] = _sensors[2].getBusVoltage_V() * _sensors[2].getCurrent_mA(); 
    Serial.print(readings[2]); 
    Serial.print(" mW "); 
    Serial.print("  Arduino: ");
    readings[3] = _sensors[3].getBusVoltage_V() * _sensors[3].getCurrent_mA(); 
    Serial.print(readings[3]); 
    Serial.print(" mW "); 
    Serial.print("\n");
    /*

 
    Serial.print("\n");
    */
    return 0;

}