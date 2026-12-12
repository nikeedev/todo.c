//  A tool for managing to-do's
//  Copyright (C) 2026  Nikita Goncarenko
//
//  This program is free software: you can redistribute it and/or modify
//  it under the terms of the GNU General Public License as published by
//  the Free Software Foundation, either version 3 of the License, or
//  (at your option) any later version.
// 
//  This program is distributed in the hope that it will be useful,
//  but WITHOUT ANY WARRANTY; without even the implied warranty of
//  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//  GNU General Public License for more details.
// 
//  You should have received a copy of the GNU General Public License
//  along with this program (LICENSE).  If not, see <https://www.gnu.org/licenses/>.
// 

#include <stdio.h>
#include <string.h> 
#include "helper.h"

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("%s: no command provided", argv[0]);  
        printf("\nCommands: \n\t<task_id>: prints out the contents of the task with the provided ID.\n\tlist: lists all to-do's (including done ones)\n\tdone <task_id>: marks task_id as done.\n\tredo <task_id>: remarks task_id as a normal to-do.");
        return 0;
    }
    
    if (strcmp(argv[1], "list") == 0) {
        Todo* todos;
    }
    else if (strcmp(argv[1], "done") == 0) {
        Todo todo = {0};
    }
    else if (strcmp(argv[1], "redo") == 0) {
        Todo todo = {0};
    } else {
        printf("id provided: %s\n", argv[1]);
    }
 

    return 0;
}
