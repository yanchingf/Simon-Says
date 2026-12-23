#pragma once

#include <stdbool.h>

// Starts continuously measuring capacitive touch for the logo
// Function returns immediately without blocking
void capacitive_touch_init(void);

// Determines whether the logo is being touched
//	True means the logo is being touched
//	False means the logo is not being touched
//
// Function returns immediately without blocking
bool capacitive_touch_is_active(void);

void pushbuttons_init(void);
bool pushbutton1_state(void); 
bool pushbutton2_state(void); 
bool pushbutton3_state(void); 
bool pushbutton4_state(void); 
bool pushbutton0_state(void); 
bool pushbutton5_state(void); 
bool pushbutton6_state(void); 