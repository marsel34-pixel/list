#include "list.h"
#include <direct.h>
#include <time.h>
#include <random>
#include <string.h>

#ifdef WorkedVerifier
static int verifier(List* list);


static FILE* htmlInit(List *list);
static void addDumpToHtml(List *list, const char* namePng, const char* ErrorMessage);
void EndWorkWithHtml(List *list);
#endif

void initialize(List *list, int startSize)
{
    assert(list);

    static int timeStart = 1000;
    list->startEmpty = 1;
    //printf("time = %d", timeStart);
    #ifdef WorkedVerifier
    list->timeCreated = timeStart;
    list->dumpFile = htmlInit(list);
    #endif

    list->data = (int*)calloc(startSize, 4);
    list->next = (int*)calloc(startSize, 4);
    list->prev = (int*)calloc(startSize, 4);

    list->next[0] = 0;
    list->prev[0] = 0;

    for (int i = 1; i < startSize; i++)
    {
        list->next[i] = -1 * (i + 1);
        list->prev[i] = -1;
    }
    for (int i = 0; i < startSize; i++)
    {
        list->data[i] = PoizonNumber;
    }
    list->size = startSize;

    //list->timeCreated = timeStart;
}



int PushByIndex(List *list, int indexEl, int element)
{
    int indexAdd = 0;
    int indexElBefore = 0;
    
    #ifdef WorkedVerifier
        verifier(list);
    #endif
    indexAdd = list->startEmpty;
    list->startEmpty = -list->next[list->startEmpty];
    //printf("index add %d\n", indexAdd);
    list->data[indexAdd] = element;

    for (int i = 0; i < indexEl; i++)
    {
        indexElBefore = list->next[indexElBefore];
    }
    
    list->prev[indexAdd] = indexElBefore;
    list->prev[list->next[indexElBefore]] = indexAdd;

    list->next[indexAdd] = list->next[indexElBefore];
    list->next[indexElBefore] = indexAdd;

    return indexAdd;
}

void PopByIndex(List *list, int indexEl)
{
    #ifdef WorkedVerifier
        verifier(list);
    #endif
    int indexBeforeDelete = 0;
    int buf = 0;

    //ListDump(list);
    for (int i = 0; i < indexEl; i++)
    {
        indexBeforeDelete = list->next[indexBeforeDelete];
    }
    //printf("del = %d\n", list->next[list->next[indexBeforeDelete]]);
    buf = list->next[list->next[indexBeforeDelete]];

    list->prev[list->next[indexBeforeDelete]] = -1;
    list->prev[list->next[list->next[indexBeforeDelete]]] = indexBeforeDelete;

    list->next[list->next[indexBeforeDelete]] = -1;
    list->data[list->next[indexBeforeDelete]] = PoizonNumber;
    list->next[indexBeforeDelete] = buf;
}

int pushByAdress(List *list, int adress, int data)
{
    #ifdef WorkedVerifier
        verifier(list);
        if (list->next[adress] == -1 || list->prev[adress] == -1)
        {
            ListDump(list, "Push by NULL adress");
        }
    #endif
    int indexAdd = 0;
    //int indexElBefore = 0;
    indexAdd = list->startEmpty;
    list->startEmpty = -list->next[list->startEmpty];

    //printf("index add %d\n", indexAdd);
    list->data[indexAdd] = data;

    list->next[indexAdd] = list->next[adress];
    list->prev[indexAdd] = adress;
    list->prev[list->next[adress]] = indexAdd;
    list->next[adress] = indexAdd;

    return indexAdd;
}

int popByAdress(List *list, int adress)
{
    #ifdef WorkedVerifier
        verifier(list);
    #endif
    int indexToreturn = list->prev[adress];

    //printf("index add %d\n", indexAdd);

    list->data[adress] = PoizonNumber;
    list->next[list->prev[adress]] = list->next[adress];
    list->prev[list->next[adress]] = list->prev[adress];
    list->next[adress] = -list->startEmpty;
    list->startEmpty = adress;
    list->prev[adress] = -1;
    return indexToreturn;
}

