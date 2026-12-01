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

    Serial.print(" Panel: ");
    Serial.print(_sensors[0].getPower_mW());
    Serial.print("  Motor:");
    Serial.print(_sensors[1].getPower_mW());
    Serial.print("  Tracking System: ");
    Serial.print(_sensors[2].getPower_mW());
    Serial.print("  Arduino: ");
    Serial.print(_sensors[3].getPower_mW());

    Serial.print("\n");
    /*

 
    Serial.print("\n");
    */
    return 0;

}