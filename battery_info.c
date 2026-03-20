

#include <ncurses.h>


#define battery_dir "/sys/class/power_supply/BAT1"

void get_capacity(int *row, int *col) {
    FILE *fp = fopen(battery_dir "/capacity", "r");

    if (!fp) return;

    char line[256];
    fscanf(fp, "%s", line);
    mvprintw((*row)++, *col, "Current Battery: %s%%", line);

    fclose(fp); //close the file
}

void get_status(int *row, int *col) {
    FILE *fp = fopen(battery_dir "/status", "r");

    if (!fp) return;

    char line[256];
    fscanf(fp, "%s", line);
    mvprintw((*row)++, *col, "Status: %s", line);

    fclose(fp); //close the file
}

void get_battery_info(void) {

    // default values to display
    int row=2, col=5;

    get_capacity(&row,&col);

    get_status(&row,&col);

}
