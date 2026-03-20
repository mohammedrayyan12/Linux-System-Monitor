

#include <ncurses.h>

#define battery_dir "/sys/class/power_supply/BAT1"

void get_capacity(int *row, int *col) {
    double now;
    double total;
    
    {
        FILE *fp = fopen(battery_dir "/charge_now", "r");

        if (!fp) return;

        fscanf(fp, "%lf", &now);
        fclose(fp); //close the file
    }

    {
        FILE *fp = fopen(battery_dir "/charge_full", "r");

        if (!fp) return;

        fscanf(fp, "%lf", &total);
        fclose(fp); //close the file
    }

    mvprintw((*row)++, *col, "Battery: %.3lf %%", now/total * 100);

}

void get_power_consumption(int *row, int *col) {

    double current;
    double voltage;

    {
        FILE *fp = fopen(battery_dir"/current_now", "r");
        if (!fp) return;

        fscanf(fp, "%lf", &current);

        fclose(fp);
    }
    
    {    
        FILE *fp = fopen(battery_dir"/voltage_now", "r");
        if (!fp) return;

        fscanf(fp, "%lf", &voltage);

        fclose(fp);
    }

    double power = current * voltage / 1000000000000;

    mvprintw((*row)++, *col, "Power Consumption: %.3lf Watts", power);
}

void get_status(int *row, int *col) {
    FILE *fp = fopen(battery_dir "/status", "r");

    if (!fp) return;

    char line[50];
    fscanf(fp, "%s", line);
    mvprintw((*row)++, *col, "Status: %s", line);

    fclose(fp); //close the file
}

void get_health(int *row, int *col) {

    double max_bat;
    double current_bat;

    {
        FILE *fp = fopen(battery_dir "/charge_full_design", "r");

        if (!fp) return;
        fscanf(fp, "%lf", &max_bat);
        fclose(fp); //close the file
    }

    {
        FILE *fp = fopen(battery_dir "/charge_full", "r");

        if (!fp) return;
        fscanf(fp, "%lf", &current_bat);
        fclose(fp); //close the file
    }

    (*row)++;
    mvprintw((*row)++, *col, "Health: %.2lf %% retained", current_bat/max_bat * 100);

}

void get_battery_info(void) {

    // default values to display
    int row=3, col=5;

    get_capacity(&row,&col);

    get_status(&row,&col);

    get_power_consumption(&row, &col); 

    get_health(&row, &col);

}
