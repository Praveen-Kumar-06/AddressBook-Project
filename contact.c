#include <stdio.h>
#include<unistd.h>
#include <stdlib.h>
#include <string.h>
#include<ctype.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
void load()
{
     for(int i=0;i<=100;i++)
    {
        printf("Loading-------%d%%\r",i);
        fflush(stdout);
        usleep(20000);
        printf("                  \r");
    }
}

int validateName(char name[])
    {      
        // Check name
        int valid = 1;
        for(int i = 0; name[i] != '\0'; i++)
        {
            if(!isalpha(name[i]) && name[i] != ' ')
            {
                valid = 0;
                break;
            }
        }

        if(valid)
           return 1;
         else
            return 0;      
    }
int validatePhone(char phone[])
{
    int valid = 1, count = 0;
        for(int i = 0; phone[i] != '\0'; i++)
    {
        count++;

        if(phone[i] == '+' && i == 0)
            continue;

        if(phone[i] < '0' || phone[i] > '9')
        {
            valid = 0;
            break;
        }
    }


    //10 digit Indian number
    if(count == 10)
    {
        if(phone[0] < '6' || phone[0] > '9')
            valid = 0;
    }

    //+91 followed by 10 digit Indian number
    else if(count == 13)
    {
        if(phone[0] != '+' || phone[1] != '9' || phone[2] != '1')
            valid = 0;

        if(phone[3] < '6' || phone[3] > '9')
            valid = 0;
    }

    else
    {
        valid = 0;
    }

    if(valid)
      return 1;
    else
      return 0;
}
int validateEmail(char email[])
{  
        int valid = 1;
        for(int i=0;email[i]!='\0';i++)
        {
            if(email[i]>='A' && email[i]<='Z')
            email[i] = email[i]+32;

            if(!(email[i]>='a' && email[i]<='z') && email[i]!='@' && email[i]!='.')
            valid=0;
        }
        if(valid)
        return 1;
        else
        return 0;
}
int phoneExists(AddressBook *addressBook,char phone[],int index)
{
    // Check duplicate number
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if(i==index)
        continue;

        if(strcmp(phone, addressBook->contacts[i].phone) == 0)
        {
            return 1;
        }
    }
    return 0;
}
int emailExists(AddressBook *addressBook,char email[],int index)
{
     // Check duplicate mail
        for(int i=0;i<addressBook->contactCount;i++)
        {
            if(i == index)
                continue;

            if(strcmp(email, addressBook->contacts[i].email) == 0)
                return 1;
        }
        return 0;
}

void printcontact(AddressBook *addressBook)
{
    int in = addressBook->contactCount;
    printf("\nTotal Contacts: %d\n", addressBook->contactCount);
    printf("---------------------------------------------------------------\n");
    printf("%-20s %-15s %-30s\n", "Name", "Phone", "Email");
    printf("---------------------------------------------------------------\n");
    for(int i=0;i<in;i++)
        printf("%-20s %-15s %-30s\n",
            addressBook->contacts[i].name,
            addressBook->contacts[i].phone,
            addressBook->contacts[i].email);
    
    printf("---------------------------------------------------------------\n");
}

