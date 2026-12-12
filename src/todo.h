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

#include <sqlite3.h>

typedef struct {
    uint8_t id;
    char* title;
    char* desc;
    bool done;
} Todo;

sqlite3* init_db(char* loc);

Todo* todo_get_all(sqlite3* db); 
Todo todo_get(sqlite3* db, char* id);

int todo_done(sqlite3* db, char* id);
int todo_redo(sqlite3* db, char* id);

