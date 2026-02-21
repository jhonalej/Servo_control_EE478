/*
	----------------------------------------------------------------------
	University at Buffalo, EE379, Spring 2021
	----------------------------------------------------------------------
	File Name: lab5.cc
	Description: Starting code for Lab 5, basic interrupt setup

	Revision History:
	Date      By          Change
	----------------------------------------------------------------------
	20201413 cvfritz     Original

*/

#include "xscugic.h"
#include "xtmrctr.h"
#include "xparameters.h"
#include <XGpio.h>
#include <stdio.h>
#include <stdlib.h>
#include <MyDisp.h>
#define ONE_SEC 33000000

//Defines for interrupt IDs
#define INTC_DEVICE_ID XPAR_PS7_SCUGIC_0_DEVICE_ID
#define GPIO_INT_ID XPAR_FABRIC_AXI_GPIO_0_IP2INTC_IRPT_INTR
#define TIMER_INT_ID XPAR_FABRIC_AXI_TIMER_0_INTERRUPT_INTR
#define clrBrown   0x7E4336

//Global variables accessible from any function
XTmrCtr timer;
XGpio input;
XGpio output;
MYDISP display;


//Global Interrupt Controller
static XScuGic GIC;
int led_val = 7;
int dir = -1; //0 = left, 1 = right, 2 = up, 3 = down

// the following variables are all global making some of the functions work

//this is for the color to fix the trail
	int back;

// first base (start ) initializing
	int cx_base;
	int cy_base;
	int w_base ;
	int h_base ;

// middle base initializing
	 int cx_base2;
	 int cy_base2;
	 int w_base2 ;
	 int h_base2 ;
//last base win initializing
	 int cx_base3;
	 int cy_base3;
	 int w_base3;
	 int h_base3;
// frog initializing
	 int cx_frog;
	 int cy_frog;
	 int w_frog ;
// car background initializing
	 int cx_back1;
	 int cy_back1;
	 int w_back1;
	 int h_back1;
// water background initializing
	 int cx_back2;
	 int cy_back2;
	 int w_back2;
	 int h_back2;

// car initializing
	 int cx_car1_0;
	 int cx_car1_1;
	 int cx_car1_2;
	 int cy_car1;
	 int w_car1;

	 int cx_car2_0;
	 int cx_car2_1;
	 int cx_car2_2;
	 int cy_car2;
	 int w_car2;

	 int cx_car3_0;
	 int cx_car3_1;
	 int cx_car3_2;
	 int cy_car3;
	 int w_car3;

	 int cx_car4_0;
	 int cx_car4_1;
	 int cx_car4_2;
	 int cy_car4;
	 int w_car4;

// truck initializing
	 int cx_truck;
	 int cx_truck1;
	 int cy_truck;
	 int w_truck;

// logs initializing
	 int cx_log1_0;
	 int cx_log1_1;
	 int cx_log1_2;
	 int cy_log1;
	 int w_log30;

	 int cx_log2_0;
	 int cx_log2_1;
	 int cx_log2_2;
	 int cx_log2_3;
	 int cy_log2;
	 int w_log15;

	 int cx_log3_0;
	 int cx_log3_1;
	 int cx_log3_2;
	 int cx_log3_3;
	 int cy_log3;

	 int cx_log4_0;
	 int cx_log4_1;
	 int cx_log4_2;
	 int cy_log4;

	 int cx_log5_0;
	 int cx_log5_1;
	 int cx_log5_2;
	 int cx_log5_3;
	 int cy_log5;

// height of all objects
	 int h = 10;
// game play items
	 int live = 0;
	 int game = 0;
	 int timer_set = 60;
	 int timer_val = timer_set;
	 char game_clock[10];
	 int point = 0;
	 char point_string[10];

// the end of the global variables


void shapeBase(int cx, int cy, int w, int h){
	display.drawRectangle(true, cx-w, cy-h, cx+w, cy+h);
}