void listContacts(AddressBook *addressBook) 
{
    int op;
    int index = addressBook->contactCount;      //count of contact 
    printf("1. Sort by name \n");
    printf("2. Sort by phone number \n");
    printf("3. Sort by e-mail\n");
    printf("Enter the option (like 1 , 2 , 3):");
    scanf("%d",&op);
    switch(op)
    {
        case 1 :
            load();
            for(int j=0;j<index-1;j++)
            {
                for(int i=0;i<index-j-1;i++)
                {
                    if(strcasecmp(addressBook->contacts[i].name ,addressBook->contacts[i+1].name )>0)
                    {
                        Contact temp ; //char tepm[50];
                        temp = addressBook->contacts[i];
                        addressBook->contacts[i]= addressBook->contacts[i+1];
                        addressBook->contacts[i+1] = temp;
                    }
                }
            }
            printcontact( addressBook);
            break;


        case 2:
            load();
            for(int j=0;j<index-1;j++)
                {
                    for(int i=0;i<index-j-1;i++)
                    {
                        if(strcasecmp(addressBook->contacts[i].phone ,addressBook->contacts[i+1].phone )>0)
                        {
                            Contact temp ;
                            temp = addressBook->contacts[i];
                            addressBook->contacts[i]= addressBook->contacts[i+1];
                            addressBook->contacts[i+1] = temp;
                        }
                    }
                }
                printcontact( addressBook);

            break;

        case 3:
                load();
            for(int j=0;j<index-1;j++)
            {
                for(int i=0;i<index-j-1;i++)
                {
                    if(strcasecmp(addressBook->contacts[i].email ,addressBook->contacts[i+1].email )>0)
                    {
                        Contact temp ;
                        temp = addressBook->contacts[i];
                        addressBook->contacts[i]= addressBook->contacts[i+1];
                        addressBook->contacts[i+1] = temp;
                    }
                }
            }
            printcontact( addressBook);
            break;

        default :
            printf("You enter the worng number !\n");
                    
    }
    
    
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    //populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    load();
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
    char name[50],phone[20],email[50];
    int flage=0;
    int index =addressBook->contactCount;
    if(index < MAX_CONTACTS)
    {
        flage=1;
        name1:
        printf("Enter the name :");
        scanf(" %[^\n]",name);
        int res=validateName(name);
        if(res)
        {
            strcpy( addressBook->contacts[index].name , name);
        }
        else
        {
            printf("Enter name invalid Try again!\n");
            goto name1;
        }

        phone1:
        printf("Enter the phone :");
        scanf(" %[^\n]",phone);
        int rst1=validatePhone(phone);
        if(rst1)
            strcpy(addressBook->contacts[index].phone,phone);
        else
        {
            printf("Invalid phone number. Try again.\n");
            goto phone1;
        }
           
        
        email1:
        printf("Enter the e-mail :");
        scanf(" %[^\n]",email);
        int rst2=validateEmail(email);
        if(rst2)
            strcpy(addressBook->contacts[index].email,email);
        else
        {
            printf("Invalid email. Try again.\n");
            goto email1;
        }
        load();  
        addressBook->contactCount++;
        printcontact(addressBook);
    }
    else
        printf("You reachs the Maximum contact !\n");
    
    
    
    
	/* Define the logic to create a Contacts */
    
}

void searchContact(AddressBook *addressBook) 
{
    int op;
    char str[50];
    int falg=0;
    int index = addressBook->contactCount;    
    printf("1. Search by name \n");
    printf("2. Search by phone number \n");
    printf("3. Search by e-mail\n");
    printf("Enter the option (like 1 , 2 , 3):");
    scanf("%d",&op);

    switch(op)
    {
        case 1:
            load();
            printf("Enter the name :");
            scanf(" %[^\n]",str);
            load();
            
            for(int i=0;i<index;i++)
            {
                if(strncasecmp(addressBook->contacts[i].name ,str,strlen(str))==0)
                {
                    printf("Name : %s \nPhone : %s \ne-mail : %s \n",
                       addressBook->contacts[i].name, addressBook->contacts[i].phone,
                    addressBook->contacts[i].email );
                    falg=1;
                }
            }
            if(falg==0)
                printf("Name is not found\n");
            break;
        case 2:
            load();
            printf("Enter the phone :");
            scanf(" %[^\n]",str);
            load();
            for(int i=0;i<index;i++)
            {
                if(strncasecmp(addressBook->contacts[i].phone ,str,strlen(str))==0)
                {
                    printf("Name : %s \nPhone : %s \ne-mail : %s \n",
                       addressBook->contacts[i].name, addressBook->contacts[i].phone,
                    addressBook->contacts[i].email );
                    falg=1;
                }
            }
            if(falg==0)
                printf("Name is not found\n");
            break;
        case 3:
            load();
            printf("Enter the e-mail :");
            scanf(" %[^\n]",str);
            load();
            for(int i=0;i<index;i++)
            {
                if(strncasecmp(addressBook->contacts[i].email ,str,strlen(str))==0)
                {
                    printf("Name : %s \nPhone : %s \ne-mail : %s \n",
                       addressBook->contacts[i].name, addressBook->contacts[i].phone,
                    addressBook->contacts[i].email );
                    falg=1;
                }
            }
            if(falg==0)
                printf("E-mail is not found\n");
            break;

        default :
            printf("You enter the worng option !\n");
    }
   
}

