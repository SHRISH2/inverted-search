#include "header.h"

// Returns a hash index (0-25 for A-Z, 26 for non-alphabetic characters) based on the first character
int find_index(char ch)
{
    // Check if the character is an alphabet
    if(isalpha(ch))
    {
        // Convert to uppercase to keep index matching uniform
        ch = toupper(ch);
        return ch - 'A';
    }
    else
    {
        // Use index 26 for numbers, special characters, symbols, etc.
        return 26;
    }
}

// Iterates through the list of validated files and parses words to populate the database
int Create_db(main_node *arr[], Sl_list *head)
{
    char word[100];
    
    // Traverse each file node in the input file linked list
    while(head != NULL)
    {
        FILE * fp;
        // Attempt to open the current file in read-only mode
        if((fp = fopen(head->filename, "r")) == NULL)
        {
            printf("Failed to open %s\n", head->filename);
            return FAILURE;
        }
        else
        {
            // Scan strings/words sequentially from the file until EOF
            while(fscanf(fp, "%s", word) == 1)
            {
                // Insert the read word into the inverted index hash table
                if(insert_word(arr, word, head->filename) == FAILURE)
                {
                    fclose(fp);
                    return FAILURE;
                }
            }
            // Close file pointer after processing all words in the file
            fclose(fp);
        }
        // Move to the next filename node in the linked list
        head = head->link;
    }
    return SUCCESS;
}

// Logic to index words by modifying existing nodes or creating new main/sub nodes
int insert_word(main_node *arr[], const char *word, char *filename)
{
    // Generate the hash table index based on the first character of the word
    int i = find_index(word[0]);

    // Head pointer for the main node chain at the determined index
    main_node * temp = arr[i];

    // Traverse the main nodes chain to see if the word already exists
    while(temp != NULL)
    {
        // Check if the target word matches the current main node's word
        if(strcmp(temp->word, word) == 0)
        {
            S_node *stemp = temp->next;
            // Traverse the sub-node chain to see if the word exists in the current file
            while(stemp != NULL)
            {
                // If word matches and file name matches, increment frequency counter
                if(strcmp(stemp->file_name, filename) == 0)
                {
                   stemp->word_count++;
                   return SUCCESS;
                }
                stemp = stemp->next;
            }

            // Case: Word exists in database but this is its first occurrence in this specific file
            S_node *new_Snode = malloc(sizeof(S_node));

            if(new_Snode == NULL)
            {
                printf("Failed to create new subnode!!\n");
                return FAILURE;
            }

            // Populate the new sub-node details
            strcpy(new_Snode->file_name, filename);
            new_Snode->word_count = 1;

            // Link the new sub-node at the front of the sub-node chain
            new_Snode->next = temp->next;
            temp->next = new_Snode;

            // Increment the overall file count for this word
            temp->file_count++;
            return SUCCESS;
        }
        temp = temp->link;    
    }

    // Case: Word is completely new to the database. Allocate a new main node.
    main_node *new_Mnode = malloc(sizeof(main_node));

    if(new_Mnode == NULL)
    {
        printf("Failed to create new Mainnode!!\n");
        return FAILURE;
    }

    // Allocate dynamic memory for string and initialize main node members
    new_Mnode->word = strdup(word);
    new_Mnode->file_count = 1;
    new_Mnode->link = NULL;

    // Allocate a matching sub-node to document the first file occurrence
    S_node *new_subnode = malloc(sizeof(S_node));

    if(new_subnode == NULL)
    {
        printf("Failed to create new subnode!!\n");
        return FAILURE;
    }
    // Initialize sub-node parameters
    strcpy(new_subnode->file_name, filename);
    new_subnode->word_count = 1;
    new_subnode->next = NULL;

    // Connect the sub-node chain entry to the new main node
    new_Mnode->next = new_subnode;
    
    // Insert the new main node at the beginning of the hash slot chain (prepend)
    new_Mnode->link = arr[i];
    arr[i] = new_Mnode;
    
    return SUCCESS;
}