void shape(int cx, int cy, int w) {
    display.drawRectangle(true, cx - w, cy - w, cx + w, cy + w);
}

void moveFrog(int dir, int&live) {
    // Check the direction and move the frog accordingly
    if (dir == 0) {
        // Move left
        display.setForeground(back);
        shape(cx_frog, cy_frog, w_frog);
        cx_frog -= 25;
        // Bounce the frog back to the right (the left bound)
        if (cx_frog <= w_frog / 2) {
            cx_frog = cx_frog + 25;
        }
    }
    else if (dir == 1) {
        // Move right
        display.setForeground(back);
        shape(cx_frog, cy_frog, w_frog);
        cx_frog += 25;
        // Bounce the frog back to the left (the right bound)
        if (cx_frog >= 240 - w_frog / 2) {
            cx_frog = cx_frog - 25;
        }
    }
    else if (dir == 2) {
        // Move up
        display.setForeground(back);
        shape(cx_frog, cy_frog, w_frog);
        cy_frog -= 25;
        // Bounce the frog back to the bottom (upper bound)
        if (cy_frog <= w_frog / 2) {
            cy_frog = cy_frog + 25;
        }
        point+=10;
    }
    else if (dir == 3) {
        // Move down
        display.setForeground(back);
        shape(cx_frog, cy_frog, w_frog);
        cy_frog += 25;
        // Bounce the frog up (lower bound)
        if (cy_frog >= 320 + w_frog / 2) {
            cy_frog = cy_frog - 25;
        }
    }

    // Redraw the frog at its new position
    display.setForeground(clrGreen);
    shape(cx_frog, cy_frog, w_frog);
}

void timerInterruptHandler(void *userParam, u8 TmrCtrNumber) {
	timer_val -= 1;
}

void drawTimer() {
			// Draw over previous timer
			display.setForeground(clrWhite);
			display.drawRectangle(true, 201, 15, 240, 35);
			//Draw the timer
			display.setForeground(clrDkMagenta);
			display.setBackground(clrWhite);
			display.drawText("TIME:", 205, 5);
		    sprintf(game_clock, "%d", timer_val);
		    display.drawText(game_clock, 214, 25);
 }
