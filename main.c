/*
  Name : Shrish Rahav G
  batch no: 25040_04
  project : Inverted Search

*/



#include "header.h"

int main(int argc, char *argv[])
{
    // Initialize the singly linked list head for filenames
    Sl_list *head = NULL;
    
    // Initialize the hash table array (database) to NULL
    main_node *arr[T_SIZE];
    for(int i = 0; i < T_SIZE; i++)
        arr[i] = NULL;
    
    int choice;
    
    // Validate command line arguments and populate the file list
    if(validation_of_cla(argc, argv, &head) == FAILURE)
    {
        printf("Invalid argument entered!\n usage :./a.out <filename1.txt> <filename2.txt>....\n");
        return FAILURE;
    }
    else
    {
        // Print valid files passed through command line
        print_list(head);
    }
    
    // Flags to track database status
    int create_f = 0; // 1 if database is created
    int update_f = 0; // 1 if database is updated from a backup file
    
    do
    {
        // Menu Display
        printf("\n1. Create Database\n");
        printf("2. Display Database\n");
        printf("3. Save Database\n");
        printf("4. Search Databaase\n");
        printf("5. Update Database\n");
        printf("6. Exit\n");    

        printf("\nSelect the option from Menu displayed above\n");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            // Process database creation if not already created
            if(create_f == 0)
            {
                // If database was updated from a file, validate new files first
                if(update_f == 1)
                {
                    validate_files(arr, &head);
                    print_list(head);
                }

                // Build the database from the files in the linked list
                if(Create_db(arr, head) == SUCCESS)
                {
                    printf("Database is created successfully\n");
                    create_f = 1;
                } 
            }
            else
            {
                printf("Database is already created ONCE \n");
            }
            break;

        case 2:
            // Display database contents if it contains data
            if(create_f == 1 || update_f == 1)
                 Display(arr);
            else
                 printf("ERROR: Database is empty. Please create the database first.\n");
            break;

        case 3:
            // Save the database structure into a backup file
            if(create_f == 1 || update_f == 1)
            {
                if(Save_db(arr) == FAILURE)
                    printf("Error : Database could not be saved!!\n");
            }
            else
            {
                printf("Error : Without creating database it can not be saved!!\n");
            }
            break;

        case 4:
            // Search for a specific word in the database
            if(create_f == 1 || update_f == 1)
            {
                if(Search(arr) == SUCCESS)
                {
                    printf("Search operation is completed\n");
                }
            } 
            else
            {
                printf("Error : Without database Search operation can not be performed!!\n");
            }
            break;
            
        case 5:
            // Reload/Update database using an existing backup file
            if(Update_db(arr, head) == SUCCESS)
            {
                printf("Database updated successfully\n");
                update_f = 1;
            }
            else
            {
                printf("Update failed.\n");
            }   
            break;
            
        case 6:
            // Clean exit from the program
            printf("Exiting for the program....\n");
            return SUCCESS;

        default:
            printf("Invalid option entered, Select correct option!\n");
        }

    } while (choice != 6);
}