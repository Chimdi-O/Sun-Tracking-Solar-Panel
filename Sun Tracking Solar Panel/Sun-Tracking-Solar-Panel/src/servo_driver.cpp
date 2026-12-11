#include <servo_driver.h>


ServoDriver::ServoDriver(){ 
    moving = false; 
}

void ServoDriver::begin(){ 
    servo.attach(PIN); 
    //servo.write(83);


    while (!set(90)) { 
        delay(100);
    }; 
}

int ServoDriver::set(int position){ 
  
    /*Serial.print("position: "); 
    Serial.print(position); 
    Serial.print(" current position: "); 
    Serial.print(_current_position); 
    Serial.println("moving!"); */
    

    if (position != _current_position){
        moving = true; 
        

        _current_position = constrain(_current_position,30,150); 

        if ( position > _current_position){ 
   
            servo.write(_current_position+1); 
            _current_position++;
            return 0; 
        }else{ 

            servo.write(_current_position-1); 
            _current_position--; 
            return 0; 
        }

    }
    moving = false; 
    return 1; 

    } 