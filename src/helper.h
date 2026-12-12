#pragma once

#include <sqlite3.h>
#include <stdint.h> 

typedef struct {
    uint8_t id;
    char* title;
    char* desc;
} Todo;

Todo get_todo(int id);
