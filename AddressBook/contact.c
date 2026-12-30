#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"

unsigned int space = 0;

static bool is_alpha(unsigned char ch)
{
    //static unsigned int i; // it will never going to reset, 2nd time will "m_riyas" will get error! 
    //Note: I need to fix for more than one space (M_Mohammed_riyaz) this valid and (M___Mohammed___riyaz) this invalid.
    if(ch == ' ')
    {
        space++;
        return (space == 1) ? true : false;
    }
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

static bool is_num(unsigned char ch)
{
    return (ch >= '0' && ch <= '9');
}

int is_mail(const char *ch)
{
    if (!ch || ch[0] == '\0')
    {
        puts("Error: Email address cannot be empty.");
        return 0;
    }

    const char *at = strchr(ch, '@');
    if (!at)
    {
        puts("Error: Email must contain an '@' symbol.");
        return 0;
    }

    for (const char *p = ch; p < at; p++)
    {
        unsigned char c = (unsigned char)*p;
        int allowed = (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '.' || c == '_' || c == '-' || c == '+';
        if (!allowed)
        {
            puts("Error: Invalid character in email username.");
            return 0;
        }
    }

    if (at == ch)
    {
        puts("Error: Email must have a username before '@'.");
        return 0;
    }

    if (strchr(at + 1, '@'))
    {
        puts("Error: Multiple '@' symbols are not allowed.");
        return 0;
    }

    const char *domain = at + 1;
    unsigned char first = (unsigned char)*domain;
    if (!((first >= 'a' && first <= 'z') || (first >= '0' && first <= '9')))
    {
        puts("Error: Domain must start with a lowercase letter or digit.");
        return 0;
    }

    const char *dot_com = strstr(domain, ".com");
    if (!dot_com)
    {
        puts("Error: Email domain must include '.com'.");
        return 0;
    }

    if (dot_com == domain)
    {
        puts("Error: Domain name is missing before '.com'.");
        return 0;
    }

    if (dot_com[4] != '\0')
    {
        puts("Error: Email must end with '.com' (no extra characters after it).");
        return 0;
    }

    for (const char *p = ch; *p != '\0'; p++)
    {
        if (*p >= 'A' && *p <= 'Z')
        {
            puts("Error: Uppercase letters are not allowed in email.");
            return 0;
        }
    }
    return 1;
}

bool isname_check(char *name)
{
    bool flag = false;
    static unsigned int error = 3;
    bool valid = false; 
    
    do{
      printf("Enter the full name: ");
      scanf(" %[^\n]", name);

      size_t len = strlen(name);

      if(len <= (size_t) 3)
      {
        puts("Error: Name must contain at least 4 characters");
        error--;
        printf("Remaining %s to create contact: %d\n", error == 1 ? "attempt" : "attempts", error);
        flag = true;
        valid = false;
      }
      else
      {
        flag = false;
        valid = true;
      }
      
      if(flag == false && valid == true)
      {
        for(size_t i = 0; i < len; i++)
        {
          if(!is_alpha((unsigned char)name[i]))
          {
            puts("Error: Name should contain only alphabets");
            error--;
            printf("Remaining %s to create contact: %d\n", error == 1 ? "attempt" : "attempts", error);
            flag = true;
            valid = false;
            break;
          }
        }
      }

      //reset space count to zero;
      space = 0;

    }while(error > 0 && flag == true);

    if(!valid)
    {
        puts("Too many Invalid attempts.");
        return false;
    }
    return true;
}

bool isphone_check(char *phone, AddressBook *addressBook)
{
    bool flag = false;
    static unsigned int error = 3;
    bool valid = false;
    
    do{
      printf("Enter the Phone Number: ");
      scanf("%s", phone);

      size_t len = strlen(phone);
      if(len != 10)
      {
        puts("Error: Phone number must be 10 digits.");
        error--;
        printf("Remaining %s to create contact: %d\n", error == 1 ? "attempt" : "attempts", error);
        flag = true;
        valid = false;
      }
      else
      {
        flag = false;
        valid = true;
      }
      
      if(flag == false && valid == true)
      {
        if((phone[0] >= '6' && phone[0] <= '9') != 1)
        {
            puts("Error: First digit must be between 6 and 9");
            error--;
            printf("Remaining %s to create contact: %d\n", error == 1 ? "attempt" : "attempts", error);
            flag = true;
            valid = false;
        }
        else
        {
            flag = false;
            valid = true;
        }
      }

      if(flag == false && valid == true)
      {
         for(size_t i = 1; i < len; i++)
        {
            if(!is_num((unsigned char)phone[i]))
            {
                puts("Error: Other than Digits any other Character not allowed in phone number");
                error--;
                printf("Remaining %s to create contact: %d\n", error == 1 ? "attempt" : "attempts", error);
                flag = true;
                valid = false;
                break;
            }
        }
      }

      for(int i = 0; i < addressBook->contactCount; i++)
      {
        if(strcmp(addressBook->contacts->phone, phone) == 0)
        {
            puts("Error: A contact with this phone.no already exists.");
            error--;
            printf("Remaining %s to create contact: %d\n", error == 1 ? "attempt" : "attempts", error);
            flag = true;
            valid = false;
        }
      }
    }while(error > 0 && flag == true);

    if(!valid)
    {
        puts("Too many Invalid attempts.");
        return false;
    }
    return true;
}

bool ismail_check(char *mail, AddressBook *addressBook)
{
    bool flag = false;
    static unsigned int error = 3;
    bool valid = false;
    
    do{
      flag = false;
      printf("Enter the Mail ID: ");
      scanf("%s", mail);
      
      if(!is_mail(mail))
      {
        if(error > 0) error--;
        printf("Remaining %s to create contact: %u\n", error == 1 ? "attempt" : "attempts", error);
        flag = true;
        valid = false;
      }
      else
      {
        valid = true;
      }
      
      if(valid == true)
      {
        for(int i = 0; i < addressBook->contactCount; i++)
        {
            if(strcmp(addressBook->contacts[i].email, mail) == 0)
            {
                puts("Error: A contact with this Mail ID already exists.");
                if(error > 0) error--;
                printf("Remaining %s to create contact: %u\n", error == 1 ? "attempt" : "attempts", error);
                flag = true;
                valid = false;
            }
            else
            {
                valid = true;
            }
        }
      }

    }while(error > 0 && flag == true);

    if(!valid)
    {
        puts("Too many Invalid attempts.");
        return false;
    }
    return true;
}

void listContacts(AddressBook *addressBook)
{
    if (addressBook->contactCount == 0) 
    {
        printf("No contacts available.\n");
        return;
    }

    printf("-----------------------------------------------------------------------\n");
    printf("S.No              Name                   Phone                  Email\n");
    printf("-----------------------------------------------------------------------\n");

    for (int i = 0; i < addressBook->contactCount; i++) 
    {
        printf("%d              %s                   %s                  %s\n",
               i+1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
    }
    printf("-----------------------------------------------------------------------\n");
}

// void initialize(AddressBook *addressBook) {
//     addressBook->contactCount = 0;
//     //populateAddressBook(addressBook);
    
//     // Load contacts from file during initialization (After files)
//     //loadContactsFromFile(addressBook);
// }

// void saveAndExit(AddressBook *addressBook) {
//     saveContactsToFile(addressBook); // Save contacts to file
//     exit(EXIT_SUCCESS); // Exit the program
// }


void createContact(AddressBook *addressBook)
{
    if(addressBook->contactCount >= MAX_CONTACTS)
    {
        printf("Address_Book full! :( \n");
        return;
    }

    Contact create_contact;
    
    char create_name[25];
    if(!isname_check(create_name))
    {
        return;
    }
    strcpy(create_contact.name, create_name);

    char create_phone_no[11];
    if(!isphone_check(create_phone_no, addressBook))
    {
        return;
    }
    strcpy(create_contact.phone, create_phone_no);

    char create_mail[30];
    if(!ismail_check(create_mail, addressBook))
    {
        return;
    }
    strcpy(create_contact.email, create_mail);

    //store
    addressBook->contacts[addressBook->contactCount++] = create_contact;
    printf("\nContact Created Successfully! \n");
}

void searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */
}

// void editContact(AddressBook *addressBook)
// {
// 	/* Define the logic for Editcontact */
    
// }

// void deleteContact(AddressBook *addressBook)
// {
// 	/* Define the logic for deletecontact */
   
// }