void reset_game(){
	game = 0;
	live = 0;
	// this is the initial  placement of the all the objects( cars, frog, truck, safe places, and background)
	//first base
		 cx_base = 240;
		 cy_base = 311;
		 w_base = 240;
		 h_base = 11;
	// middle base
		  cx_base2 = 240;
		  cy_base2 = 161;
		  w_base2 = 240;
		  h_base2 = 15;
	//last base win
		  cx_base3 = 240;
		  cy_base3 = 12;
		  w_base3 = 240;
		  h_base3 = 15;
	// initial position of frog
		  cx_frog = 120;
		  cy_frog = 311;//161; 311
		  w_frog = 8;
	// car background
		  cx_back1 = 240;
		  cy_back1 = 236;
		  w_back1 = 240;
		  h_back1 = 63;
	// water background
		  cx_back2 = 240;
		  cy_back2 = 87;
		  w_back2 = 240;
		  h_back2 = 61;

	// car initial positions
		  cx_car1_0 = rand() % 61;
		  cx_car1_1 = 80 + rand()  % 61;
		  cx_car1_2 = 160 + rand() % 61;
		  cy_car1 = 286;
		  w_car1 = 10;

		  cx_car2_0 = rand() % 61;
		  cx_car2_1 = 80 + rand() % 61;
		  cx_car2_2 = 160 + rand() % 61;
		  cy_car2 = 261;
		  w_car2 = 10;

		  cx_car3_0 = rand() % 61;
		  cx_car3_1 = 80 +rand() % 61;
		  cx_car3_2 = 160 + rand() % 61;
		  cy_car3 = 236;
		  w_car3 = 10;

		  cx_car4_0 = rand() % 61;
		  cx_car4_1 = 80 + rand() % 61;
		  cx_car4_2 = 160 + rand() % 61;
		  cy_car4 = 211;
		  w_car4 = 10;

	// truck initial positions
		  cx_truck = rand() %61;
		  cx_truck1 = 160 + rand() %61;
		  cy_truck = 186;
		  w_truck = 30;

	// log initial positions
			  cx_log1_0 = 80;
			  cx_log1_1 = 220;
			  cx_log1_2 = -25;
			  cy_log1 = 136;
	    	  w_log30 = 30;

			  cx_log2_0 = -20;
			  cx_log2_1 = 60;
			  cx_log2_2 = 140;
			  cx_log2_3 = 220;
			  cy_log2 = 111;
	    	  w_log15 = 15;

			  cx_log3_0 = -10;
			  cx_log3_1 = 80;
			  cx_log3_2 = 150;
			  cx_log3_3 = 215;
			  cy_log3 = 86;

			  cx_log4_0 = 76;
			  cx_log4_1 = 237;
			  cy_log4 = 61;

			  cx_log5_0 = -20;
			  cx_log5_1 = 60;
			  cx_log5_2 = 140;
			  cx_log5_3 = 220;
			  cy_log5 = 37;
	//initialize the display
	display.setBackground(clrWhite);
	display.setForeground(clrMagenta);
	shapeBase(cx_base, cy_base, w_base, h_base);
	shapeBase(cx_base2, cy_base2, w_base2, h_base2);

	display.setForeground(clrDkMagenta);
	shapeBase(cx_base3, cy_base3, w_base3, h_base3);

	display.setForeground(clrBlack);
	shapeBase(cx_back1, cy_back1, w_back1, h_back1);

	display.setForeground(clrBlue);
	shapeBase(cx_back2, cy_back2, w_back2, h_back2);
	XGpio_DiscreteWrite(&output, 1, led_val);
	//draws the frog at the start
	display.setForeground(clrGreen);
	shape(cx_frog, cy_frog, w_frog);
	point = 0;

}




void resetFrog(int &live) {

		   // Reset frog's position to the starting position
		   display.setForeground(back); // Set foreground color to background color
		   shape(cx_frog, cy_frog, w_frog);
		   cx_frog = 120;
		   cy_frog = 311;
		   // Redraw the frog at its new position
		   display.setForeground(clrGreen);
		   shape(cx_frog, cy_frog, w_frog); // Draw the new frog
		   (live)++;
	   }


void collision(int cx_car, int cy_car, int w_car, int &live) {
    if (cx_frog + w_frog >= cx_car - w_car && cx_frog - w_frog <= cx_car + w_car &&
        cy_frog + w_frog >= cy_car && cy_frog - w_frog <= cy_car) {
    	resetFrog(live);
    }
}


void moveFrogWithLog_left(int &cx_log, int cy_log, int w_log, int speed_of_log, int &live) {
    bool onLog = (cx_frog + w_frog >= cx_log - w_log && cx_frog - w_frog <= cx_log + w_log &&
                  cy_frog + w_frog >= cy_log && cy_frog - w_frog <= cy_log);

    // Check if the frog is on the log
    if (onLog) {
        // Move the frog with the log
        cx_frog += speed_of_log; // Adjust speed according to your log's movement

        // Redraw the frog at its new position
        display.setForeground(back); // Set foreground color to background color
        shape(cx_frog + speed_of_log, cy_frog, w_frog); // Draw over the old frog
        display.setForeground(clrGreen);
        shape(cx_frog, cy_frog, w_frog); // Draw the new frog
    }

    // Check if the frog is not on the log and in the water area
    if (!onLog && ((w_log == 30 && cx_frog >= cx_log - 70 && cx_frog <= cx_log + 70 && cy_frog >= cy_log - 10 && cy_frog <= cy_log + 10) ||
                   (w_log == 15 && cx_frog >= cx_log - 40 && cx_frog <= cx_log + 40 && cy_frog >= cy_log - 10 && cy_frog <= cy_log + 10) ||
                   (w_log == 40 && cx_frog >= cx_log - 90 && cx_frog <= cx_log + 90 && cy_frog >= cy_log - 10 && cy_frog <= cy_log + 10))) {
        // Collision detected with water area
        resetFrog(live); // Reset frog's position
    }
    if (cx_frog <= w_frog / 2) {
    	resetFrog(live);
            }

}

