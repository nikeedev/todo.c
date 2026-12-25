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

// #define debug

#include <ctype.h>

#include "todo.h"

bool isNumber(char* text) {
    
    int c = 0;
    int i = 0;
    while (text[i] != '\0') {
        if (isdigit(text[i])) c++;

        i++;
    }

    return c == i;
}

int main(int argc, char** argv) {
#ifndef debug 

    #if defined(__WINDOWS__)
    // https://learn.microsoft.com/en-us/windows/win32/api/libloaderapi/nf-libloaderapi-getmodulefilenamea
    // Something with GetModuleFileName()
    // ...
    #elif defined(__unix__) // For linux
    char path[PATH_MAX];
    ssize_t len = readlink("/proc/self/exe", path, sizeof(path) - sizeof(char));

    if (len == -1) {
        printf("error: could not retrieve current executable's location.\n");
        return 0;
    }
    path[len] = '\0';
    #endif


    char loc[PATH_MAX];
    sprintf(loc, "%.*s/todos.db", (int)(strlen(path) - 5), path);

#else
    char* loc = "/home/nikee/dev/todo.c/todos.db";
#endif 
    #ifdef debug
        printf("loc: %s\n", loc);
    #endif

    /// main DB and argument parsing:

    sqlite3* db = init_db(loc); 
    if (db == NULL)
        return -1;
    
    int tasks_len = 0;
    Todo* todos = todo_get_all(db, &tasks_len);


    if (argc == 1) {
        for (int i = 0; todos[i].title != NULL; i++) {
            if (!todos[i].done)
                printf(" [%d] %s \n", todos[i].id, todos[i].title);
            else 
                printf(" [%d] %s [DONE]\n", todos[i].id, todos[i].title);


            free(todos[i].title);
        }
        
        free(todos);
    } else if (!strcmp(argv[1], "done") && argc > 2) {
        if (!isNumber(argv[2])) {
            printf("Commands: \
                \n\t(nothing): lists all of the current and done tasks.\
                \n\t<task_id>: prints out the contents of the task with the provided ID.\
                \n\tdone <task_id>: marks task_id as done.\
                \n\tundo <task_id>: marks task_id as undone.\
                \n\tadd <task_title>: opens vim where you can type in the description.\
                \n\trm <task_id>: removes the task from the list.\n");
            return 0;
        }

        int status = todo_done(db, argv[2]);
            
        if (status != -1) {
            printf("Marked %s as done\n", argv[2]);
        }
    } else if (!strcmp(argv[1], "undo") && argc > 2) {
        if (!isNumber(argv[2])) {
            printf("Commands: \
                \n\t(nothing): lists all of the current and done tasks.\
                \n\t<task_id>: prints out the contents of the task with the provided ID.\
                \n\tdone <task_id>: marks task_id as done.\
                \n\tundo <task_id>: marks task_id as undone.\
                \n\tadd <task_title>: opens vim where you can type in the description.\
                \n\trm <task_id>: removes the task from the list.\n");
            return 0;
        }

        int status = todo_undo(db, argv[2]);
    
        if (status != -1) {
            printf("Marked %s as undone\n", argv[2]);
        }
    } else if (!strcmp(argv[1], "add")) {
        int64_t id = todo_add(db, argv[2]);
        
        if (id != -1) {
            printf("Created task with ID %ld\n", id);
        }
    } else if (!strcmp(argv[1], "rm") && argc > 2) {
        if (!isNumber(argv[2])) {
            printf("Commands: \
                \n\t(nothing): lists all of the current and done tasks.\
                \n\t<task_id>: prints out the contents of the task with the provided ID.\
                \n\tdone <task_id>: marks task_id as done.\
                \n\tundo <task_id>: marks task_id as undone.\
                \n\tadd <task_title>: opens vim where you can type in the description.\
                \n\trm <task_id>: removes the task from the list.\n");
            return 0;
        }
 

        bool found = is_id_in_db(db, argv[2]);
        if (!found) {
            printf("%s: Task ID %s does not exist in the DB.\n", argv[0], argv[2]);
            return 0;
        }

        int status = todo_remove(db, argv[2]);

        if (status != -1) {
            printf("Removed task ID %s\n", argv[2]);
        }
    } else if (argc == 2) {
        if (!isNumber(argv[1])) {
            printf("Commands: \
                \n\t(nothing): lists all of the current and done tasks.\
                \n\t<task_id>: prints out the contents of the task with the provided ID.\
                \n\tdone <task_id>: marks task_id as done.\
                \n\tundo <task_id>: marks task_id as undone.\
                \n\tadd <task_title>: opens vim where you can type in the description.\
                \n\trm <task_id>: removes the task from the list.\n");
            return 0;
        }
        #ifdef debug 
        printf("id provided: %s\n", argv[1]); 
        #endif

        // Check if the ID exist
        bool found = is_id_in_db(db, argv[1]);
        if (!found) {
            printf("%s: Task ID %s does not exist in the DB.\n", argv[0], argv[1]);
            return 0;
        }

        Todo todo = todo_get(db, argv[1]);
        
        char* time = ctime(&todo.timestamp);
        
        char done[7] = "";
        if (todo.done) {
            sprintf(done, "[DONE]");
        }
        
        printf("[%d] %s %s\n  %s\n%s\n", todo.id, todo.title, done, time, todo.desc);
        
        free(todo.title);
        free(todo.desc);
    } else {
        // printf("%s: \"%s\" is not a valid command.\n", argv[0], argv[1]);
        printf("Commands: \
                \n\t(nothing): lists all of the current and done tasks.\
                \n\t<task_id>: prints out the contents of the task with the provided ID.\
                \n\tdone <task_id>: marks task_id as done.\
                \n\tundo <task_id>: marks task_id as undone.\
                \n\tadd <task_title>: opens vim where you can type in the description.\
                \n\trm <task_id>: removes the task from the list.\n");
    }

    return 0;
}
