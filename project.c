#include<stdio.h>
#include<time.h>
#include<stdlib.h>
#include<string.h>

struct node{
    char name[20];
    int day, month, year;
    char category[20];
    struct node *next;
};

struct qnode{
    char name[20];
    int day, month, year;
    struct qnode *next;
};

struct snode{
    char name[20];
    int day, month, year;
    char category[20];
    struct snode *next;
};

struct node *start = NULL;

struct qnode *qfront = NULL, *qrear = NULL;

struct snode *top = NULL;

struct node* add_item(struct node*);
struct node* delete_item(struct node*);
void display_item(struct node*);
void expiry_item();
struct node* undo(struct node*);
void search(struct node*);
void sorted_queue(struct node*);
void push_stack(struct node*);
struct snode* pop_stack();
int days_left(int , int , int );

int main(){
    int opt = 0;

    while(opt != 7){
        printf("\n1.Add\n2.Delete\n3.Display\n4.Expiry\n5.Undo\n6.Search\n7.Exit\n");
        scanf("%d",&opt);

        switch(opt){
            case 1: 
            start = add_item(start);
            break;
            case 2: 
            start = delete_item(start);
            break;
            case 3: 
            display_item(start);
            break;
            case 4: 
            expiry_item();
            break;
            case 5: 
            start = undo(start);
            break;
            case 6: 
            search(start);
            break;
        }
    }
}
//Adding items 
struct node* add_item(struct node *start){
    struct node *newptr = malloc(sizeof(struct node));

    printf("Enter name: ");
    scanf("%s", newptr->name);

    printf("Enter expiry: ");
    scanf("%d %d %d",&newptr->day,&newptr->month,&newptr->year);

    printf("Enter category: ");
    scanf("%s", newptr->category);

    newptr->next = NULL;

    if(start == NULL) start = newptr;
    else{
        struct node *temp = start;
        while(temp->next) temp = temp->next;
        temp->next = newptr;
    }

    sorted_queue(newptr);

    return start;
}
//Sorting Queue 
void sorted_queue(struct node *ptr){
    struct qnode *newq = malloc(sizeof(struct qnode));
    struct qnode *temp;

    strcpy(newq->name, ptr->name);
    newq->day = ptr->day;
    newq->month = ptr->month;
    newq->year = ptr->year;
    newq->next = NULL;

    if(qfront == NULL){
        qfront = qrear = newq;
        return;
    }

    if(newq->year < qfront->year ||
      (newq->year == qfront->year && newq->month < qfront->month) ||
      (newq->year == qfront->year && newq->month == qfront->month && newq->day < qfront->day)){
        newq->next = qfront;
        qfront = newq;
        return;
    }

    temp = qfront;

    while(temp->next &&
        (temp->next->year < newq->year ||
        (temp->next->year == newq->year && temp->next->month < newq->month) ||
        (temp->next->year == newq->year && temp->next->month == newq->month && temp->next->day < newq->day))){
        temp = temp->next;
    }

    newq->next = temp->next;
    temp->next = newq;

    if(newq->next == NULL)
        qrear = newq;
}
//Deleting the items 

struct node* delete_item(struct node *start){
    struct node *temp = start, *prev = NULL;
    char del[20];

    printf("Enter name to delete: ");
    scanf("%s", del);

    while(temp){
        if(strcmp(temp->name, del) == 0){

            push_stack(temp);

            if(prev == NULL) start = temp->next;
            else prev->next = temp->next;

            printf("Deleted\n");
            return start;
        }

        prev = temp;
        temp = temp->next;
    }

    printf("Not found\n");
    return start;
}
//undo push 
void push_stack(struct node *ptr){
    struct snode *newst = malloc(sizeof(struct snode));

    strcpy(newst->name, ptr->name);
    newst->day = ptr->day;
    newst->month = ptr->month;
    newst->year = ptr->year;
    strcpy(newst->category, ptr->category);

    newst->next = top;
    top = newst;
}
//und0 pop
struct snode* pop_stack(){
    if(top == NULL) return NULL;

    struct snode *temp = top;
    top = top->next;
    return temp;
}
//Undo
struct node* undo(struct node *start){
    struct snode *temp = pop_stack();

    if(temp == NULL){
        printf("Nothing to undo\n");
        return start;
    }

    struct node *newptr = malloc(sizeof(struct node));

    strcpy(newptr->name, temp->name);
    newptr->day = temp->day;
    newptr->month = temp->month;
    newptr->year = temp->year;
    strcpy(newptr->category, temp->category);

    newptr->next = start;
    start = newptr;

    printf("Undo done\n");
    return start;
}
//Display the items 
void display_item(struct node *start){
    struct node *temp = start;

    while(temp){
        int dleft = days_left(temp->day, temp->month, temp->year);
        if(dleft <= 0)
    printf("%s (%d/%d/%d) [%s] -> Expired\n",
    temp->name, temp->day, temp->month, temp->year, temp->category);
else
    printf("%s (%d/%d/%d) [%s] -> %d days left\n",
    temp->name, temp->day, temp->month, temp->year, temp->category, dleft);
        temp = temp->next;
    }
}
//Display with number of days 
void expiry_item(){
    struct qnode *temp = qfront;

    while(temp){
        int dleft = days_left(temp->day, temp->month, temp->year);
        if(dleft <= 0)
    printf("%s (%d/%d/%d) -> Expired\n",
    temp->name, temp->day, temp->month, temp->year);
else
    printf("%s (%d/%d/%d) -> %d days left\n",
    temp->name, temp->day, temp->month, temp->year, dleft);
        temp = temp->next;
    }
}
//Searching
void search(struct node *start){
    char key[20];
    struct node *temp = start;

    printf("Enter search item: ");
    scanf("%s", key);

    while(temp){
        if(strcmp(temp->name, key) == 0){
            int dleft = days_left(temp->day, temp->month, temp->year);
            printf("Found\n");
            printf("%s (%d/%d/%d) -> %d days left\n",
            temp->name, temp->day, temp->month, temp->year, dleft);
            return;
        }
        temp = temp->next;
    }

    printf("Not found\n");
}
//days left calculation
int days_left(int d, int m, int y)
{
    time_t t;
    struct tm *current;

    time(&t);
    current = localtime(&t);

    int c_day = current->tm_mday;
    int c_month = current->tm_mon + 1;
    int c_year = current->tm_year + 1900;

    int total_current = c_year*365 + c_month*30 + c_day;
    int total_expiry = y*365 + m*30 + d;

    return total_expiry - total_current;
}