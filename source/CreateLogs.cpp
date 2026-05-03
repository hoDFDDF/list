#include "CreateLogs.h"
#include <assert.h>
#include <stdlib.h>

void CreateLOGFile(List_t* list){
   FILE* dot_file = fopen("LOGS.dot", "w");  

   assert(list != NULL);
   assert(dot_file != NULL); 

   fprintf(dot_file, "digraph G {\n");
   fprintf(dot_file, "    rankdir=TB;\n"); // Изменим на вертикальное направление
   fprintf(dot_file, "    node [shape=plaintext];\n");
   fprintf(dot_file, "    splines=ortho;\n"); 
   
   DrawGraphNodes(list, dot_file);
   SetRankToNodes(list, dot_file);
   MakeArrow(list, dot_file);

   fprintf(dot_file, "}\n");
   fclose(dot_file);
   
   system("dot -Tpng LOGS.dot -o LOGS.png");
}

void DrawGraphNodes(List_t* list, FILE* dot_file){
    for (size_t i = 0; i <= list->capacity; i++) {
        const char* fillcolor = "";
        const char* bordercolor = "black";

        if (i == 0) {
            fillcolor = "#691236";
            bordercolor = "#691236";
        }
        else if (list->prev[i] == -1) {
            fillcolor = "#445c00";
            bordercolor = "#445c00";
        }
        else if (i == list->head && i == list->tail) {
            fillcolor = "#edb1f1";
            bordercolor = "#edb1f1";
        }
        else if (i == list->head) {
            fillcolor = "#5f3035";
            bordercolor = "#5f3035";
        }
        else if (i == list->tail) {
            fillcolor = "#305551";
            bordercolor = "#305551";
        }
        else {
            fillcolor = "#2799a0";
            bordercolor = "#2799a0";
        }

        if (list->next[i] > list->capacity ||
            list->next[i] < 0 || 
            list->prev[i] > list->capacity ||
            list->prev[i] < -1) {
            
            fillcolor = "red";
            bordercolor = "red";
        }

        fprintf(dot_file,
            "    node%d [label=<\n"
            "        <TABLE BORDER=\"1\" CELLBORDER=\"1\" CELLSPACING=\"0\" CELLPADDING=\"4\">\n"
            "        <TR><TD COLSPAN=\"2\" BGCOLOR=\"%s\"><FONT COLOR=\"white\"><B>Index: %d</B></FONT></TD></TR>\n"
            "        <TR><TD>Data:</TD><TD>%.2lf</TD></TR>\n"
            "        <TR><TD>Next:</TD><TD>%d</TD></TR>\n"
            "        <TR><TD>Prev:</TD><TD>%d</TD></TR>\n"
            "        </TABLE>\n"
            "    >, fillcolor=\"%s\", color=\"%s\", style=\"filled\"];\n",
            (int)i, fillcolor, (int)i, list->data[i], list->next[i], list->prev[i], 
            fillcolor, bordercolor);
    }
}