void moveFrogWithLog_right(int &cx_log, int cy_log, int w_log, int speed_of_log, int &live) {
    bool onLog = (cx_frog + w_frog >= cx_log - w_log && cx_frog - w_frog <= cx_log + w_log &&
                  cy_frog + w_frog >= cy_log && cy_frog - w_frog <= cy_log);

    // Check if the frog is on the log
    if (onLog) {
        // Move the frog with the log
        cx_frog -= speed_of_log; // Adjust speed according to your log's movement

        // Redraw the frog at its new position
        display.setForeground(back); // Set foreground color to background color
        shape(cx_frog + speed_of_log, cy_frog, w_frog); // Draw over the old frog
        display.setForeground(clrGreen);
        shape(cx_frog, cy_frog, w_frog); // Draw the new frog
    }

    // Check if the frog is not on the log and in the water area
    if (!onLog && ((w_log == 30 && cx_frog >= cx_log - 70 && cx_frog <= cx_log + 70 && cy_frog >= cy_log - 10 && cy_frog <= cy_log + 10) ||
                   (w_log == 15 && cx_frog >= cx_log - 40 && cx_frog <= cx_log + 40 && cy_frog >= cy_log - 10 && cy_frog <= cy_log + 10) ||
                   (w_log == 40 && cx_frog >= cx_log - 90 && cx_frog <= cx_log + 90 && cy_frog >= cy_log - 10 && cy_frog <= cy_log + 10))) {
        // Collision detected with water area
        resetFrog(live); // Reset frog's position
    }
    if (cx_frog >= 240 - w_frog / 2) {
    	resetFrog(live);
            }

}

void moveLog_left(int &cx, int cy, int w, int h, int speed, int &live) {
		   cx += speed;
		   	   if (cx > 270) {
		   		   cx = -60; // Reset truck's position when it reaches the end
		   	   }
		   	   	 // Clear the truck's previous position
		   	   	 display.setForeground(clrBrown);
		   	   	 shapeBase(cx - speed, cy, w + speed, h);
		   	   	 // Draw the truck and its shadow
		   	   	 if (w == 30){
		   	   		 display.setForeground(clrBlue);
		   	   		 shapeBase(cx - 60, cy, w, h);
		   	   	 }
		   	   	 else if(w == 15) {
		   	   		 display.setForeground(clrBlue);
		   	   		 shapeBase(cx - 30, cy, w, h);
		   	   	 }
		   	   	 else if (w == 40){
		   	   		 display.setForeground(clrBlue);
		   	   		 shapeBase(cx - 80, cy, w, h);
		   	   	 }
		   	   	 moveFrogWithLog_left(cx, cy, w, speed,live);
	   }



void moveLog_right(int &cx, int cy, int w, int h, int speed, int &live) {
		   cx -= speed;
		   	   if (cx < -40) {
		   		   cx = 285; // Reset truck's position when it reaches the end
		   	   	   }
		   	   	   // Clear the truck's previous position
		   	   	   display.setForeground(clrBrown);
		   	   	   shapeBase(cx - speed, cy, w + speed, h);
		   	   	   // Draw the truck and its shadow
		   	   	   if (w == 30){
		   	   		   display.setForeground(clrBlue);
		   	   		   shapeBase(cx + 60, cy, w, h);
		   	   	   }
		   	   	   else if(w == 15) {
		   	   		   display.setForeground(clrBlue);
		   	   		   shapeBase(cx + 30, cy, w, h);
		   	   	   }
		   	   	   else if (w == 40){
		   	   		   display.setForeground(clrBlue);
		   	   		   shapeBase(cx + 80, cy, w, h);
		   	   	   }
		   	   	   moveFrogWithLog_right(cx, cy, w, speed, live);
	   }



