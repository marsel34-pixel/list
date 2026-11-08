#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

const int PoizonNumber = 0xBEDE1488;

#define WorkedVerifier
struct List
{
    int *data;
    int *next;
    int *prev;

    int startEmpty;
    int size;
    int realSize;
    #ifdef WorkedVerifier
    FILE* dumpFile;
    int numberList;
    int timeCreated;
    #endif
};

void initialize(List *list, int startSize);
void ListDump(List *list, const char* codeError);
void PopByIndex(List *list, int indexEl);
int PushByIndex(List *list, int indexEl, int element);
void endWorkWithList(List *list);
int pushByAdress(List *list, int adress, int data);
int popByAdress(List *list, int adress);
int getAnotherAdress(List *list, int adress, int move);

#ifdef WorkedVerifier
int verifier(List* list);


FILE* htmlInit(List *list);
void addDumpToHtml(List *list, const char* namePng, const char* ErrorMessage);
void EndWorkWithHtml(List *list);
#endif