int getAnotherAdress(List *list, int adress, int move)
{
    #ifdef WorkedVerifier
        verifier(list);
    #endif
    if (move < 0)
    {
        for (int i = 0; i < -move; i++)
        {
            adress = list->prev[adress];
        }
        return adress;
    }
    else
    {
        for (int i = 0; i < move; i++)
        {
            adress = list->prev[adress];
        }
        return adress;
    }

}
void endWorkWithList(List *list)
{
    assert(list);
    
    assert(list->data);
    free(list->data);
    
    assert(list->next);
    free(list->next);

    assert(list->prev);
    free(list->prev);

    #ifdef WorkedVerifier
    EndWorkWithHtml(list);
    #endif
}
#ifdef WorkedVerifier

static int verifier(List* list)
{
    if (list == NULL)
    {
        printf("list is NULL\n");
        assert(0);
    }
    if (list->next[0] < 0 || list->prev[0] < 0)
    {
        ListDump(list,"something wrong with 0 element\n");
        return 1;
    }
    int currectElement = list->next[0];

    for (int i = 0; currectElement != 0; i++)
    {
        if(i > list->size)
        {
            ListDump(list, "infinyty cicle\n");
            return 1;
        }
        currectElement = list->next[currectElement];
    }
    currectElement = list->prev[0];
    for (int i = 0; currectElement != 0; i++)
    {
        if(i > list->size)
        {
            ListDump(list, "infinyty cicle\n");
            return 1;
        }
        currectElement = list->prev[currectElement];
    }
    return 0;
}


void ListDump(List *list, const char* ErrorMasage)
{
    assert(list);
    assert(ErrorMasage);
    
    static int numberPng = 0;
    numberPng++;
    char bufferForComand[40] = {};
    sprintf(bufferForComand, "dump%d/dio%d/text.txt", list->timeCreated, list->numberList);
    FILE* dump = fopen(bufferForComand, "w");
    fprintf(dump, "digraph graphname \n{\nbgcolor=\"#0a0e17\"; rankdir=LR;\nnode [shape=box, style=\"filled,rounded\","
            "color = \"#00fff9\" fillcolor=\"#12172b\", fontcolor = \"#37e4f4\" fontname=\"Comic Sans MS\"];"
            "edge [color=\"#b026ff\", penwidth=1.5, arrowsize=0.8];");

    int element_now = 0;
    int elementPrev = 0;
    fprintf(dump, "z0 [shape=Mrecord,label=\"data = %d|next = %d | prev = %d\"]\n", list->data[element_now], list->next[element_now], list->prev[element_now]);
    element_now = list->next[element_now];

    char isEnd = 0;
    for (int i = 1; isEnd == 0 && i < list->size; i++)
    {
        if (element_now == 0)
        {
            isEnd = 1;
            fprintf(dump, "z%d->z%d [weight=1][dir = both];\n", elementPrev, element_now);
        }
        else{
            //fprintf("element")
            fprintf(dump, "z%d [shape=Mrecord,label=\"data = %d|next = %d | prev = %d\"]\n", element_now, list->data[element_now], list->next[element_now], list->prev[element_now]);
            //printf("svo");
            if (elementPrev == list->prev[list->next[elementPrev]])
            {
                fprintf(dump, "z%d->z%d [weight=1000][dir = both];\n", elementPrev, element_now);
            }
            else
            {
                fprintf(dump, "z%d->z%d [weight=1000];\n", elementPrev, element_now);
            }
        }   
        elementPrev = element_now;
        element_now = list->next[element_now];
    }
    element_now = 0;
    elementPrev = 0;
    //fprintf(dump, "z0 [shape=Mrecord,label=\"data = %d|next = %d | prev = %d\"]\n", list->data[element_now], list->next[element_now], list->prev[element_now]);
    element_now = list->prev[element_now];
    for (int i = 1; element_now != 0 && i < list->size; i++)
    {
        //fprintf(dump, "z%d [shape=Mrecord,label=\"data = %d|next = %d | prev = %d\"]\n", elementPrev, list->data[element_now], list->next[element_now], list->prev[element_now]);
        //printf("svo");
        if (list->next[list->prev[elementPrev]] != elementPrev)
        {
            fprintf(dump, "z%d->z%d\n", elementPrev, element_now);
        }
        
        elementPrev = element_now;
        element_now = list->prev[element_now];
    }
    element_now = list->startEmpty;
    fprintf(dump, "{ e%d[color = \"#18c627\" fillcolor=\"#1b321d\", fontcolor = \"#db6d1f\" shape=Mrecord,label=\"data = PZ|next = %d | prev = -1\"]", element_now, list->next[element_now]);
    elementPrev = element_now;
    element_now = -list->next[element_now];

    for (int i = 1; element_now < list->size && i < list->size; i++)
    {
        fprintf(dump, "e%d [color = \"#18c627\" fillcolor=\"#1b321d\", fontcolor = \"#db6d1f\" shape=Mrecord,label=\"data = PZ|next = %d | prev = -1\"]\n", element_now, list->next[element_now]);
            //printf("svo");
           
        fprintf(dump, "e%d->e%d ;\n", elementPrev, element_now);
        elementPrev = element_now;
        element_now = -list->next[element_now];
        
    }
    fprintf(dump, "}}");
    
    fclose(dump);
    
    sprintf(bufferForComand, "cd dump%d/dio%d && dot -Tpng -Gdpi=300 text.txt -o z%d.png", list->timeCreated, list->numberList, numberPng);
   
    system(bufferForComand);
     //printf("by");
    sprintf(bufferForComand, "z%d.png", numberPng);
    addDumpToHtml(list, bufferForComand ,ErrorMasage);
}

