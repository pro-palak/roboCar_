#include <stdlib.h> //This is a standard C library that provides common utility functions. Functions Used: EXIT_SUCCESS
#include <initio.h> //
#include <curses.h>

//======================================================================
// line_follower():
//Program authors - Palak Goyani, Cheryl Sethi, Hinal Patel
// Simple program to test infrared line sensors:
// Drive along a black line. The black line is bordered on both sides
// with a white line to ensure contrast for the line sensors.
//======================================================================
void line_follower(int argc, char *argv[])
{
  int ch = 0;
  int irL,irR;  // status of infrared sensors
  int lfL,lfR;  // status of line sensors

  

  while (ch != 'q') {
    mvprintw(1, 1,"%s: Press 'q' to end program", argv[0]);

    irL = initio_IrLeft(); // initio function that reads the left IR obstacle sensor
    irR = initio_IrRight(); // initio function that reads the right IR obstacle sensor
    lfL = initio_IrLineLeft(); // initio function that reads left line sensor
    lfR = initio_IrLineRight(); //initio function that reads right line sensor

    if (irL != 0 || irR != 0) {
      mvprintw(3, 1,"Action 1: Stop (IR sensors: %d, %d)     ", irL, irR);
      initio_DriveForward (0); // Stop
    }
    // no obstacle ahead, so focus on line following
    else if ( lfL != 1 && lfR != 1) {
      mvprintw(3, 1,"Action 2: Straight (Line sensors: %d, %d)    ", lfL, lfR);
      initio_DriveForward(100); //move straight forward
    }
    else if ( lfR  != 0 && lfL==0 ) {
      // car is too much on the right
      mvprintw(3, 1,"Action 3: Spin left (Line sensors: %d, %d)    ", lfL, lfR);
    
      initio_SpinLeft (100); //turn left
    }
    else if ( lfL != 0 && lfR ==0 ) {
      // car is too much on the left

      mvprintw(3, 1,"Action 4: Spin right (Line sensors: %d, %d)    ", lfL, lfR);
      
      initio_SpinRight (100);
      // turn right
    }
    else {
      mvprintw(3, 1,"Lost my line (Line sensors: %d, %d)        ", lfL, lfR);
      initio_DriveReverse(80);
      //Stop
    }

    ch = getch();
    if (ch != ERR)
      mvprintw(2, 1,"Key code: '%c' (%d)", ch, ch);
    refresh();  // curses
  } // while

  return;
}


//======================================================================
// main(): initialisation of libraries, etc
//======================================================================
int main (int argc, char *argv[])
{
  WINDOW *mainwin = initscr();  // curses: init screen
  noecho ();                    // curses: prevent the key being echoed
  cbreak();                     // curses: disable line buffering
  nodelay(mainwin, TRUE);       // curses: set getch() as non-blocking
  keypad (mainwin, TRUE);       // curses: enable detection of cursor and other keys

  initio_Init (); // initio: init the library

  line_follower(argc, argv); 

  initio_Cleanup ();  // initio: cleanup the library (reset robot car)
  endwin();           // curses: cleanup the library
  return EXIT_SUCCESS;
}
