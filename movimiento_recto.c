// ---- Codigo Mover motores recto ----

#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <wiringPi.h>
#include <softPwm.h>

#define RANGE		100
#define Rder		  1
#define Rizq		  23


int main (void)
{

  
  wiringPiSetup ()  ;

 
  softPwmCreate (Rder, 0, RANGE) ;
  softPwmCreate (Rizq, 0, RANGE) ;
	
  printf("Robot despegando \n");

  while(1){
	softPwmWrite (Rder, 24) ;
  	softPwmWrite (Rizq, 6) ;

  	}


}