#ifndef LED_EFFECTS_H
#define LED_EFFECTS_H

#include "main.h"

// Definition of states
typedef enum{
    RED,
    RED_YELLOW,
    GREEN,
    YELLOW
} TrafficState_t;

// Function prototype for the traffic light state
void Set_Traffic_Light(TrafficState_t state);

// Function for the different LEDs
void Run_LED1_action(void);
void Run_LED2_action(void);
void Run_LED3_action(void);


#endif
