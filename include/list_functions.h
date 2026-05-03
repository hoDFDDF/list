#ifndef _LIST_H_
#define _LIST_H_

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "ListErr_t.h"

typedef double data_t;
typedef int next_t;
typedef int prev_t;

typedef struct {

    data_t* data;
    next_t* next;
    prev_t* prev;

    int free_cell;
    int head;
    int tail;
    
    size_t capacity;
    size_t current_numb_of_nodes;

} List_t;

  
void ListConstructor(List_t* list);
void ListDestructor(List_t* list);

ListErr_t InsertAfter(List_t* list, data_t value, int pos_index);
ListErr_t FrontInsert(List_t* list, data_t value);
size_t GetFirstFreeCellInList(List_t* list);
ListErr_t InsertBefore(List_t* list, data_t value, int pos_index);
ListErr_t ListVerify(List_t* list);
ListErr_t ListDump(List_t* list, const char* func_name);

#endif //_LIST_H_