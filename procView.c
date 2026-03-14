
#include <stdio.h>
#include <dirent.h>
#include <string.h>
#include <ctype.h>

#include <ncurses.h>

typedef struct memory {
    double total_val;
    double avalaible_val; //defaulted to kb
} memory ;


void get_memory_info() {

    FILE *proc_mem = fopen("/proc/meminfo", "r");  // read the file

    if (proc_mem == NULL) {
        perror("fopen");
        return;
    }

    memory dict = {-1,-1};
    char line[256];
    int row =0;

    while(fgets(line, sizeof line,proc_mem)) {
        int val;
        char label[64];
        char size_unit[16];
        sscanf(line,"%s %d %s",label, &val, size_unit);  // format the data

        mvprintw(row++,0,"%s", line);

        if (strcmp(label, "MemTotal:") == 0) dict.total_val = val;
        else if (strcmp(label, "MemAvailable:") == 0) dict.avalaible_val = val;

        if (dict.avalaible_val != -1 && dict.total_val != -1) break;
    
    }

    // % consumption of memory
    float usedPercentage = (1 - (dict.avalaible_val / dict.total_val)) * 100;

    int strikes = usedPercentage/5;

    // ASCII Art
    mvprintw(row++, 2, "Usage: [");
    attron(COLOR_PAIR(1));
    for(int i=0; i<strikes; i++) addch('#'); 
    attroff(COLOR_PAIR(1));
    for(int i=strikes; i<20; i++) addch('-');
    printw("] %.2f%%", usedPercentage);

}


int main() {
    initscr();
    start_color();
    noecho();
    curs_set(0);
    init_pair(1, COLOR_RED, COLOR_BLACK);
    init_pair(2, COLOR_GREEN, COLOR_BLACK);

    get_memory_info();

    mvprintw(LINES - 1, 0, "Press any key to exit...");
    refresh();
    getch();
    endwin();
    return 0;
}