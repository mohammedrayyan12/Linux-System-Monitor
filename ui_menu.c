#include <ncurses.h>

#include "custom_include/memory_info.h"
#include "custom_include/process_info.h"

void ui_menu() {
    initscr();
    noecho();
    curs_set(0);        
    keypad(stdscr, TRUE); // enable arrow keys

    char *choices[] = { "Processes", "CPU Usage", "Memory Info", "Exit" }; // options in menu
    int choice;
    int highlight = 0;

    while(1) {
        // menu
        for(int i = 0; i < 4; i++) {
            if(i == highlight) 
                attron(A_REVERSE); // highlight the selected option
            
            mvprintw(i + 2, 5, "%s", choices[i]);
            attroff(A_REVERSE);
        }

        // get user choice
        choice = getch();

        switch(choice) {
            case KEY_UP:
                highlight = (highlight == 0) ? 3 : highlight - 1;
                break;
            case KEY_DOWN:
                highlight = (highlight == 3) ? 0 : highlight + 1;
                break;
            case KEY_RIGHT:  // Fall through
            case 10:        // Enter key
                if(highlight == 3) goto end; // Exit selected
                else if (highlight == 2) {
                    clear();
                    
                    get_memory_info(); 
                    
                    mvprintw(LINES - 1, 0, "Press any key to return to menu...");
                    refresh();        
                    
                    getch();          // PAUSE 
                    clear();
                }
                mvprintw(10, 5, "You selected: %s", choices[highlight]);
                break;
        }
        refresh(); 
    }

end:
    endwin(); // restore terminal
    return;
}