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

Todo* todo_get_all(sqlite3* db, int* tasks_len) {
    Todo* todos = calloc(20, sizeof(Todo));

    sqlite3_stmt* stmt;
    char* sql = "SELECT * FROM todos";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        return NULL;
    }

    int i = 0;
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        const unsigned char* title = sqlite3_column_text(stmt, 1);  
        const unsigned char* desc = sqlite3_column_text(stmt, 2);
        int done = sqlite3_column_int(stmt, 3);
        time_t timestamp = sqlite3_column_int(stmt, 4);

        todos[i] = (Todo){id, strdup((char*)title), strdup((char*)desc), done, timestamp};

        i++;
    }
    *tasks_len = i;
    sqlite3_finalize(stmt); // Clean up 

    return todos;
}

Todo todo_get(sqlite3* db, char* id) {
    Todo todo = {};

    sqlite3_stmt* stmt;
    char* sql = "SELECT * FROM todos WHERE id = ?";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        return todo;
    }
    
    sqlite3_bind_int(stmt, 1, atoi(id));

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        const unsigned char* title = sqlite3_column_text(stmt, 1);  
        const unsigned char* desc = sqlite3_column_text(stmt, 2);
        int done = sqlite3_column_int(stmt, 3);
        int time = sqlite3_column_int(stmt, 4);

        todo = (Todo){id, strdup((char*)title), strdup((char*)desc), done, time};
    }

    sqlite3_finalize(stmt); // Clean up 

    return todo;
}


int todo_done(sqlite3* db, char* id) {
    Todo status = todo_get(db, id);

    if (status.done != 1) {
        int rc;
        char* err = 0;

        char sql[128];
        sprintf(sql, "UPDATE todos SET done = 1 WHERE id = %d", atoi(id));


        rc = sqlite3_exec(db, sql, NULL, 0, &err);
        if(rc != SQLITE_OK){
            fprintf(stderr, "SQL error: %s\n", err);
            sqlite3_free(err);
            return -1;
        }

        return 0;

    } else {
        printf("Task %s is already marked as done!\n", id);
        return 0;
    }
}
    
int todo_undo(sqlite3* db, char* id) {
    Todo status = todo_get(db, id);

    if (status.done != 0) {
        int rc;
        char* err = 0;

        char sql[128];
        sprintf(sql, "UPDATE todos SET done = 0 WHERE id = %d", atoi(id));


        rc = sqlite3_exec(db, sql, NULL, 0, &err);
        if(rc != SQLITE_OK){
            fprintf(stderr, "SQL error: %s\n", err);
            sqlite3_free(err);
            return -1;
        }

        return 0;

    } else {
        printf("Task %s is already marked as undone!\n", id);
        return 0;
    }
}

int todo_remove(sqlite3* db, char* id) {
    int rc;
    char* err = 0;

    char sql[128];
    sprintf(sql, "DELETE FROM todos WHERE id = %d", atoi(id));

    rc = sqlite3_exec(db, sql, NULL, 0, &err);
    if(rc != SQLITE_OK){
        fprintf(stderr, "SQL error: %s\n", err);
        sqlite3_free(err);
        return -1;
    }

    return 0;
}


int64_t todo_add(sqlite3* db, char* title) {
    time_t current_time = time(0);

    char template[] = "/tmp/todoc.XXXXXX";
    int file = mkstemp(template);
    if (file == -1) {
        return -1;
    }

    close(file);

    pid_t pid = fork();
    if (pid == -1) {
        unlink(template);
        return -1;
    }
    if (pid == 0) {
        execlp("vim", "vim", template, NULL);
        _exit(127);
    }

    int status;
    if (waitpid(pid, &status, 0) == -1) {
        perror("waitpid");
        unlink(template);
        return -1;
    }
    if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
        unlink(template);
        return -1;
    }

    FILE* f = fopen(template, "r");
    char desc[MAX_STRING_SIZE];

    if (!f) {
        fprintf(stderr, "Error reading file \"%s\" (%d)\n", template, errno);
        fclose(f);
        unlink(template);
        exit(EXIT_FAILURE);
    }
    char line[MAX_STRING_SIZE];
    desc[0] = '\0';

    while (fgets(line, sizeof line, f)) {
        line[strcspn(line, "\n")] = '\0';
        
        strncat(desc, line, MAX_STRING_SIZE - strlen(desc) - 1);
        strncat(desc, "\n", MAX_STRING_SIZE - strlen(desc) - 1);
    }
    
    fclose(f);
    // printf("%s", desc);

    unlink(template);

    sqlite3_stmt* stmt;
    char* sql = "INSERT INTO todos (title, desc, done, timestamp) VALUES (?,?,0,?)"; 

    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

    sqlite3_bind_text(stmt, 1, title, -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, desc, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int64(stmt, 3, current_time);


    sqlite3_int64 id;

    if (sqlite3_step(stmt) == SQLITE_DONE) {
        id = sqlite3_last_insert_rowid(db);
    }

    sqlite3_finalize(stmt);
    
    return (uint64_t)id;
}


bool is_id_in_db(sqlite3* db, char* id) {
    int tasks_len = 0;
    Todo* todos = todo_get_all(db, &tasks_len);

    bool found = false;
    int num_id = atoi(id);
    for (int i = 0; i < tasks_len; i++) {
        if (todos[i].id == num_id) found = true;
    }
    return found;
}

