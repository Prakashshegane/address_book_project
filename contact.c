#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include "contact.h"
void initialize(AddressBook *addressBook)
{
addressBook->contactCount=0;
FILE *fp=fopen("contacts.txt","r");
if(fp==NULL)
{
printf("Error opening file!!!\n");
return;
}
printf("File is opened successfully!!!\n");
while(fscanf(fp," %[^,],%[^,],%[^\n]",addressBook->contacts[addressBook->contactCount].name,
addressBook->contacts[addressBook->contactCount].phone,
addressBook->contacts[addressBook->contactCount].email)==3)
{
addressBook->contactCount++;
}
fclose(fp);
}
void listContacts(AddressBook *addressBook)
{
printf("\n-----------------------------------------------------------------------\n");
printf("%-20s %-20s %-20s\n","Name", "Phone", "Email");
printf("\n-----------------------------------------------------------------------\n");
for(int i=0; i<addressBook->contactCount; i++)
{
printf("%d %-20s %-20s %-20s\n", 
i+1,addressBook->contacts[i].name,
addressBook->contacts[i].phone,
addressBook->contacts[i].email);
}
}
int validate_name(char *name,AddressBook *addressBook)
{
for(int i=0; name[i]!='\0'; i++)
{
if(!((name[i]>='A' && name[i]<='Z')||(name[i]>='a' && name[i]<='z')||name[i]==' '))
{
return 0;
}
}
for(int i=0; i<addressBook->contactCount; i++)
{
if(strcmp(name,addressBook->contacts[i].name)==0)
{
return 0; //not valid
}
}
return 1; //Valid name
}
int validate_phone(char *phone,AddressBook *addressBook)
{
if(strlen(phone)!=10)
return 0;
for(int i=0; phone[i]!='\0'; i++)
{
if(phone[i]<'0' || phone[i]>'9')
return 0;
}
for(int i=0; i<addressBook->contactCount; i++)
{
int ret = strcmp(phone,addressBook->contacts[i].phone);
if (ret==0)
{
return 0;
}
}
return 1;
}
int validate_email(char *email, AddressBook *addressBook)
{
char *a=strchr(email,'@');
char *dotcom=strstr(email, ".com");
if(a==NULL || dotcom==NULL|| dotcom<=a+1)
return 0;
for(int i=0; i<addressBook->contactCount; i++)
{
if(strcmp(email,addressBook->contacts[i].email)==0)
return 0;
}
return 1;
}
void createContact(AddressBook *addressBook)
{
char temp_name[30],temp_phone[11],temp_email[40];
int count=0;
while(count<3)
{
printf("Enter the name: ");
scanf(" %[^\n]", temp_name);
int ret= validate_name(temp_name,addressBook);
if(ret==0)
{
printf("Invalid, try again! : ( \n");
count++;
}
else
{
printf("Valid Name. \n");
break;
}
}
if(count==3)
{
printf("Maximum attempt reached, try later : ( \n");
return;
}
count=0;
while(count<3)
{
printf("Enter phone number: ");
scanf(" %[^\n]",temp_phone);
getchar();
int ret= validate_phone(temp_phone,addressBook);
if(ret==0)
{
printf("Number entered is not valid!!\n");
count++;
}
else
{
printf("Number entered is valid. \n");
count = 0;
break;
}
if(count==3)
{
printf("The attempt is over,,, try later\n");
return;
}
}
count=0;
while(count<3)
{
printf("Enter email: ");
scanf(" %[^\n]",temp_email);
int ret= validate_email(temp_email, addressBook);
if(ret==0)
{
printf("Email entered is not valid!! \n");
count++;
}
else
{
printf("Email entered is valid.\n");
break;
}
}
if(count==3)
{
printf("The attempt is over,,, try later");
return;
}
strcpy(addressBook->contact[addressBook->contactCount].name,temp_name);
strcpy(addressBook->contact[addressBook->contactCount].phone,temp_phone);
strcpy(addressBook->contact[addressBook->contactCount].email,temp_email);
printf("Contact created successfully!\n");
addressBook->contactCount++;
}
void searchContact(AddressBook *addressBook)
{
    char search_name[30], search_phone[11], search_email[30];
    int choice;
    int found = 0;

    printf("\nSearch Menu:\n");
    printf("1. Search by Name\n");
    printf("2. Search by Phone\n");
    printf("3. Search by Email\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    getchar(); // 🔥 IMPORTANT (clear buffer)

    printf("\n-----------------------------------------------------------------------\n");
    printf("%-20s %-20s %-20s\n","Name", "Phone", "Email");
    printf("-----------------------------------------------------------------------\n");

    if(choice == 1)
    {
        printf("Enter name: ");
        scanf(" %[^\n]", search_name);

        for(int i=0; i<addressBook->contactCount; i++)
        {
            if(strstr(addressBook->contacts[i].name, search_name) != NULL)
            {
                printf("%-20s %-20s %-20s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
                found = 1;
            }
        }
    }
    else if(choice == 2)
    {
        printf("Enter phone: ");
        scanf("%s", search_phone);

        for(int i=0; i<addressBook->contactCount; i++)
        {
            if(strstr(addressBook->contacts[i].phone, search_phone) != NULL)
            {
                printf("%-20s %-20s %-20s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
                found = 1;
            }
        }
    }
    else if(choice == 3)
    {
        printf("Enter email: ");
        scanf("%s", search_email);

        for(int i=0; i<addressBook->contactCount; i++)
        {
            if(strstr(addressBook->contacts[i].email, search_email) != NULL)
            {
                printf("%-20s %-20s %-20s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
                found = 1;
            }
        }
    }
    else
    {
        printf("Invalid choice!\n");
        return;
    }

    if(found == 0)
    {
        printf("Contact not found!\n");
    }
}
//edit contact fun----------------------------------------------------------------------------------------
void editContact(AddressBook *addressBook)
{
int choice;
char search_name[100]; 
int found;
printf("Enter name to edit: ");
scanf(" %[^\n]", search_name);
found=0;
for(int i=0; i<addressBook->contactCount; i++)
{
if(strcasecmp(search_name,addressBook->contacts[i].name)==0)
{
printf("hello!!\nEnter the New name: ");
scanf(" %[^\n]", addressBook->contacts[i].name);
printf("Enter the New number: ");
scanf(" %[^\n]",addressBook->contacts[i].phone);
printf("Enter the New email: ");
scanf(" %[^\n]", addressBook->contacts[i].email);
found=1;
break;
}
}
if(found==0)
{
printf("Oops! Contact not found !! : (\n");
return;
}
}
//delete function-----------------------------------------------------------------------------------------
void deleteContact(AddressBook *addressBook)
{
char del_name[100];
int found;
printf("Enter the contact to delete: ");
scanf(" %[^\n]", del_name);
found=0;
for(int i=0; i<addressBook->contactCount; i++)
{
if(strcasecmp(del_name,addressBook->contacts[i].name)==0)
{
for(int j=0; j<addressBook->contactCount-1; j++)
{
addressBook->contacts[i]=addressBook->contacts[i+1];
}
}
addressBook->contactCount--;
}
if(found==0)
printf("Contacted deleted successfully......\n");
}
//saving to file----------------------------------------------------------------------------------
void saveContactsToFile(AddressBook *addressBook)
{
FILE *fp=fopen("contacts.txt","w");
if(fp==NULL)
{
printf("Error opening file!!!\n");
return;
}
printf("File is opened successfully to save contacts!!!\n");
for(int i=0; i<addressBook->contactCount; i++)
{
fprintf(fp,"%s, %s, %s\n",
addressBook->contacts[i].name,
addressBook->contacts[i].phone,
addressBook->contacts[i].email);
}
fclose(fp);
printf("Contacts saved successfully!!!\n"); 
}