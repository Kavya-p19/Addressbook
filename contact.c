#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

void sortContacts(AddressBook *addressBook)
{
    Contact temp;

    for(int i=0;i<addressBook->contactCount-1;i++)
    {
        for(int j=i+1;j<addressBook->contactCount;j++)
        {
            if(strcasecmp(addressBook->contacts[i].name,
                          addressBook->contacts[j].name) > 0)
            {
                temp = addressBook->contacts[i];
                addressBook->contacts[i] = addressBook->contacts[j];
                addressBook->contacts[j] = temp;
            }
        }
    }
}
void listContacts(AddressBook *addressBook) 
{
    sortContacts(addressBook);

    printf("\n=========================================================================\n");
    printf("%-5s %-20s %-15s %-25s\n","SL","Name","Mobile","Email");
    printf("=========================================================================\n");

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        printf("%-5d %-15s %-15s %-25s\n",
               i + 1,
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }
}
void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0;

    loadContactsFromFile(addressBook);

    if(addressBook->contactCount == 0)
    {
        populateAddressBook(addressBook);
    }
}

void saveAndExit(AddressBook *addressBook) 
{
    saveContactsToFile(addressBook); 
    printf("Contacts saved successfully\n");
    exit(EXIT_SUCCESS); 
}

int validate_name(char *name)
{
    int i = 0;

    while(name[i] != '\0')
    {
        if(!((name[i] >= 'A' && name[i] <= 'Z') ||
             (name[i] >= 'a' && name[i] <= 'z') ||
              name[i] == ' ' ||
              name[i] == '.'))
        {
            return 0;
        }
        i++;
    }
    return 1;
}

int validate_mobile(char *mobile)
{
    if(strlen(mobile) != 10)
        return 0;

    for(int i = 0; mobile[i] != '\0'; i++)
    {
        if(mobile[i] < '0' || mobile[i] > '9')
            return 0;
    }

    return 1;
}

int validate_email(char *mail)
{
    int i;
    int at_index = -1;
    int dot_index = -1;

    for(i = 0; mail[i] != '\0'; i++)
    {
        if(mail[i] == '@')
        {
            if(at_index != -1) 
                return 0;
            at_index = i;
        }

        if(mail[i] == '.')
        {
            dot_index = i;
        }
    }
    if(at_index <= 0)             
        return 0;

    if(dot_index <= at_index + 1) 
        return 0;

    if(strcmp(&mail[dot_index], ".com") != 0) 
        return 0;

    return 1;
}

int check_mobile_exist(AddressBook *addressBook, char *mobile)
{
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if(strcmp(addressBook->contacts[i].phone, mobile) == 0)
            return 1;
    }
    return 0;
}

int check_email_exist(AddressBook *addressBook, char *mail)
{
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if(strcmp(addressBook->contacts[i].email, mail) == 0)
            return 1;
    }
    return 0;
}

void createContact(AddressBook *addressBook)
{
    char name[20];
    char mobile[11];
    char mail[30];
    int valid;

    if(addressBook->contactCount >= MAX_CONTACTS)
    {
        printf("Address Book Full!\n");
        return;
    }

    
    while(1)
    {
        printf("Enter the name : ");
        scanf(" %[^\n]", name);

        valid = validate_name(name);

        if(valid)
            break;
        else
            printf("Invalid name! Only alphabets, space and '.' allowed\n");
    }

    while(1)
    {
        printf("Enter mobile number : ");
        scanf("%s", mobile);

        if(!validate_mobile(mobile))
        {
            printf("Invalid mobile number! Enter 10 digits\n");
            continue;
        }

        if(check_mobile_exist(addressBook, mobile))
        {
            printf("Mobile number already exists!\n");
            continue;
        }

        break;
    }

    
    while(1)
    {
        printf("Enter email id : ");
        scanf("%s", mail);

        if(!validate_email(mail))
        {
            printf("Invalid email format!\n");
            continue;
        }

        if(check_email_exist(addressBook, mail))
        {
            printf("Email already exists!\n");
            continue;
        }

        break;
    }

    int index = addressBook->contactCount;

    strcpy(addressBook->contacts[index].name, name);
    strcpy(addressBook->contacts[index].phone, mobile);
    strcpy(addressBook->contacts[index].email, mail);

    addressBook->contactCount++;

    printf("Contact created successfully!\n");
}    

void searchByName(AddressBook *addressBook)
{
    char name[50];
    int found = 0;

    printf("Enter name to search: ");
    scanf(" %[^\n]", name);

    printf("\n-----------------------------------------------------------------\n");
    printf("%-5s %-15s %-15s %-25s\n","SL","Name","Mobile","Email");
    printf("-----------------------------------------------------------------\n");

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if(strcasestr(addressBook->contacts[i].name, name) != NULL)
        {
            printf("%-5d %-15s %-15s %-25s\n",
                   found + 1,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);

            found++;
        }
    }

    if(found == 0)
        printf("No contacts match your search\n");
    else
    {
         printf("-----------------------------------------------------------------\n");
        printf("\n%d contacts match your search\n", found);
    }
}

