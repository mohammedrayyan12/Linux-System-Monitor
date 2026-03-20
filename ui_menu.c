#include <ncurses.h>

#include "custom_include/memory_info.h"
#include "custom_include/process_info.h"
#include "custom_include/sys_info.h"
#include "custom_include/battery_info.h"

void ui_menu() {
    initscr();
    noecho();
    curs_set(0);        
    keypad(stdscr, TRUE); // enable arrow keys

    char *choices[] = { "Processes", "CPU Usage", "Memory Info", "Battery Info", "Exit" }; // options in menu
    size_t len_menu = sizeof choices/ sizeof(char *);
    int choice;
    int highlight = 0;

    while(1) {
        // menu
        for(int i = 0; i < len_menu; i++) {
            if(i == highlight) 
                attron(A_REVERSE); // highlight the selected option
            
            mvprintw(i + 2, 5, "%s", choices[i]);
            attroff(A_REVERSE);
        }

        // get user choice
        choice = getch();

        switch(choice) {
            case KEY_UP:
                highlight = (highlight == 0) ? len_menu-1 : highlight - 1;
                break;
            case KEY_DOWN:
                highlight = (highlight == len_menu-1) ? 0 : highlight + 1;
                break;
            case KEY_RIGHT:  // Fall through
            case 10:        // Enter key

                clear();   // clear ui

                if(highlight == len_menu-1) // Exit selected
                    goto end;

                else if (highlight == 0) // Processes
                    get_process_info();

                else if (highlight == 1)  // CPU Usage
                    get_sys_info();

                else if (highlight == 2)  // Memory Info                    
                    get_memory_info(); 

                else if (highlight == 3)    // Battery Info
                    get_battery_info();
                
                //  {
                mvprintw(LINES - 1, 0, "Press any key to return to menu...");
                refresh();        
                
                getch();          // PAUSE 
                clear();
                // }


                mvprintw(10, 5, "You selected: %s", choices[highlight]);
                break;
            
        }
        refresh(); 
    }

end:
    endwin(); // restore terminal
    return;
}