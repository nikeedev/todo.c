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


static int callback(void *Todo, int argc, char **argv, char **column){
    printf("id: %s, title: %s, desc: %s (argc: %d)\n", argv[0], argv[1], argv[2], argc);
     
    return 0;
}

Todo* todo_get_all(sqlite3* db) {
    int rc;
    char* err = 0;

    Todo* todos = calloc(20, sizeof(Todo));

    sqlite3_stmt *stmt;
    const char *sql = "SELECT * FROM todos;";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        return NULL;
    }

    int i = 0;
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        const unsigned char* title = sqlite3_column_text(stmt, 1);  
        const unsigned char* desc = sqlite3_column_text(stmt, 2);
        int done = sqlite3_column_int(stmt, 3);

        todos[i] = (Todo){id, title ? strdup((const char*)title) : NULL, desc ? strdup((const char*)desc) : NULL, done};

        i++;
    }
    
    sqlite3_finalize(stmt); // Clean up 
    
    return todos;
}

Todo todo_get(sqlite3* db, char* id) {
    
}


int todo_done(sqlite3* db, char* id) {
    
}

int todo_redo(sqlite3* db, char* id) {

}