static FILE* htmlInit(List *list)
{
    assert(list);
    static int numberFiles = 0;
    char bufName[100] = {};
    if (numberFiles == 0)
    {
        sprintf(bufName, "dump%d", list->timeCreated);
        
        if (_mkdir(bufName) == 0) {
            //assert(0);
        } 
    }
    
    list->numberList = numberFiles;
    sprintf(bufName, "dump%d/dio%d", list->timeCreated, list->numberList);
    printf("%s\n", bufName);
    if (_mkdir(bufName) == 0) {
        //assert(0);
    } 
    
   
    sprintf(bufName, "dump%d/dio%d/html%d.html", list->timeCreated, list->numberList, numberFiles);
    //printf("%s", bufName);
    FILE* htmlFile = fopen(bufName, "w");
    if (htmlFile == NULL)
    {
        assert(0);
    }
    numberFiles++;
    fprintf(htmlFile, "<!DOCTYPE html>\n <head>\n <title> listNumber%d </title> <style>"
        "h1 {"
        "color: #00fff9; font-family: \"Comic Sans MS\", cursive;}"


        "body {padding: 0px 40px; background-color: #0a0e17; }"
        "table { border-collapse: collapse; border-radius: 20px; box-shadow: 0 0 10px rgba(0,255,249,0.3);}"
        "th, td { border: 2px solid #00fff9; padding: 10px;}"
        "thead th { background: #2196F3;}"
        "tr th:first-child {background: rgba(176,38,255,0.1); color: #d53bff; text-align: right;}"
        "thead th, tr:first-child th { background: rgba(0,255,249,0.08); color: #1affe4;"
        "font-weight: bold;text-transform: uppercase;letter-spacing: 1px; font-size: 0.85em; text-shadow: 0 0 8px rgba(0, 255, 251, 0.3);}"
        //"tbody tr:nth-child(even) { background: #b026ff; }"
        "td.num { font-family: Consolas, monospace; text-align: right; color: #f9f002;}"
        "td.empty { color: #c7119a; font-style: italic; text-align: center; }"
        ".target-a, .target-b { position: relative; }"
        //".target { position: relative; }"
        ".target-a::after {"
        "content: \"\";"
        "position: absolute;"
        "left: 50%;"
        "transform: translateX(-50%);"
        "width: 0;"
        "height: 0;"
        "border-left: 7px solid transparent;"
        "border-right: 7px solid transparent;"
        "border-bottom: none;"
        "border-top: 9px solid #e53935;"
        "top: -12px;"
        "}"
        ".target-a::before {"
        "content: \"HEAD\";"
        "position: absolute;"
        "left: 50%;"
        "top: -38px;"                       /* выше стрелки (top: -14px − ~24px) */
        "transform: translateX(-50%);"
        "white-space: nowrap;"              /* чтобы не переносился */
        "color: #e53935;"
        "font-size: 12px;"
        "font-weight: bold;"
        "font-family: sans-serif;"
        "text-shadow: 0 0 6px rgba(229,57,53,0.6);"
        "z-index: 2;"
        "}"
         ".target-b::after {"
        "content: \"\";"
        "position: absolute;"
        "left: 50%;"
        "transform: translateX(-50%);"
        "width: 0;"
        "height: 0;"
        "border-left: 7px solid transparent;"
        "border-right: 7px solid transparent;"
        "border-bottom: none;"
        "border-top: 9px solid #0cbcb3;"
        "top: -12px;"
        "}"
        ".target-b::before {"
        "content: \"TAIL\";"
        "position: absolute;"
        "left: 50%;"
        "top: -38px;"                       /* выше стрелки (top: -14px − ~24px) */
        "transform: translateX(-50%);"
        "white-space: nowrap;"              /* чтобы не переносился */
        "color: #10d871;"
        "font-size: 12px;"
        "font-weight: bold;"
        "font-family: sans-serif;"
        "text-shadow: 0 0 6px rgba(56, 9, 165, 0.6);"
        "z-index: 2;"
        "}"
        "</style>"
    "</style></head>" ,list->numberList);
    return htmlFile;
}