void searchByPhone(AddressBook *addressBook)
{
    char phone[15];
    int found = 0;

    printf("Enter phone number: ");
    scanf("%s", phone);

    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].phone,phone)==0)
        {
            printf("\nContact Found:\n");
            printf("Name   : %s\n",addressBook->contacts[i].name);
            printf("Phone  : %s\n",addressBook->contacts[i].phone);
            printf("Email  : %s\n",addressBook->contacts[i].email);

            found = 1;
            return;
        }
    }

    if(!found)
    printf("No match found\n");
}
void searchByEmail(AddressBook *addressBook)
{
    char email[50];
    int found = 0;

    printf("Enter email: ");
    scanf("%s", email);

    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].email,email)==0)
        {
            printf("\nContact Found:\n");
            printf("Name   : %s\n",addressBook->contacts[i].name);
            printf("Phone  : %s\n",addressBook->contacts[i].phone);
            printf("Email  : %s\n",addressBook->contacts[i].email);

            found = 1;
            return;
        }
    }

    if(!found)
    printf("No match found\n");
}

void searchContact(AddressBook *addressBook)
{
    int choice;

    while(1)
    {
        printf("\nSearch Contact By:\n");
        printf("1. Name\n");
        printf("2. Phone\n");
        printf("3. Email\n");
        printf("4. Back to Main Menu\n");
        printf("Enter your choice: ");

        if(scanf("%d", &choice) != 1)
        {
            printf("Invalid input! Enter numbers only.\n");

            while(getchar() != '\n');  
            continue;
        }

        switch(choice)
        {
            case 1:
                searchByName(addressBook);
                return;

            case 2:
                searchByPhone(addressBook);
                return;

            case 3:
                searchByEmail(addressBook);
                return;

            case 4:
                return;

            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
}

void editContact(AddressBook *addressBook)
{
    char name[50];
    int indexList[MAX_CONTACTS];
    int count = 0;
    int choice;

    printf("Enter name to search for editing: ");
    scanf(" %[^\n]", name);

    printf("\n-----------------------------------------------------------------\n");
    printf("%-5s %-15s %-15s %-25s\n","SL","Name","Mobile","Email");
    printf("-----------------------------------------------------------------\n");

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if(strcasestr(addressBook->contacts[i].name, name))
        {
            printf("%-5d %-15s %-15s %-25s\n",
                   count + 1,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);

            indexList[count] = i;
            count++;
        }
    }

    if(count == 0)
    {
        printf("No contacts found\n");
        return;
    }

    printf("-----------------------------------------------------------------\n");
    printf("%d contacts match your search\n", count);

    printf("Enter SL number to edit: ");
    scanf("%d", &choice);

    if(choice < 1 || choice > count)
    {
        printf("Invalid selection\n");
        return;
    }

    int ind = indexList[choice - 1];

    printf("\nSelect field to edit:\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("Enter option: ");
    scanf("%d",&choice);

    if(choice == 1)
    {
        char newName[50];

        printf("Enter new name: ");
        scanf(" %[^\n]",newName);

        if(validate_name(newName))
        {
            strcpy(addressBook->contacts[ind].name,newName);
            printf("Name updated successfully\n");
        }
        else
            printf("Invalid name\n");
    }

    else if(choice == 2)
    {
        char newPhone[15];

        printf("Enter new phone: ");
        scanf("%s",newPhone);

        if(validate_mobile(newPhone) && !check_mobile_exist(addressBook,newPhone))
        {
            strcpy(addressBook->contacts[ind].phone,newPhone);
            printf("Phone updated successfully\n");
        }
        else
            printf("Invalid or duplicate phone\n");
    }

    else if(choice == 3)
    {
        char newEmail[50];

        printf("Enter new email: ");
        scanf("%s",newEmail);

        if(validate_email(newEmail) && !check_email_exist(addressBook,newEmail))
        {
            strcpy(addressBook->contacts[ind].email,newEmail);
            printf("Email updated successfully\n");
        }
        else
            printf("Invalid or duplicate email\n");
    }

    else
    {
        printf("Invalid option\n");
    }
}

void deleteContact(AddressBook *addressBook)
{
    char name[50];
    int indexList[MAX_CONTACTS];
    int count = 0;
    int choice;

    printf("Enter name to search for deletion: ");
    scanf(" %[^\n]", name);

    printf("\n-----------------------------------------------------------------\n");
    printf("%-5s %-15s %-15s %-25s\n","SL","Name","Mobile","Email");
    printf("-----------------------------------------------------------------\n");

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if(strcasestr(addressBook->contacts[i].name, name))
        {
            printf("%-5d %-15s %-15s %-25s\n",
                   count + 1,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);

            indexList[count] = i;
            count++;
        }
    }

    if(count == 0)
    {
        printf("No contacts found\n");
        return;
    }

    printf("-----------------------------------------------------------------\n");
    printf("%d contacts match your search\n", count);

    printf("Enter SL number to delete: ");
    scanf("%d",&choice);

    if(choice < 1 || choice > count)
    {
        printf("Invalid selection\n");
        return;
    }

    int ind = indexList[choice - 1];

    char confirm;

    printf("Are you sure you want to delete this contact? (y/n): ");
    scanf(" %c",&confirm);

    if(confirm == 'y' || confirm == 'Y')
    {
        for(int i = ind; i < addressBook->contactCount - 1; i++)
        {
            addressBook->contacts[i] = addressBook->contacts[i+1];
        }

        addressBook->contactCount--;

        printf("Contact deleted successfully\n");
    }
    else
    {
        printf("Deletion cancelled\n");
    }
}
