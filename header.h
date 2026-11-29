#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Structure for stack and queue elements
typedef struct Element {
    char info[50];
    struct Element* next;
} Element;

// Stack structure
typedef struct stack {
    Element* top;
} stack;
//1. Define the Stack structure Usages_Restants and the Queue structure Achats_En_Attente.
//-->Queue structure
typedef struct queue {
    Element* head;
    Element* tail;
} queue;


//2. Define the ClientRecord structure, containing:
//--->Client Record structure
typedef struct clientRecord {
    char nom[20];
    int numero_compte;
    bool statut_abonnement;
    stack usages_Restants;
    queue achat_en_attente;
    struct clientRecord* next;
} clientRecord;


//3. Define the Linked List Node structure, containing:
//---->Linked List Node structure
typedef struct clientRNode {
    clientRecord client; //A ClientRecord,
    struct clientRNode* next;//A pointer to the next node.
} clientRNode;

// Stack functions
stack InitStack();
bool StackEmpty(stack x);
void Stack(stack* s, char* x);
void Unstack(stack* s, char* x);
int Summit(stack* s);

//----->Queue functions
queue InitQueue();
bool QueueEmpty(queue q);
void EnQueue(queue* q, char* x);
void DeQueue(queue* q, char* x);

//----->Client and List functions
clientRecord CreateClientRecord();
clientRNode* CreateNode(clientRecord c);
void AddClient(clientRNode** list, clientRecord c);
void ModifyClientInfo(clientRNode** list, int numero_cmp, char* newName, int newstatus);
clientRNode* SearchClient(clientRNode* list, char* name, int numerocompte);
bool CheckSubscription(clientRNode* list, int numero_cmp);
void DisplayList(clientRNode* list);
void SubscribeToPremium(clientRNode* list, char* name, int numaccount, int N, char services[][50]);
void UseService(clientRecord* c);
void DisplayHistory(queue* q);
void AskAndConsumeAgain(clientRecord* c);

#endif
