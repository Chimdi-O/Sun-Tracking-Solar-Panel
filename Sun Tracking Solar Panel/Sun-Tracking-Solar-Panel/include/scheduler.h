/*

#pragma once
#include <Arduino.h>
#include "power_monitor.h"
#include "servo_driver.h"
#include "task.h"
#include "solar_tracker.h"





class Scheduler{ 

    public:
        
        Scheduler(Task<ServoDriver> servo_task, Task<PowerMonitor> power_task, Task<SolarTracker> track_task); 

        template <typename T> 
        int executeTask(Task <T> &task, int argument); 
        void tick(); 

    private: 

        Task<ServoDriver> _servo_task; 
        Task<PowerMonitor> _power_task; 
        Task<SolarTracker> _track_task; 

}; */