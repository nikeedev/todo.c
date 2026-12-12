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

#include "todo.h" 


sqlite3* init_db(char* loc) {
    sqlite3* db;
    int rc;
    
    // printf("loc: %s\n", loc);
    rc = sqlite3_open(loc, &db);
    if (rc) {
        fprintf(stderr, "could not open todo database (todos.db): %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return NULL;
    }

    return db;
}


static int callback(void *a_param, int argc, char **argv, char **column){
    int todos = 0;

    for (int i = 0; i < (int)(argc/3); i++) {
        printf("id: %s, title: %s, desc: %s\n", argv[i], argv[i+1], argv[i+2]);
        todos++;
    }

    printf("\n\n%d todo's in DB\n", todos);

    return 0;
}

Todo* todo_get_all(sqlite3* db) {
    int rc;
    char* err = 0;

    rc = sqlite3_exec(db, "SELECT * FROM todos", callback, 0, &err);

    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err);
        sqlite3_free(err);
    }
}

Todo todo_get(sqlite3* db, char* id) {
    
}


int todo_done(sqlite3* db, char* id) {
    
}

int todo_redo(sqlite3* db, char* id) {

}