void editContact(AddressBook *addressBook)
{
    int op;
    char str[50];
    int index = addressBook->contactCount;    
    printf("1. Found a contact by name \n");
    printf("2. Found a contact by phone number \n");
    printf("3. Found a contact by e-mail\n");
    printf("Enter the option (like 1 , 2 , 3):");
    scanf("%d",&op);
    int flag=0;
    int a=0;

    switch(op)
    {
        case 1:
            load();
            name2:
            printf("Enter the name:");
            scanf(" %[^\n]",str);
            int res=validateName(str);
            if(res)
            {
                for(int i=0;i<index;i++)
                {
                    if(strstr(addressBook->contacts[i].name , str) != NULL)
                    {
                    flag=1;
                    a=i;
                    break;
                    }
                }
                if(flag==1)
                {
                    printf("1. Edit the name\n");
                    printf("2. Edit the phone\n");
                    printf("3. Edit the e-mail\n");
                    int op1;
                    printf("Enter the option :");
                    scanf("%d",&op1);
                    char str1[50];
                    switch(op1)
                    {
                        
                        case 1:
                            load();
                            printf("Enter the name for edit:");
                            scanf(" %[^\n]",str1);
                            strcpy(addressBook->contacts[a].name,str1);
                            break;

                        case 2:
                            load();
                            printf("Enter the phone no. for edit:");
                            scanf(" %[^\n]",str1);
                            strcpy(addressBook->contacts[a].phone,str1);
                            break;

                        case 3:
                            load();
                            printf("Enter the e-mail for edit:");
                            scanf(" %[^\n]",str1);
                            strcpy(addressBook->contacts[a].email,str1);
                            break;
                    }
                    printcontact( addressBook);
                }
                else
                {
                    printf("Entered name is not found\n");
                    printf("You can create the contact !\n");
                }
                    
            }
            else
            {
                printf("Entered name is invalide Try again!\n");
                goto name2;
            }

            
            break;
            
        case 2:
            load();
            phone2:
            printf("Enter the phone:");
            scanf(" %[^\n]",str);
            res=validatePhone(str);
            if(res)
            {
                    for(int i=0;i<index;i++)
                {
                    if(strstr(addressBook->contacts[i].phone , str) != NULL)
                    {
                    flag=1;
                    a=i;
                    break;
                    }
                    
                }
                if(flag==1)
                {
                    printf("1. Edit the name\n");
                    printf("2. Edit the phone\n");
                    printf("3. Edit the e-mail\n");
                    int op1;
                    printf("Enter the option :");
                    scanf("%d",&op1);
                    char str1[50];
                    switch(op1)
                    {
                        
                        case 1:
                            load();
                            printf("Enter the name for edit:");
                            scanf(" %[^\n]",str1);
                            strcpy(addressBook->contacts[a].name,str1);
                            break;

                        case 2:
                            load();
                            printf("Enter the phone no. for edit:");
                            scanf(" %[^\n]",str1);
                            strcpy(addressBook->contacts[a].phone,str1);
                            break;

                        case 3:
                            load();
                            printf("Enter the e-mail for edit:");
                            scanf(" %[^\n]",str1);
                            strcpy(addressBook->contacts[a].email,str1);
                            break;
                    }
                    printcontact( addressBook);
                }
                else
                {
                    printf("Entered phone number is not found\n");
                    printf("You can create the contact !\n");
                }
            }
            else
            {
                printf("Entered name is invalide Try again!\n");
                goto phone2;
            }
            
            
            break;

        case 3:
            load();
            email2:
            printf("Enter the e-mail:");
            scanf(" %[^\n]",str);
            res=validateEmail(str);
            if(res)
            {
                    for(int i=0;i<index;i++)
                {
                    if(strstr(addressBook->contacts[i].email , str) != NULL)
                    {
                    flag=1;
                    a=i;
                    break;
                    }
                }
                if(flag==1)
                {
                    printf("1. Edit the name\n");
                    printf("2. Edit the phone\n");
                    printf("3. Edit the e-mail\n");
                    int op1;
                    printf("Enter the option :");
                    scanf("%d",&op1);
                    char str1[50];
                    switch(op1)
                    {
                        
                        case 1:
                            load();
                            printf("Enter the name for edit:");
                            scanf(" %[^\n]",str1);
                            strcpy(addressBook->contacts[a].name,str1);
                            break;

                        case 2:
                            load();
                            printf("Enter the phone no. for edit:");
                            scanf(" %[^\n]",str1);
                            strcpy(addressBook->contacts[a].phone,str1);
                            break;

                        case 3:
                            load();
                            printf("Enter the e-mail for edit:");
                            scanf(" %[^\n]",str1);
                            strcpy(addressBook->contacts[a].email,str1);
                            break;
                    }
                    printcontact( addressBook);
                }
                else
                {
                    printf("Entered e-mail is not found\n");
                    printf("You can create the contact !\n");
                }
            }
            else
            {
                printf("Entered name is invalide Try again!\n");
                goto email2;
            }
            
            break;
            
        default :
            printf("You enter the worng option !\n");

    }
	/* Define the logic for Editcontact */
    
}

