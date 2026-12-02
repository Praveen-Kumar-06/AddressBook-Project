#include <stdio.h>
#include "contact.h"

int main() {
    int choice;
    int flage=0;
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book
    //load contact in here need to implenment the function
    start:
    do {
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
    	printf("6. Save contacts\n");		
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                createContact(&addressBook);
                flage =1;
                break;
            case 2:
                searchContact(&addressBook);
                break;
            case 3:
                editContact(&addressBook);
                flage=1;
                break;
            case 4:
                deleteContact(&addressBook);
                flage=1;
                break;
            case 5:          
                listContacts(&addressBook);
                //listContacts(&addressBook, sortChoice);
                break;
            case 6:
               // printf("Saving and Exiting...\n");
                saveContactsToFile(&addressBook);
                flage=0;
                break;
	    case 7:
            if(flage>=1)
            {
                printf("You create or edit some contact must save the contact!\n");
                goto start;
            }
            break;
		//exit from function
        default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 7);
    
       return 0;
}
