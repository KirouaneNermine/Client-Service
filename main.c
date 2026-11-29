#include "header.h"
//You must implement an interactive menu in the main function that allows the user to navigate
//through all available functionalities of the system.
int main() {
    clientRNode* clientList = NULL;
    int choice;
    int accountCounter = 0;

    printf("____________________________________\n");
    printf("   Subscriber managing system\n");
    printf("____________________________________\n");

    do {
        printf("\n____________main menu_____________\n");
        printf("1. Create new clients\n");
        printf("2. Display existing clients\n");
        printf("3. Modify client information\n");
        printf("4. Add premium services to a client\n");
        printf("5. Consume services\n");
        printf("6. Exit\n");
        printf("____________________________________\n");
        printf("Enter your choice (1 to 6): ");
        scanf("%d", &choice);
        while (getchar() != '\n'); // buffer problem

        switch(choice) {

            // 1. Client Creation
            //● Create new clients (initialize the database),
            case 1: {
                int numC;
                printf("\n________create client____________\n");
                // ● Ask the user to enter the number of clients he wants to insert and the clients' information.
                //● Add more than two clients to the linked list.
                printf("Enter number of clients to create: ");
                scanf("%d", &numC);
                while (getchar() != '\n');

                for(int i = 0; i < numC; i++) {
                    clientRecord newClient = CreateClientRecord();

                    printf("\nEnter name of client %d: ", i + 1);
                    char name[20];
                    // take the name
                    // safest way to read a string
                    fgets(name, 20, stdin);
                    name[strcspn(name, "\n")] = '\0';
                    strcpy(newClient.nom, name);
                    //● The account number must be generated automatically.
                    newClient.numero_compte = accountCounter++;
                    newClient.statut_abonnement = false;
                    // ● Initially, each client’s stack and queue are empty.
                    newClient.usages_Restants = InitStack();
                    newClient.achat_en_attente = InitQueue();

                    AddClient(&clientList, newClient);
                    printf("Client '%s' added \n with account number: %d\n",
                           newClient.nom, newClient.numero_compte);
                }
                break;
            }

            case 2: {
                //● Display existing clients,
                // 2. Display the list of created clients
                printf("\n_________display all client___________\n");
                DisplayList(clientList);
                break;
            }
            //● Modify client information,
            case 3: {
                printf("\n_________modify client information__________\n");
                int accountNum, newStatus;
                char newName[20];

                printf("Enter account number: ");
                scanf("%d", &accountNum);
                while (getchar() != '\n');

                printf("Enter new name: ");
                fgets(newName, 20, stdin);
                newName[strcspn(newName, "\n")] = '\0';

                printf("Enter new subscription status (1 = active, 0 = inactive): ");
                scanf("%d", &newStatus);
                while (getchar() != '\n');

                ModifyClientInfo(&clientList, accountNum, newName, newStatus);
                break;
            }
            //● Add premium services (push usage rights into the client’s stack),
            case 4: {
                printf("\n__________add premium services_____________\n");
                char name[20];
                int accountNum, N;

                printf("Enter client account number: ");
                scanf("%d", &accountNum);
                while (getchar() != '\n');

                printf("Enter client name: ");
                fgets(name, 20, stdin);
                name[strcspn(name, "\n")] = '\0';

                printf("How many premium services you want to add? ");
                scanf("%d", &N);
                while (getchar() != '\n');

                char services[N][50];
                for(int i = 0; i < N; i++) {
                    printf("Enter service %d: ", i + 1);
                    fgets(services[i], 50, stdin);
                    services[i][strcspn(services[i], "\n")] = '\0';
                }

                SubscribeToPremium(clientList, name, accountNum, N, services);
                break;
            }
            //● Consume services (pop from the stack and enqueue into a queue).
            case 5: {
                printf("\n__________consume service____________\n");
                char name[20];
                int accountNum;

                printf("Enter client account number: ");
                scanf("%d", &accountNum);
                //clear the input buffer
                while (getchar() != '\n');

                printf("Enter client name: ");
                fgets(name, 20, stdin);
                name[strcspn(name, "\n")] = '\0';

                clientRNode* found = SearchClient(clientList, name, accountNum);
                if(found != NULL) {
                    if (!CheckSubscription(clientList, accountNum)) {
                        printf("Client does not have active subscription.\n");
                    } else if (StackEmpty(found->client.usages_Restants)) {
                        printf("nt a single available services.\n");
                    } else {
                        AskAndConsumeAgain(&found->client);
                    }
                } else {
                    printf("Client is not found /\n");
                }
                break;
            }

            case 6: {
                printf("\nExiting program.\n");
                break;
            }

            default: {
                printf("\nInvalid choice! Enter 1 to 6.\n");
                break;
            }
        }
    } while(choice != 6);

    return 0;
}
