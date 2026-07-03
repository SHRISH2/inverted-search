#include "header.h"

/* Function to search database */
int Search(main_node *arr[])
{
    char word[100];

    // Reading word to be searched
    printf("Enter the word need to be searched :");
    scanf("%s", word);

    // finding the index
    int index = toupper(word[0]) - 'A';
    int flag = 0;

    main_node *temp = arr[index];

    while(temp != NULL)
    {
        if(strcmp(temp->word, word) == 0)
        {
            flag = 1;
            printf("word %s is present in %ld file(s)\n", temp->word, temp->file_count);

            S_node *stemp = temp->next;
        
            while(stemp)
            {
                printf("Present in File : %s %ld time(s)\n", stemp->file_name, stemp->word_count);
                stemp = stemp->next;
            }

            return SUCCESS;
       }
       
       temp = temp->link;
    }

    // if word is not found
    if(!flag)
    {
        printf("Error : Word not found in database!!\n");
        return FAILURE;
    }
    return FAILURE;
}