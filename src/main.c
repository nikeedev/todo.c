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

#include <unistd.h>
#include <limits.h>

#include "todo.h"

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("%s: no command provided", argv[0]);  
        printf("\nCommands: \n\t<task_id>: prints out the contents of the task with the provided ID.\n\tlist: lists all to-do's (including done ones)\n\tdone <task_id>: marks task_id as done.\n\tredo <task_id>: remarks task_id as a normal to-do.");
        return 0;
    }




#if defined(__WINDOWS__)
    // https://learn.microsoft.com/en-us/windows/win32/api/libloaderapi/nf-libloaderapi-getmodulefilenamea
    // Something with GetModuleFileName()
    // ...
#elif defined(__unix__) // For linux
    char path[PATH_MAX];
    ssize_t len = readlink("/proc/self/exe", path, sizeof(path) - 1);

    if (len == (ssize_t)-1) {
        printf("error: could not retrieve current executable's location.\n");
        return 0;
    }
    path[len] = '\0';
#endif

    char loc[PATH_MAX];
    sprintf(loc, "%.*s/todos.db", (int)(strlen(path) - strlen(argv[0]) + 1), path);

    sqlite3* db = init_db(loc); 
    if (db == NULL)
        return -1;


    if (strcmp(argv[1], "list") == 0) {
        Todo* todos = todo_get_all(db);
        

        for (int i = 0; todos[i].title != NULL; i++) {
            if (!todos[i].done)
                printf(" [%d] %s \n", todos[i].id, todos[i].title);
            else 
                printf(" [%d] %s [DONE]\n", todos[i].id, todos[i].title);


            free(todos[i].title);
        }
        
        free(todos);
    }
    else if (strcmp(argv[1], "done") == 0) {
        int todo = todo_done(db, argv[2]);
    }
    else if (strcmp(argv[1], "redo") == 0) {
        int todo = todo_redo(db, argv[2]);

    } else {
        printf("id provided: %s\n", argv[1]);
        Todo todo = todo_get(db, argv[1]);
    }
 
    return 0;
}