void MakeArrow(List_t* list, FILE* dot_file){
    // Основные next связи (логический список)
    fprintf(dot_file, "    // Main list connections (next)\n");
    fprintf(dot_file, "    edge [color=\"#0066cc\", arrowhead=\"normal\", penwidth=2];\n");
    
    int current = list->head;
    while (current != 0 && current <= (int)list->capacity) {
        int next = list->next[current];
        if (next != 0 && next <= (int)list->capacity && list->prev[next] == current) {
            fprintf(dot_file, "    node%d -> node%d;\n", current, next);
        }
        current = next;
    }
    
    // Prev связи (обратные)
    fprintf(dot_file, "    // Prev connections\n");
    fprintf(dot_file, "    edge [color=\"#cc6600\", style=\"dashed\", constraint=false];\n");
    
    current = list->tail;
    while (current != 0 && current <= (int)list->capacity) {
        int prev = list->prev[current];
        if (prev > 0 && prev <= (int)list->capacity && list->next[prev] == current) {
            fprintf(dot_file, "    node%d -> node%d;\n", current, prev);
        }
        current = prev;
    }
    
    // Свободные ячейки (связи в списке свободных)
    fprintf(dot_file, "    // Free list connections\n");
    fprintf(dot_file, "    edge [color=\"#445c00\", style=\"dotted\", arrowhead=\"empty\"];\n");
    
    int free_current = list->free_cell;
    while (free_current != 0 && free_current <= (int)list->capacity) {
        int next_free = list->next[free_current];
        if (next_free != 0 && next_free <= (int)list->capacity) {
            fprintf(dot_file, "    node%d -> node%d;\n", free_current, next_free);
        }
        free_current = next_free;
    }
    
    // Ошибочные связи
    fprintf(dot_file, "    // Error connections\n");
    fprintf(dot_file, "    edge [color=\"red\", penwidth=3, arrowsize=1.5];\n");
    
    for (size_t i = 1; i <= list->capacity; i++) {
        int next = list->next[i];
        if ((unsigned)next > list->capacity || next < 0) {
            fprintf(dot_file, "    node%d -> node_error_%d [label=\"ERROR\"];\n", (int)i, (int)i);
        }
    }
}

void SetRankToNodes(List_t* list, FILE* dot_file){
    // Основной список (занятые ячейки)
    fprintf(dot_file, "    // Main list (used cells)\n");
    fprintf(dot_file, "    { rank = same; ");
    
    int current = list->head;
    while (current != 0 && current <= (int)list->capacity) {
        fprintf(dot_file, "node%d; ", current);
        current = list->next[current];
    }
    fprintf(dot_file, "}\n");
    
    // Список свободных ячеек (отдельный уровень)
    fprintf(dot_file, "    // Free list (separate level)\n");
    fprintf(dot_file, "    { rank = same; ");
    
    int free_current = list->free_cell;
    while (free_current != 0 && free_current <= (int)list->capacity) {
        fprintf(dot_file, "node%d; ", free_current);
        free_current = list->next[free_current];
    }
    fprintf(dot_file, "}\n");
    
    // Неиспользуемые ячейки (если есть)
    fprintf(dot_file, "    // Unused cells\n");
    fprintf(dot_file, "    { rank = same; ");
    for (size_t i = 1; i <= list->capacity; i++) {
        if (list->prev[i] == -1) {
            // Проверяем, что ячейка действительно не в списке свободных
            int found = 0;
            int free_check = list->free_cell;
            while (free_check != 0 && free_check <= (int)list->capacity) {
                if (free_check == (int)i) {
                    found = 1;
                    break;
                }
                free_check = list->next[free_check];
            }
            if (!found) {
                fprintf(dot_file, "node%d; ", (int)i);
            }
        }
    }
    fprintf(dot_file, "}\n");
    
    // Специальные метки
    fprintf(dot_file, "    // Special labels\n");
    fprintf(dot_file, "    head_label [label=\"HEAD: %d\", shape=plaintext, fontcolor=\"red\"];\n", list->head);
    fprintf(dot_file, "    tail_label [label=\"TAIL: %d\", shape=plaintext, fontcolor=\"blue\"];\n", list->tail);
    fprintf(dot_file, "    free_label [label=\"FREE: %d\", shape=plaintext, fontcolor=\"green\"];\n", list->free_cell);
    
    // Связываем метки с узлами
    if (list->head > 0 && list->head <= (int)list->capacity) {
        fprintf(dot_file, "    head_label -> node%d [color=red, style=dashed, constraint=false];\n", list->head);
    }
    if (list->tail > 0 && list->tail <= (int)list->capacity) {
        fprintf(dot_file, "    tail_label -> node%d [color=blue, style=dashed, constraint=false];\n", list->tail);
    }
    if (list->free_cell > 0 && list->free_cell <= (int)list->capacity) {
        fprintf(dot_file, "    free_label -> node%d [color=green, style=dashed, constraint=false];\n", list->free_cell);
    }
    
    fprintf(dot_file, "    { rank = same; head_label; tail_label; free_label; }\n");
}