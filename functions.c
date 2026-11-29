#include "header.h"

//4. Implement the basic functions for stacks and queues, such as:
//InitStack, StackEmpty, Push, Pop
// i used Stack and UnStack instead of Push and ¨Pop
stack InitStack() {
    stack s;
    s.top = NULL;
    return s;
}

void Stack(stack* s, char* x) {
    Element* newNode = (Element*)malloc(sizeof(Element));
    strcpy(newNode->info, x);
    newNode->next = s->top;
    s->top = newNode;
}

void Unstack(stack* s, char* x) {
    if (s->top == NULL) {
        printf("EmptyStack\n");
        return;
    }
    Element* temp = s->top;
    s->top = s->top->next;
    strcpy(x, temp->info);
    free(temp);
}

bool StackEmpty(stack x) {
    return x.top == NULL;
}

int Summit(stack* s) {
    if (s->top == NULL) {
        printf("Empty Stack\n");
        return -1;
    }
    return 0;
}
//InitQueue, QueueEmpty, EnQueue, UnQueue
// i used DeQueue instead of UnQueue
// queuepart
queue InitQueue() {
    queue q;
    q.head = NULL;
    q.tail = NULL;
    return q;
}

bool QueueEmpty(queue q) {
    return q.head == NULL;
}

void EnQueue(queue* q, char* x) {
    Element* newNode = (Element*)malloc(sizeof(Element));
    strcpy(newNode->info, x);
    newNode->next = NULL;

    if (q->head == NULL) {
        q->head = q->tail = newNode;
    } else {
        q->tail->next = newNode;
        q->tail = newNode;
    }
}

void DeQueue(queue* q, char* x) {
    if (q->head == NULL) {
        printf("Empty Queue\n");
        return;
    }
    Element* temp = q->head;
    strcpy(x, temp->info);
    q->head = q->head->next;

    if (q->head == NULL)
        q->tail = NULL;
    free(temp);
}


// 5. Implement the following functions:
//● CreateClientRecord(InitialInfo): Creates a new client with default values (empty stack, empty
//queue).
clientRecord CreateClientRecord() {
    clientRecord c;
    c.numero_compte = 0; // account number
    strcpy(c.nom, ""); // name
    c.statut_abonnement = 0;
    c.usages_Restants = InitStack();
    c.achat_en_attente = InitQueue();
    c.next = NULL;
    return c;
}
//● CreateNode(ClientRecord): Creates a new linked list node.
clientRNode* CreateNode(clientRecord c) {
    clientRNode* NewNode = (clientRNode*)malloc(sizeof(clientRNode));
    NewNode->client = c;
    NewNode->next = NULL;
    return NewNode;
}

//● AddClient(List, ClientRecord): Adds a new client to the linked list.
void AddClient(clientRNode** list, clientRecord c) {
    clientRNode* NEW = CreateNode(c);
    NEW->next = *list;
    *list = NEW;
}

//● ModifyClientInfo(List, AccountNumber, NewInfo): Modifies a client’s information. (0.25
void ModifyClientInfo(clientRNode** list, int numero_cmp, char* newName, int newstatus) {
    clientRNode* temp = *list;
    while (temp != NULL) {
        if (temp->client.numero_compte == numero_cmp) {
            if (newName != NULL)
                strcpy(temp->client.nom, newName);

            if (newstatus >= 0)
                temp->client.statut_abonnement = newstatus;

            printf("Client information updated\n");
            return;
        }
        temp = temp->next;
    }
    printf("Client not found\n");
}

//● SearchClient(List, Key): Searches for a client by name or account number and returns its
//information (or a pointer to the node).
clientRNode* SearchClient(clientRNode* list, char* name, int numerocompte) {
    clientRNode* temp = list;

    while (temp != NULL) {
        if ((strcmp(temp->client.nom, name) == 0) ||
            (temp->client.numero_compte == numerocompte)) {
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}


//● CheckSubscription(List, AccountNumber): Verifies whether a client exists and has an active
//subscription.
bool CheckSubscription(clientRNode* list, int numero_cmp) {
    clientRNode* temp = list;

    while (temp != NULL) {
        if (temp->client.numero_compte == numero_cmp) {
            return temp->client.statut_abonnement;
        }
        temp = temp->next;
    }
    return false;
}

//2. Display the list of created clients
//here i did make a display list function
void DisplayList(clientRNode* list) {
    clientRNode* temp = list;
    // i used temp so i wont lose information
    if (temp == NULL) {
        printf("No clients in the database.\n");
        return;
    }

    printf("\nClient List\n");
    while (temp != NULL) {
        printf("name:%s\n", temp->client.nom);
        printf("account Number %d\n", temp->client.numero_compte);
        printf("Subs status:%s\n",
               temp->client.statut_abonnement ? "Active" : "Inactive");
        printf("_______\n");
        temp = temp->next;
    }
}


//2. We want to subscribe a client to a premium service offering N limited usages. Initialize the client’s
//stack by pushing N usage rights.
// here is the function that let the user subscribe to premium service
// by taking account number and name of the one that hold the account
void SubscribeToPremium(clientRNode* list, char* name, int numaccount, int N, char services[][50]) {
    
    clientRNode* found = SearchClient(list, name, numaccount);
    
    if (found != NULL) {
        found->client.statut_abonnement = 1;

        for (int i = N-1; i >= 0; i--) {
            Stack(&found->client.usages_Restants, services[i]);
        }
        printf("%d premium services added to client %s (Account: %d)\n",
               N, name, numaccount);
    } else {
        printf("Client not found. Please check the information.\n");
    }
}

//3. For the case when a client wants to access a service, implement the function UseService(Client),
void UseService(clientRecord* c) {
    char service[50];
    // ● Check if the stack is not empty,
    if (StackEmpty(c->usages_Restants)) {
        printf("the client is not allowed to use this service .\n");
    } else {
        //○ Pop one usage right,
        Unstack(&c->usages_Restants, service);
        //● Each time a usage right is consumed (popped from the stack), enqueue it into the queue. from qst4
        EnQueue(&c->achat_en_attente, service);
        printf("Welcome back!\n");
        printf("The client is allowed to use the service: %s\n", service);
    }
}

// 4. Interaction Between Stack and Queue:
//○ Dequeue all elements from the queue one by one,
//this function will dequeue as meant to be
void DisplayHistory(queue* q) {
    char service[50];

    if (QueueEmpty(*q)) {
        printf("No history available.\n");
        return;
    }

    printf("\nHISTORY OF USED SERVICES\n");
    // ○ Display them in the order they were processed.
    while (!QueueEmpty(*q)) {
        DeQueue(q, service);
        printf("- %s\n", service);
    }
}

void AskAndConsumeAgain(clientRecord* c) {
    int choice = 1;

    while (choice == 1 && !StackEmpty(c->usages_Restants)) {
        UseService(c);

        if (!StackEmpty(c->usages_Restants)) {
            printf("\nDo you want to consume another usage?\n");
            printf("(1 = yes, 0 = no): ");
            scanf("%d", &choice);
            while (getchar() != '\n');
        } else {
            break;
        }
    }
    //● This process continues until the stack becomes empty or the user decides to stop.
    if (StackEmpty(c->usages_Restants)) {
        printf("\nNo more usages left. Subscribe again for more services.\n");
    }
    //○ Dequeue all elements from the queue one by one,
    DisplayHistory(&c->achat_en_attente);
}
