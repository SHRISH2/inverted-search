#include "header.h"

// Function which writes the contents from database to backup file.
int save_to_bkp_file(main_node *arr[], const char *filename)
{
    FILE *fp;
    
    // Open the backup file in write mode
    fp = fopen(filename, "w");
    if(fp == NULL)
    {
        printf("Error : Failed to open %s file\n", filename);
        return FAILURE;
    }
    
    // Iterate through each index of the hash table array
    for(int i = 0; i < T_SIZE; i++)
    {
        main_node *temp = arr[i];
        
        // Traverse the main node linked list at the current hash index
        while(temp != NULL)
        {
            // Write the primary metadata: index, word, and total file count
            fprintf(fp, "#%d;%s;%ld;", i, temp->word, temp->file_count);

            // Traverse the sub-node linked list to log individual file details
            S_node *stemp = temp->next;
            while(stemp != NULL)
            {
                // Write the specific file name and the word frequency within that file
                fprintf(fp, "%s;%ld;", stemp->file_name, stemp->word_count);
                stemp = stemp->next;    
            }
            
            // Append a delimiter and newline to mark the end of the current record
            fprintf(fp, "#\n"); 
            temp = temp->link;
        }
    }
    
    // Close the file stream and return success
    fclose(fp);
    return SUCCESS;
}

/* Logic to save database */
int Save_db(main_node *arr[])
{
    char filename[100];

    // Reading backupfile name
    printf("Enter the backup file name\n");
    scanf(" %[^\n]", filename);
 
    // Check for a valid file extension (.txt)
    if (strstr(filename, ".txt") == NULL)
    {
        printf("Invalid filename! Usage : <filename.txt>\n");
        return FAILURE;
    }

    // Check if the file already exists and contains text
    if (istextpresent(filename) == SUCCESS)
    {
        printf("\nFile already exists\n");
        printf("1. Provide New file\n2. Do you want to overwrite\n3. Exit\n");

        int choice;
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                // Handle new filename selection
                printf("\nEnter new file name: ");
                scanf(" %[^\n]", filename);

                if (save_to_bkp_file(arr, filename) == SUCCESS)
                    printf("Database is Successfully Saved\n");
                break;

            case 2:
                // Handle file overwrite authorization
                if (save_to_bkp_file(arr, filename) == SUCCESS)
                    printf("Database is Successfully Saved\n");
                break;

            case 3:
                // Abort the save process
                printf("Save cancelled\n");
                return FAILURE;
                
            default:
                printf("Invalid choice\n");
                return FAILURE;
        }
    }
    else
    {
        // Save database directly if the target file does not exist
        if (save_to_bkp_file(arr, filename) == SUCCESS)
            printf("Database is Successfully Saved\n");
    }

    return SUCCESS;
}