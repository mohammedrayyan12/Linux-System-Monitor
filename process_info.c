
#include <stdio.h>
#include <dirent.h>
#include <ctype.h>
#include <ncurses.h>

void get_process_info() {
    //open proc directory
    DIR *dir = opendir("/proc");

    if (dir == NULL) {
        perror("opendir");
    }

    /*
    struct dirent {
        ino_t          d_ino;       // Inode number (the file's unique ID)
        off_t          d_off;       // Not an offset you'd usually use
        unsigned short d_reclen;    // Length of this record
        unsigned char  d_type;      // Type of file (DT_REG for file, DT_DIR for folder)
        char           d_name[256]; // The actual filename
    };
    */

    struct dirent *entry;

    int row=0, col=0;
    while ((entry= readdir(dir)) ) {
        // select only processes 
        if (isdigit(entry->d_name[0]))
            printw("%s\n", entry->d_name);
    }
}