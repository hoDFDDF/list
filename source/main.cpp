#include <stdio.h>
#include <stdlib.h>

#include "CreateLogs.h"

int main(){

    List_t list = {};
    
    ListConstructor(&list);
    InsertAfter(&list, 10.2, 0);

    ListDump(&list, "main.cpp");

    InsertAfter(&list, 134.2, 0);
//
    ListDump(&list, "main.cpp");
//
    //InsertAfter(&list,  1234123.2, 1);
//
    //InsertAfter(&list, 234.1, -2000);
    //ListDump(&list, "main.cpp");
////
    //InsertAfter(&list, 1212.1, 0);
//
    //ListDump(&list, "main.cpp");
//
    //InsertAfter(&list, 232.1, 2);

    CreateLOGFile(&list);
    //ListDump(&list, "main.cpp");
    return 0;
}