void deleteContact(AddressBook *addressBook)
{
    int op;
    int flag=0;
    char str[50];
    int index = addressBook->contactCount;    
    printf("1. Delete by name \n");
    printf("2. Delete by phone number \n");
    printf("3. Delete by e-mail\n");
    printf("Enter the option (like 1 , 2 , 3):");
    scanf("%d",&op);

    switch(op)
    {
        case 1:
            load();
            printf("Enter the name :");
            scanf(" %[^\n]",str);
            
            for(int i=0;i<index;i++)
            {
                if(strcasecmp(addressBook->contacts[i].name ,str)==0)
                {
                    flag=1;
                    char confirm;

                    printf("Are you sure you want to delete this contact? (y/n): ");
                    scanf(" %c", &confirm);

                    if (confirm != 'y' && confirm != 'Y')
                    {
                        printf("Delete cancelled.\n");
                        return;
                    }
                    for(int j=i;j<index-1;j++)
                    {
                        Contact temp;
                        temp = addressBook->contacts[j];
                        addressBook->contacts[j]= addressBook->contacts[j+1];
                        addressBook->contacts[j+1] = temp;
                    }
                    addressBook->contactCount--;
                    printf("Contact deleted successfully.\n");
                    return;
                }
            }
            if (flag==0)
            {
                printf("Contact not found.\n");
                return;
            }
            
            printcontact( addressBook);
            break;

        case 2:
            load();
            printf("Enter the name :");
            scanf(" %[^\n]",str);
            //int flag=0;
            for(int i=0;i<index;i++)
            {
                if(strcasecmp(addressBook->contacts[i].phone ,str)==0)
                {
                    flag=1;
                    char confirm;

                    printf("Are you sure you want to delete this contact? (y/n): ");
                    scanf(" %c", &confirm);

                    if (confirm != 'y' && confirm != 'Y')
                    {
                        printf("Delete cancelled.\n");
                        return;
                    }
                    for(int j=i;j<index-1;j++)
                    {
                        Contact temp;
                        temp = addressBook->contacts[j];
                        addressBook->contacts[j]= addressBook->contacts[j+1];
                        addressBook->contacts[j+1] = temp;
                    }
                    addressBook->contactCount--;
                    printf("Contact deleted successfully.\n");
                    return;
                }

            }
            if (flag==0)
            {
                printf("Contact not found.\n");
                return;
            }
            printcontact( addressBook);
            break;

        case 3:
            load();
            printf("Enter the name :");
            scanf(" %[^\n]",str);
            //int flag=0;
            for(int i=0;i<index;i++)
            {
                if(strcasecmp(addressBook->contacts[i].email ,str)==0)
                {
                    flag=1;
                    char confirm;

                    printf("Are you sure you want to delete this contact? (y/n): ");
                    scanf(" %c", &confirm);

                    if (confirm != 'y' && confirm != 'Y')
                    {
                        printf("Delete cancelled.\n");
                        return;
                    }
                    for(int j=i;j<index-1;j++)
                    {
                        Contact temp;
                        temp = addressBook->contacts[j];
                        addressBook->contacts[j]= addressBook->contacts[j+1];
                        addressBook->contacts[j+1] = temp;
                    }
                    addressBook->contactCount--;
                    printf("Contact deleted successfully.\n");
                    return;
                }
            
            }
            if (flag==0)
            {
                printf("Contact not found.\n");
                return;
            }
          
            printcontact( addressBook);
            break;
        
        default :
            printf("You enter the worng number !\n");
    }

	/* Define the logic for deletecontact */
   
}