void moveCarleft_right(int &cx, int cy, int w, int speed,int &live) {

	   		 cx += speed;
	   		 	if (cx > 260) {
	   		 			cx = 0; // Reset car's position when it reaches the end
	   		 	}
	   		 		collision(cx,cy,w, live);
	   		 		// Draw the car and its shadow
	   		 		display.setForeground(clrYellow);
	   		 		shape(cx, cy, w);
	   		 		display.setForeground(clrBlack);
	   		 		shape(cx - 18 , cy, w);
	   		     //this checks if the frog is on the clearing of the previous car so that it doesn't flash
	   		 	if (cy_frog >= (cy - w) && cy_frog <= (cy + w)) {
	   		 	            // Draw the frog after drawing the car
	   		 	            display.setForeground(clrGreen);
	   		 	            shape(cx_frog, cy_frog, w_frog);
	   		 	 }
	   }


void moveCarRight_left(int &cx, int cy, int w, int speed,int &live) {
		  cx -= speed;
		   if (cx < -30) {
			   cx = 240; // Reset car's position when it reaches the end
		   }
		   collision(cx,cy,w, live);
		   // Draw the car and its shadow
		   display.setForeground(clrYellow);
		   shape(cx, cy, w);
		   display.setForeground(clrBlack);
		   shape(cx + 18 , cy, w);
		    //this checks if the frog is on the clearing of the previous car so that it doesn't flash
		   if (cy_frog >= (cy - w) && cy_frog <= (cy + w)) {
			   // Draw the frog after drawing the car
			   display.setForeground(clrGreen);
			   shape(cx_frog, cy_frog, w_frog);
		   }
	   }


// this makes the trucks moves so the coordinates are inputed along with how much to increase the cx to make it move
void moveTruck(int &cx, int cy, int w, int h, int speed, int &live) {
	cx += speed;
    if (cx > 270) {
        cx = -30; // Reset truck's position when it reaches the end
    }
    collision(cx,cy,w,live);
    // Clear the truck's previous position
    display.setForeground(clrWhite);
    shapeBase(cx - speed, cy, w + speed, h);
    display.setForeground(clrBlack);
    shapeBase(cx - 60, cy, w, h);
    //this checks if the frog is on the clearing of the previous truck so that it doesn't flash
    if (cy_frog >= (cy - h) && cy_frog <= (cy + h)) {
    	// Draw the frog after drawing the car
    	display.setForeground(clrGreen);
    	shape(cx_frog, cy_frog, w_frog);
    }
   }





//This function initializes the GIC, including vector table setup and CPSR IRQ enable
void initIntrSystem(XScuGic * IntcInstancePtr) {
	XScuGic_Config *IntcConfig;
	IntcConfig = XScuGic_LookupConfig(XPAR_PS7_SCUGIC_0_DEVICE_ID);
	XScuGic_CfgInitialize(IntcInstancePtr, IntcConfig, IntcConfig->CpuBaseAddress);
	Xil_ExceptionInit();
	Xil_ExceptionRegisterHandler(XIL_EXCEPTION_ID_INT, (Xil_ExceptionHandler)XScuGic_InterruptHandler, (void *)IntcInstancePtr);
	Xil_ExceptionEnable();

}

//frogger moving left right up down
void InterruptHandler(void *instancePointer) {
	int  x =  XGpio_DiscreteRead(&input, 1);

	if (x & 1){
		dir = 0;
	}
	else if ( x& 2){
		dir = 1;
	}
	else if (x & 4){
		dir = 2;
	}
	else if ( x& 8){
		dir = 3;
	}
	else{
		dir =-1;
	}

	XGpio_InterruptClear(&input, GPIO_INT_ID); //Leave this line at the end of this function
}



