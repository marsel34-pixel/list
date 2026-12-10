#include "list.h"
#include "time.h"
int main()
{
    //free элементы
    List list1 = {};
    
    List list2 = {};
    initialize(&list1, 20);
    initialize(&list2, 20);
    // FILE* html = htmlInit(&list1);
    int z = 0;
    // for (int i = 0; i < 10; i++)
    // {
    //     PushByIndex(&list1, i, i*i);
    // }
    // ListDump(&list1, html);

    // for (int i = 0; i < 5; i++)
    // {
    //     PopByIndex(&list1, (9-2*i));
    // }
    // ListDump(&list1, html);
    // for (int i = 0; i < 5; i++)
    // {
    //     PushByIndex(&list1, i*2, i*i);
    // }
    // ListDump(&list1, html);

    for (int i = 0; i < 10; i++)
    {
        //printf("a");
        z = pushByAdress(&list1, z, i*i);
    }
    int z2 = 0;
    for (int i = 0; i < 10; i++)
    {
        //printf("a");
        z2 = pushByAdress(&list2, z2, i*i);
    }
    //list1.next[6] = 3;
    //list1.prev[2] = 5;
    ListDump(&list1,"i like niggas");
    
    ListDump(&list2,"tu ueban");
    for (int i = 0; i < 4; i++)
    {
        //printf("a");
        z = popByAdress(&list1, z);
        z = getAnotherAdress(&list1, z, -1);
    }
    ListDump(&list1, "i like vadims");
    endWorkWithList(&list1);
    //verifier(&list1);
    //endWorkWithList(&list2);
    //EndWorkWithHtml(html, "vadim.html");
}