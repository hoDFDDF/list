#ifndef _CREATE_LOG_FILE_
#define _CREATE_LOG_FILE_

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "list_functions.h"

void CreateLOGFile(List_t* list);
void DrawGraphNodes(List_t* list, FILE* dot_file);
void MakeArrow(List_t* list, FILE* dot_file);
void SetRankToNodes(List_t* list, FILE* dot_file);

#endif //_CREATE_LOG_FILE_