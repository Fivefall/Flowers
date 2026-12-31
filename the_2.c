#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct N {
    char Name[50];
    int HP;
    int Juice;
    int Damage;
    struct N*next;
}Node;

typedef struct {
    int num;
    Node*next;
}Linkedlist;

void print(Linkedlist*head)
{
    Node*p = head->next;
    while(p != NULL)
    {
        printf("%s HP:%d Juice:%d Damage:%d\n", p->Name, p->HP, p->Juice, p->Damage);
        p = p->next;
    }
}

void AddNew(Linkedlist*head, Node*newNode)
{
    newNode->next = head->next;
    head->next = newNode;
    head->num++;
}

void Remove(Linkedlist*head, Node*deNode)
{
    if(head == NULL || deNode == NULL)
        return;

    Node*p = head->next;
    if(p == deNode)
    {
        head->next = p->next;
        free(p);
        head->num--;
        return;
    }
    while(p->next != NULL && p->next != deNode)
        p = p->next;
    if(p->next == deNode)
    {
        Node*temp = p->next->next;
        free(p->next);
        p->next = temp;
        head->num--;
    }

}

Node*SortByDamage(Node*first)  //呃啊
{
    if(first == NULL || first->next == NULL)
        return first;

    Node*minNode = first;
    Node*minPre = NULL;
    Node*p = first;
    while(p->next != NULL)
    {
        if(p->next->Damage < minNode->Damage)
        {
            minNode = p->next;
            minPre = p;
        }
        p = p->next;
    }
    if(minPre != NULL)
    {
        minPre->next = minNode->next;
        minNode->next = first;
        first = minNode;
    }
    first->next = SortByDamage(first->next);
    return first;
}

void Destroy(Linkedlist*head)
{
    Node*p = head->next;
    while(p != NULL)
    {
        Node*q = p->next;
        free(p);
        p = q;
    }
    free(head);
}



int main ()
{
    srand((unsigned int)time(NULL)); //设随机种子，确保结果随机

    Linkedlist*head = (Linkedlist*)malloc(sizeof(Linkedlist));
    head->next = NULL;
    head->num = 0;
    
    for(int i = 0; i<5; i++ )
    {
        Node*p = (Node*)malloc(sizeof(Node));
        p->HP = 1+rand()%500;
        p->Juice = 1+rand()%500;
        p->Damage = 1+rand()%200;
        int j = 1+rand()%10;
        for(int k=0; j>k; k++)
        {
            p->Name[k] = 'A'+rand()%26;
        }
        p->Name[j] = '\0';
        AddNew(head, p);
    }

    print(head);
    printf("\n*************************\n");

    char DeName[50];
    printf("\nInput the name of the enemy you want to remove:");
    scanf("%49s",DeName);

    Node*ToRemove = head->next;
    while(ToRemove != NULL && strcmp(ToRemove->Name, DeName) !=0)
        ToRemove = ToRemove->next;
    if(ToRemove == NULL)
        printf("NO FOUND !!!\n");
    else
    {
        printf("The enemy to remove:%s, HP%d, Juice%d, Damage%d\n",
            ToRemove->Name, ToRemove->HP, ToRemove->Juice, ToRemove->Damage);
        Remove(head, ToRemove);
    }

    printf("Have removed it from the list:\n");
    print(head);
    printf("\n**************************\n");


    Node*NewNode = (Node*)malloc(sizeof(Node));
    printf("\nInput the name of the enemy you want to add:");
    scanf("%49s",NewNode->Name);
    printf("Input the HP, Juice, Damage:");
    scanf("%d%d%d", &NewNode->HP, &NewNode->Juice, &NewNode->Damage);
    AddNew(head, NewNode);
    printf("Have added it to the list:\n");
    print(head);
    printf("\n**************************\n");

    printf("\nSort the list by Dmage:\n");
    head->next = SortByDamage(head->next);
    print(head);

    Destroy(head);
    return 0;
}
