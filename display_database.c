#include "header.h"

/* Logic to display database */
int Display(main_node *arr[])
{
    // Print the top border line for the table display
    printf("-----------------------------------------------------------------------------------------------------------\n");
    
    // Print the table headers with fixed column widths for alignment
    printf("| %-5s | %-15s | %-15s | %-15s | %-15s |\n",
           "INDEX", "WORD", "FILE COUNT", "FILE NAME", "WORD COUNT");
    printf("-----------------------------------------------------------------------------------------------------------\n");

    // Loop through each index of the hash table array
    for(int i = 0; i < T_SIZE; i++)
    {
        // Check if the current hash table slot contains any data
        if(arr[i] != NULL)
        {
            main_node * temp = arr[i];
            
            // Traverse the chain of main nodes at this hash index
            while(temp != NULL)
            {
                // Pointer to track the associated sub-node chain (file data)
                S_node *stemp = temp->next;

                // Handle case where a word exists but has no attached file nodes
                if(stemp == NULL)
                {
                   printf("| %-5d | %-15s | %-15ld | %-15s | %-15s |\n",
                          i, temp->word, temp->file_count, "-", "-");
                }
                else
                {
                    // Print the main node details alongside the first file's metadata
                    printf("| %-5d | %-15s | %-15ld | %-15s | %-15ld |\n",
                           i, temp->word, temp->file_count, stemp->file_name, stemp->word_count);

                    // Move to the next sub-node in the file chain
                    stemp = stemp->next;

                    // Print subsequent files matching the same word on clean secondary lines
                    while(stemp != NULL)
                    {
                        printf("| %-5s | %-15s | %-15s | %-15s | %-15ld |\n",
                               "", "", "", stemp->file_name, stemp->word_count);

                        stemp = stemp->next;
                    }
                }
                // Move to the next main node in the current hash index list
                temp = temp->link;
            }
        }
    }
    // Print the bottom border line for the completed table
    printf("-----------------------------------------------------------------------------------------------------------\n");
    return SUCCESS;
}