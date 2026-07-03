#include "header.h"

/* Function to update database */
int Update_db(main_node *arr[], Sl_list *head)
{
    char filename[100];

    // Check if database already exists
    for(int i = 0; i < T_SIZE; i++)
    {
        if(arr[i] != NULL)
        {
            printf("Database already exists. ");      
            return FAILURE;
        }
    }

    printf("Enter backup file name: ");
    scanf("%s", filename);

    // Check for valid file
    if(strstr(filename, ".txt") == NULL)
    {
        printf("ERROR : file name is not valid\n");
        return FAILURE;
    }

    while(head != NULL)
    {
        if(strcmp(filename, head->filename) == 0)
        {
            printf("Error: Duplicate file. The file is already present in the list.\n");
            return FAILURE;
        }
        head = head->link;
    }

    // check for file existance
    FILE *fp = fopen(filename, "r");
    if (fp == NULL)
    {
        printf("Error: File not found\n");
        return FAILURE;
    }
  
    char str[1000]; 

    while (fscanf(fp, "%s", str) != EOF)
    {
        // Remove '#'
        if (str[0] == '#')
            strcpy(str, str + 1);

        if (str[strlen(str) - 1] == '#')
            str[strlen(str) - 1] = '\0';

        char *token = strtok(str, ";");
        if (!token) continue;

        token = strtok(NULL, ";");     
        if (!token) continue;

        char word[50];
        strcpy(word, token);

        token = strtok(NULL, ";");
        if (!token) continue;
        int file_count = atoi(token);

        int index;
        if(isalpha(word[0]))
            index = tolower(word[0]) - 'a';
        else
            index = 26;

        main_node *mnew = malloc(sizeof(main_node));

        mnew->word = malloc(strlen(word) + 1);
        strcpy(mnew->word, word);

        mnew->file_count = file_count;
        mnew->next = NULL;
        mnew->link = NULL;

        // Insert into hash table
        if (arr[index] == NULL)
        {
            arr[index] = mnew;
        }
        else
        {
            main_node *temp = arr[index];
            while (temp->link)
                temp = temp->link;
            temp->link = mnew;
        }

        S_node *prev = NULL;

        for (int i = 0; i < file_count; i++)
        {
            char *fname_tok = strtok(NULL, ";");
            char *count_tok = strtok(NULL, ";");

            if (!fname_tok || !count_tok)
                break;

            S_node *snew = malloc(sizeof(S_node));
            if (!snew)
            {
                fclose(fp);
                return FAILURE;
            }

            strcpy(snew->file_name, fname_tok);
            snew->word_count = atoi(count_tok);
            snew->next = NULL;

            if (prev == NULL)
                mnew->next = snew;
            else
                prev->next = snew;

            prev = snew;
        }
    }

    fclose(fp);
    return SUCCESS;
}