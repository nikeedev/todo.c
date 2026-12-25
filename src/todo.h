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

#pragma once

#include <stdint.h> 
#include <stdio.h> 
#include <malloc.h>
#include <string.h> 
#include <stdbool.h> 
#include <linux/limits.h>
#include <time.h>
#include <stdlib.h>
#include <unistd.h> 
#include <errno.h>
#include <sys/wait.h>

#include <sqlite3.h>

#define MAX_STRING_SIZE 2048

typedef struct {
    uint8_t id;
    char* title;
    char* desc;
    bool done;
    time_t timestamp;
} Todo;

sqlite3* init_db(char* loc);

Todo* todo_get_all(sqlite3* db, int* tasks_len); 
Todo todo_get(sqlite3* db, char* id);

int todo_done(sqlite3* db, char* id);
int todo_undo(sqlite3* db, char* id);

int todo_remove(sqlite3* db, char* id);

int64_t todo_add(sqlite3* db, char* title);

bool is_id_in_db(sqlite3* db, char* id);

