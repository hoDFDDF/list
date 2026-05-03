#include "list_functions.h"
#include "ListErr_t.h"
#include <assert.h>
#include <stdlib.h>

void ListConstructor(List_t* list){
    assert(list != NULL);

    list->capacity = 8;
    list->current_numb_of_nodes = 0;
    
    list->data = (data_t*)calloc(list->capacity + 1, sizeof(data_t));
    list->next = (next_t*)calloc(list->capacity + 1, sizeof(next_t));
    list->prev = (prev_t*)calloc(list->capacity + 1, sizeof(prev_t));

    for (size_t i = 1; i <= list->capacity; i++) {
        list->prev[i] = -1;
    }
    
    for (size_t i = 1; i < list->capacity; i++) {
        list->next[i] = i + 1;
    }
    list->next[list->capacity] = 0;

    list->data[0] = 0xDEAD;
    list->next[0] = 0;
    list->prev[0] = 0;

    list->free_cell = 1;
    list->head = 0;
    list->tail = 0;
}

ListErr_t InsertAfter(List_t* list, data_t value, int pos_index){  
    if (list == NULL) return LIST_PTR_NULL;
    if (pos_index < 0 || pos_index > (int)list->capacity) return LIST_INVALID_INDEX;
    
    size_t curr_free_cell_pos = GetFirstFreeCellInList(list);
    if (curr_free_cell_pos == 0) {
        return LIST_NO_FREE_CELLS;  
    }
    
    list->data[curr_free_cell_pos] = value;
    
    next_t old_next_pos = list->next[pos_index];
    list->next[pos_index] = curr_free_cell_pos; 
    list->next[curr_free_cell_pos] = old_next_pos;
    
    list->prev[curr_free_cell_pos] = pos_index;

    if (old_next_pos != 0) {
        list->prev[old_next_pos] = curr_free_cell_pos;
    }

    if (pos_index == 0) {
        list->head = curr_free_cell_pos;
    }

    if (pos_index == list->tail) {
        list->tail = curr_free_cell_pos;
    }
    
    list->current_numb_of_nodes++;
    return LIST_VERIFIDE;
}

ListErr_t FrontInsert(List_t* list, data_t value){
    if (list == NULL) return LIST_PTR_NULL;
    return InsertAfter(list, value, 0);
}

ListErr_t ListNodeDelete(List_t* list, int pos_index){
    
    if (list == NULL) return LIST_PTR_NULL;
    ListVerify(list);
    
    list->next[pos_index] = list->next[pos_index + 1];
    
    return LIST_VERIFIDE;
}
ListErr_t InsertBefore(List_t* list, data_t value, int pos_index){
    if (list == NULL) return LIST_PTR_NULL;
    ListVerify(list);
    
    if (pos_index == list->head) {
        return InsertAfter(list, value, 0);
    }
    
    int prev_index = list->prev[pos_index];
    if (prev_index < 0 || prev_index > (int)list->capacity) {
        return LIST_INVALID_INDEX;
    }
    
    return InsertAfter(list, value, prev_index);
}  


size_t GetFirstFreeCellInList(List_t* list){
    if (list == NULL) return 0;
    if (list->free_cell == 0) return 0;
    
    size_t curr_free_cell_pos = list->free_cell;
    list->free_cell = list->next[curr_free_cell_pos];
    return curr_free_cell_pos;
}

ListErr_t ListVerify(List_t* list){
    if (list == NULL) return LIST_PTR_NULL;
    
    ListErr_t status = LIST_VERIFIDE;
    
    if (list->data == NULL)                            status |= LIST_DATA_NULL;
    if (list->current_numb_of_nodes > list->capacity)  status |= LIST_ERROR_OVERFLOW;
    if (list->head > list->capacity)                   status |= LIST_INVALID_INDEX;
    if (list->tail > list->capacity)                   status |= LIST_INVALID_INDEX;
    if (list->free_cell > list->capacity)              status |= LIST_INVALID_INDEX;
    
    int node_count = 0;
    int current = list->head;
    
    while (current != 0 && current <= (int)list->capacity && node_count <= (int)list->capacity) {
        node_count++;
        
        if (list->prev[current] < -1 || list->prev[current] > (int)list->capacity) {
            status |= LIST_INVALID_INDEX;
        }
        
        if (list->next[current] < 0 || list->next[current] > (int)list->capacity) {
            status |= LIST_INVALID_INDEX;
        }
        
        current = list->next[current];
    }
    
    if (node_count != list->current_numb_of_nodes) {
        status |= LIST_ERROR_SIZE;
    }
    
    return status;
}

ListErr_t ListDump(List_t* list, const char* func_name){
    if (list == NULL) {
        printf("ListDump: LIST IS NULL\n");
        return LIST_PTR_NULL;
    }
    
    printf("=== List Dump called from %s ===\n", func_name);
    printf("List ptr: %p\n", list);
    printf("Capacity: %zu\n", list->capacity);
    printf("Size: %zu\n", list->current_numb_of_nodes);
    printf("Head: %d\n", list->head);
    printf("Tail: %d\n", list->tail);
    printf("Free cell: %d\n", list->free_cell);
    
    ListErr_t status = ListVerify(list);
    printf("Status: ");
    for (int i = 7; i >= 0; i--) {
        printf("%c", (status >> i & 1) ? '1' : '0');
    }
    printf(" (0x%02X)\n", status);
    
    printf("\nIndex\tData\tNext\tPrev\tStatus\n");
    for (size_t i = 0; i <= list->capacity; i++) {
        const char* cell_status = "USED";
        if (i == 0) cell_status = "SERVICE";
        else if (list->prev[i] == -1) cell_status = "FREE";
        
        printf("%zu\t%.2lf\t%d\t%d\t%s\n", 
               i, list->data[i], list->next[i], list->prev[i], cell_status);
    }
    printf("=== End of Dump ===\n\n");
    
    return DUMP_EXIT;
}

void ListDestructor(List_t* list){
    if (list == NULL) return;
    
    free(list->data);
    free(list->next);
    free(list->prev);
    
    list->data = NULL;
    list->next = NULL;
    list->prev = NULL;
    list->capacity = 0;
    list->current_numb_of_nodes = 0;
    list->head = 0;
    list->tail = 0;
    list->free_cell = 0;
}