int main() {
	XGpio_Initialize(&output, XPAR_AXI_GPIO_1_DEVICE_ID);
	XGpio_SetDataDirection(&output, 1, 0);

	initIntrSystem(&GIC);
	//Prelab Assignment 1
	//Configure GPIO input and output and set direction as usual
	//Note that the input variable is already declared as a global variable
	XGpio_Initialize(&input, XPAR_AXI_GPIO_0_DEVICE_ID);
	XGpio_SetDataDirection(&input, 1, 0xF); //1 = input, 0 = output

	//initialize timer
	XTmrCtr_Initialize (&timer, XPAR_AXI_TIMER_0_DEVICE_ID);
	XTmrCtr_SetHandler(&timer, ( XTmrCtr_Handler ) timerInterruptHandler, ( void*)0x12345678 );
	XScuGic_Connect (&GIC, TIMER_INT_ID, ( Xil_InterruptHandler )
	XTmrCtr_InterruptHandler, &timer);
	XScuGic_Enable (&GIC, TIMER_INT_ID );
	XScuGic_SetPriorityTriggerType (&GIC, TIMER_INT_ID, 0x0, 0x3 );
	XTmrCtr_SetOptions (&timer, 0, XTC_INT_MODE_OPTION |XTC_AUTO_RELOAD_OPTION);
	XTmrCtr_SetResetValue (&timer, 0, 0xFFFFFFFF - 1*(50000000)); // 1 Hz


	//from lab 5
	//Configure GPIO interrupt as done in class, and comment every line
	XScuGic_Connect(&GIC, GPIO_INT_ID, (Xil_ExceptionHandler) InterruptHandler, &input);
	XGpio_InterruptEnable (&input, XGPIO_IR_CH1_MASK);
	XGpio_InterruptGlobalEnable (&input);
	XScuGic_Enable (&GIC, GPIO_INT_ID);
	XScuGic_SetPriorityTriggerType (&GIC, GPIO_INT_ID, 0x8, 0x3);


	display.begin();
	display.clearDisplay(clrWhite);


/*// this is the initial  placement of the all the objects( cars, frog, truck, safe places, and background)
//first base
	 cx_base = 240;
	 cy_base = 311;
	 w_base = 240;
	 h_base = 11;
// middle base
	  cx_base2 = 240;
	  cy_base2 = 161;
	  w_base2 = 240;
	  h_base2 = 15;
//last base win
	  cx_base3 = 240;
	  cy_base3 = 12;
	  w_base3 = 240;
	  h_base3 = 15;
// initial position of frog
	  cx_frog = 120;
	  cy_frog = 311;//161; 311
	  w_frog = 8;
// car background
	  cx_back1 = 240;
	  cy_back1 = 236;
	  w_back1 = 240;
	  h_back1 = 63;
// water background
	  cx_back2 = 240;
	  cy_back2 = 87;
	  w_back2 = 240;
	  h_back2 = 61;

// car initial positions
	  cx_car1_0 = rand() % 61;
	  cx_car1_1 = 80 + rand()  % 61;
	  cx_car1_2 = 160 + rand() % 61;
	  cy_car1 = 286;
	  w_car1 = 10;

	  cx_car2_0 = rand() % 61;
	  cx_car2_1 = 80 + rand() % 61;
	  cx_car2_2 = 160 + rand() % 61;
	  cy_car2 = 261;
	  w_car2 = 10;

	  cx_car3_0 = rand() % 61;
	  cx_car3_1 = 80 +rand() % 61;
	  cx_car3_2 = 160 + rand() % 61;
	  cy_car3 = 236;
	  w_car3 = 10;

	  cx_car4_0 = rand() % 61;
	  cx_car4_1 = 80 + rand() % 61;
	  cx_car4_2 = 160 + rand() % 61;
	  cy_car4 = 211;
	  w_car4 = 10;

// truck initial positions
	  cx_truck = rand() %61;
	  cx_truck1 = 160 + rand() %61;
	  cy_truck = 186;
	  w_truck = 30;

// log initial positions
		  cx_log1_0 = 80;
		  cx_log1_1 = 220;
		  cx_log1_2 = -25;
		  cy_log1 = 136;
    	  w_log30 = 30;

		  cx_log2_0 = -20;
		  cx_log2_1 = 60;
		  cx_log2_2 = 140;
		  cx_log2_3 = 220;
		  cy_log2 = 111;
    	  w_log15 = 15;

		  cx_log3_0 = -10;
		  cx_log3_1 = 80;
		  cx_log3_2 = 150;
		  cx_log3_3 = 215;
		  cy_log3 = 86;

		  cx_log4_0 = 76;
		  cx_log4_1 = 237;
		  cy_log4 = 61;

		  cx_log5_0 = -20;
		  cx_log5_1 = 60;
		  cx_log5_2 = 140;
		  cx_log5_3 = 220;
		  cy_log5 = 37;


		  draws everything to start
	 	 	 	display.setForeground(clrMagenta);
	         	shapeBase(cx_base, cy_base, w_base, h_base);
	         	shapeBase(cx_base2, cy_base2, w_base2, h_base2);

	         	display.setForeground(clrDkMagenta);
	         	shapeBase(cx_base3, cy_base3, w_base3, h_base3);

	            display.setForeground(clrBlack);
	            shapeBase(cx_back1, cy_back1, w_back1, h_back1);

	            display.setForeground(clrBlue);
	            shapeBase(cx_back2, cy_back2, w_back2, h_back2);
	            XGpio_DiscreteWrite(&output, 1, led_val);
	            //draws the frog at the start
	            display.setForeground(clrGreen);
	            shape(cx_frog, cy_frog, w_frog); */


while (true){
		// welcome screen
		display.setForeground(clrWhite);
		shapeBase(240,320,240,320);
    	display.setForeground(clrGreen);
    	display.setBackground(clrBlack);
    	display.drawText("Welcome to Frogger", 50, 120);
    	display.drawText("Press any key", 65, 150);
    while (game == 0){
    	int button = XGpio_DiscreteRead(&input, 1);
    	if (1 & button || 2 & button || 4 & button || 8 & button) {
    		XTmrCtr_Start(&timer, 0);
    		break;
    	}
    }
    reset_game();
    while (game == 0) {
    	drawTimer();

    	// this is a function that makes the frog moves right left up down
    	moveFrog(dir,live);
    //this fixes the trail that it leaves behind when the frog moves
    	if (cy_frog < 310 || (cy_frog > 155 && cy_frog != 310 - h_base)){
    		back = clrBlack;
    	}
    	if   (cy_frog == 311 || cy_frog <= (161 + h_base2)){
    		back = clrMagenta;
    	}
    	if (cy_frog >= (cy_back2 - h_back2) && cy_frog <= (cy_back2 + h_back2)) {
    	    back = clrBlue;
    	}
    	if (cy_frog <= (15 + h_base3)){
    			back = clrDkMagenta;
    			game = 2;
    		}

    	display.setForeground(clrDkMagenta);
    	display.setBackground(clrWhite);
    	display.drawText("Score", 10, 5);
    	sprintf(point_string, "%d", point);
    	display.setForeground(clrDkMagenta);
    	display.setBackground(clrWhite);
    	display.drawText(point_string, 20, 25);




// moves the cars from left to right
        // first row of cars left to right
            	  moveCarleft_right(cx_car1_0, cy_car1, w_car1, 2, live);
            	  moveCarleft_right(cx_car1_1, cy_car1, w_car1, 2, live);
            	  moveCarleft_right(cx_car1_2, cy_car1, w_car1, 2, live);
       //second row of cars needs to move right to left
            	  moveCarRight_left(cx_car2_0, cy_car2, w_car2, 3, live);
            	  moveCarRight_left(cx_car2_1, cy_car2, w_car2, 3, live);
            	  moveCarRight_left(cx_car2_2, cy_car2, w_car2, 3, live);
       // third row of cars left to right
            	  moveCarleft_right(cx_car3_0, cy_car3, w_car3, 4, live);
            	  moveCarleft_right(cx_car3_1, cy_car3, w_car3, 4, live);
            	  moveCarleft_right(cx_car3_2, cy_car3, w_car3, 4, live);
      // fourth row of cars right to left
            	  moveCarRight_left(cx_car4_0, cy_car4, w_car4, 5, live);
            	  moveCarRight_left(cx_car4_1, cy_car4, w_car4, 5, live);
            	  moveCarRight_left(cx_car4_2, cy_car4, w_car4, 5, live);
      //moves the trucks left to right
            	  moveTruck(cx_truck, cy_truck, w_truck, h, 1, live);
            	  moveTruck(cx_truck1, cy_truck, w_truck, h, 1, live);
//move the logs
      // first row  of logs moving left to right
            	  moveLog_left(cx_log1_0, cy_log1, w_log30, h, 1, live);
            	  moveLog_left(cx_log1_1, cy_log1, w_log30, h, 1, live);
            	  moveLog_left(cx_log1_2, cy_log1, w_log15, h, 1, live);
      // second row of logs moving right to left
            	  moveLog_right(cx_log2_0, cy_log2, w_log15, h, 2, live);
            	  moveLog_right(cx_log2_1, cy_log2, w_log15, h, 2, live);
            	  moveLog_right(cx_log2_2, cy_log2, w_log15, h, 2, live);
            	  moveLog_right(cx_log2_3, cy_log2, w_log15, h, 2, live);
     // third row of logs moving left to right
            	  moveLog_left(cx_log3_0, cy_log3, w_log30, h, 3, live);
            	  moveLog_left(cx_log3_1, cy_log3, w_log15, h, 3, live);
            	  moveLog_left(cx_log3_2, cy_log3, w_log15, h, 3, live);
            	  moveLog_left(cx_log3_3, cy_log3, w_log15, h, 3, live);
     // fourth row of logs moving right to left
            	  moveLog_right(cx_log4_0, cy_log4, 40, h, 2, live);
            	  moveLog_right(cx_log4_1, cy_log4, 40, h, 2, live);
     // fifth row of logs moving left to right
            	  moveLog_left(cx_log5_0, cy_log5, 15, h, 4, live);
            	  moveLog_left(cx_log5_1, cy_log5, 15, h, 4, live);
            	  moveLog_left(cx_log5_2, cy_log5, 15, h, 4, live);
            	  moveLog_left(cx_log5_3, cy_log5, 15, h, 4, live);

// Move the frog based on the direction

              	if (live == 1){
              		XGpio_DiscreteWrite(&output, 1, 3);
              	}
              	if (live  == 2){
              		XGpio_DiscreteWrite(&output, 1, 1);
              	}
              	if ((live == 3) | (timer_val == 0)){
              		XGpio_DiscreteWrite(&output, 1, 0);
            		game = 1;

              	}

    }
    XTmrCtr_Stop(&timer,0);
    timer_val = timer_set;
    while (game == 1){
		display.setForeground(clrRed);
		shapeBase(240,320,240,320);
		if (timer_val == 0){
			display.setForeground(clrBlack);
			display.drawText("TIME RAN OUT...", 90, 120);
		}

		if (mtds.GetMsgStatus() != 0){
			MTCH screen;
			mtds.GetMsg((MEVT *)&screen);
			if (screen.msg == msgFinger1Down){
				reset_game();

			}
		}

    }
    while (game == 2){
		display.setForeground(clrGreen);
		shapeBase(240,320,240,320);
		if (mtds.GetMsgStatus() != 0){
					MTCH screen;
					mtds.GetMsg((MEVT *)&screen);
					if (screen.msg == msgFinger1Down){
						reset_game();

					}
				}
    }

    } // while(true) bracket
} //main bracket