static void addDumpToHtml(List *list, const char* namePng, const char* ErrorMessage)
{
    assert(list);
    assert(namePng);
    assert(ErrorMessage);
    //fprintf(list->dumpFile, "<p> suka</p><p> </p>\n");
    fprintf(list->dumpFile, "<head> <meta charset=\"UTF-8\"> <h1> %s </h1> </head>\n", ErrorMessage);
    
    fprintf(list->dumpFile, "<body> <p> suka</p><p> </p> \n<table border=\"1\">\n");
    

    fprintf(list->dumpFile, "<tr><td>index</td>");
    for (int i = 0; i < list->size; i++)
    {
        if (i == list->next[0])
        {
            fprintf(list->dumpFile, "<th class = \"target-a\">%d</th>", i);
        }
        else if (i == list->prev[0])
        {
            fprintf(list->dumpFile, "<th class = \"target-b\">%d</th>", i);
        }
        else
        {
            fprintf(list->dumpFile, "<th class = \"num\">%d</th>", i);
        }
    }
    fprintf(list->dumpFile, "</tr>\n");

    fprintf(list->dumpFile, "<tr><th>data</th>");
    for (int i = 0; i < list->size; i++)
        if (list->data[i] == PoizonNumber)
        {
            fprintf(list->dumpFile, "<td class = \"empty\">PZ</td>");
        }
        else
        {
            fprintf(list->dumpFile, "<td class = \"num\">%d</td>", list->data[i]);
        }
    fprintf(list->dumpFile, "</tr>\n");


    fprintf(list->dumpFile, "<tr><th>next</th>");
    for (int i = 0; i < list->size; i++)
        fprintf(list->dumpFile, "<td class = \"num\">%d</td>", list->next[i]);
    fprintf(list->dumpFile, "</tr>\n");

    fprintf(list->dumpFile, "<tr><th>prev</th>");
    for (int i = 0; i < list->size; i++)
        fprintf(list->dumpFile, "<td class = \"num\">%d</td>", list->prev[i]);
    fprintf(list->dumpFile, "</tr>\n");

    fprintf(list->dumpFile, "</table> <p> </p><p> </p>\n");
    fprintf(list->dumpFile, "<img src=\"%s\" alt=\"dump\" height=\"200\">\n</body>\n", namePng);
}

void EndWorkWithHtml(List *list)
{
    fprintf(list->dumpFile, "</html>");
    fclose(list->dumpFile);
    char buf[20] = {};
    sprintf(buf, "cd dump%d/dio%d && start html%d.html", list->timeCreated,list->numberList,list->numberList);
    system(buf);
}
#endif