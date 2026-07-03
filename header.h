#ifndef HEADER_H
#define HEADER_H

#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>

#define SUCCESS 0
#define FAILURE -1
#define T_SIZE  27


typedef struct linked_list
{

    char *filename;
    struct linked_list *link;
     
}Sl_list;

typedef struct sub_node
{
    char file_name[100];
    long int word_count;
    struct sub_node *next;
}S_node;

typedef struct original_node
{
    char *word;
    long int file_count;
    S_node* next;
    struct original_node *link;
}main_node;

/*Function to valid Command line arguments*/
int validation_of_cla(int argc,char *argv[],Sl_list **head);

/*Functions to insert list,to print list and to delete list*/
int insert_first(Sl_list **head,char *filename);
int print_list(Sl_list *head);
int delete_node(Sl_list **head, char *filename);

/*Function to check word is present in file*/
int istextpresent(char *filename);

/*Function to create Datbase*/
int Create_db(main_node *arr[], Sl_list *head);
int insert_word(main_node *arr[],const char *word ,char *filename);
void validate_files(main_node **arr ,Sl_list **head);

/*Function to display database*/
int Display(main_node *arr[]);

/*Function to save database*/
int Save_db(main_node *arr[]);

/*Function to search a word in database*/
int Search(main_node *arr[]);

/*Function to update database*/
int Update_db(main_node *arr[],Sl_list *head);

#endif