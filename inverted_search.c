#include "header.h"

int validation_of_cla(int argc, char *argv[], Sl_list **head)
{
    if(argc < 2)
    {
        return FAILURE;
    }

    for(int i = 1; i < argc; i++)
    {
        char *ptr = strstr(argv[i], ".txt");
        if(ptr != NULL && strcmp(ptr, ".txt") == 0)
        {
            Sl_list *temp = *head;
            int isduplicate = 0;

            while(temp != NULL)
            {
                if(strcmp(argv[i], temp->filename) == 0)
                {
                    isduplicate = 1;
                    break;
                }
                temp = temp->link;
            }

            if(!isduplicate)
            {
                if(insert_first(head, argv[i]) == FAILURE)
                {
                    return FAILURE;
                }
            }
            else
            {
                fprintf(stderr, "Warning: skipping duplicate file : %s\n", argv[i]);
            }
            
        }
    }
    return SUCCESS;
}

int istextpresent(char *filename)
{
    FILE *fptr;
    if((fptr = fopen(filename, "r")) == NULL)
    {
        return FAILURE;
    }

    fseek(fptr, 0, SEEK_END);
    long size = ftell(fptr);
    fclose(fptr);

    if(size == 0)
    {
       fprintf(stderr, "File is empty : %s\n", filename);
       return FAILURE;
    }
        
    return SUCCESS;
}

int insert_first(Sl_list **head, char *filename)
{
    if(istextpresent(filename) == FAILURE)
    {
        fprintf(stderr, "Could not open file : %s\n", filename);
        return FAILURE;
    }

    Sl_list *new_node = malloc(sizeof(Sl_list));
    if(!new_node)
        return FAILURE;
    
    new_node->filename = malloc(strlen(filename) + 1);

    if(!new_node->filename)
    {
        free(new_node);
        return FAILURE;
    }
    strcpy(new_node->filename, filename);

    new_node->link = NULL;

    if(*head == NULL)
    {
        *head = new_node;
        return SUCCESS;
    }
    else
    {
        new_node->link = *head;
        *head = new_node;
        return SUCCESS;
    }
}

int print_list(Sl_list *head)
{
    if(head == NULL)
    {
        printf("Error : The list is empty\n");
        return FAILURE;
    }

    Sl_list * temp = head;
    
    printf("\n");
    while(temp != NULL)
    {
        printf("%s->", temp->filename);
        temp = temp->link;
    }
    printf("NULL\n");
    return SUCCESS;
}

void validate_files(main_node **arr, Sl_list **head)
{
    for(int i = 0; i < T_SIZE; i++)
    {
        if(arr[i] == NULL)
            continue;
        
        main_node *mtemp = arr[i];

        while(mtemp != NULL)
        {
            S_node *stemp = mtemp->next;

            while(stemp != NULL)
            {
                Sl_list *temp = *head;

                while(temp != NULL)
                { 
                    if(strcmp(temp->filename, stemp->file_name) == 0)
                    {
                        delete_node(head, stemp->file_name);
                        break;
                    }

                    temp = temp->link;
                }

                stemp = stemp->next;
            }

            mtemp = mtemp->link;
        }
    }
}

int delete_node(Sl_list **head, char *filename)
{
    if (*head == NULL)
        return FAILURE;

    Sl_list *temp = *head;
    Sl_list *prev = NULL;

    while (temp != NULL)
    {
        if (strcmp(temp->filename, filename) == 0)
        {
            // deleting first node
            if (prev == NULL)
            {
                *head = temp->link;
            }
            else
            {
                prev->link = temp->link;
            }

            free(temp);
            return SUCCESS;   // delete only one occurrence
        }

        prev = temp;
        temp = temp->link;
    }

    return FAILURE;  // file not found
}