/*****************************************************************************************************
 * sql_l.c --- is an sql like program that is used to update input in to a file
 *
 * Author: Joseph Prince Aniekeme
 *
 * Parameter: add, find, list, and delete.
 * Contact: 08082940657, josephaniememe1@gamil.com
 *****************************************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* this will be used for reading and taking into the file */
struct composite {
    char school_name[100];
    char country[100];
    int size;
    struct composite *next_node;
};

/* declaration of functions that will be used */
struct composite *create_node ();                                     /* this creates each node, if there is enough memory */
int insertNode ( FILE *file, struct composite **node );               /* this function insert node into the list */
void deleteNode ( struct composite **node, char name[], FILE *file ); /* this is used to delete a node */
void traverseNode ( struct composite *node );                         /* this is used to traverse the node */
int searchNode ( struct composite *node, char name[] );               /* search for a particular node, by the school name.*/
void load_from_file ( struct composite **node, FILE *file_p );        /* this is used to load the content of the stored data from the file */
void free_node ( struct composite **node );                           /* this frees the memory allocated to the node */

char name[100];        /* used to store the school before it is been read to the struct */
int size;              /* the same */
char country_name[50]; /* the same */
char command[9];       /* this holds the porgrams command */

char input[100];  /* this is used to take the user input and then store it to it's respective variable */
int location = 0; /* this gets the location of the user */

/*************************************************************************************************
 * main function
 ************************************************************************************************/

int main ( void ) {
    /* declaration of head pointer for the linked list */
    struct composite *head = NULL;

    FILE *file_ptr; /* creation of file */

    file_ptr = fopen ( "storage.bin", "ab+" );

    /* checking if the file was open successfully */
    if ( file_ptr == NULL ) {
        fprintf ( stderr, "Error opening file %s in read mode\n", "storage.bin" );
        exit ( 9 );
    }

    /* determing the file size */
    fseek ( file_ptr, 0, SEEK_END );
    long file_size = ftell ( file_ptr );
    rewind ( file_ptr );

    printf ( "\n%ld\n", file_size ); /*  used to know the size of the file */

    /*checking for the size of he file */
    if ( file_size != 0 ) {
        load_from_file ( &head, file_ptr );
    }

    while ( 1 ) {
        printf("-->");
        fgets ( input, sizeof ( input ), stdin ); /* takes the user input from the keyboard  */
        sscanf ( input, "%s %s %s %d", command, name, country_name, &size );
        if ( strcmp ( command, "add" ) == 0 ) {
            printf ( "\n[-----------------------------------------------------------------------------]\n" );
            insertNode ( file_ptr, &head );
            printf ( "node has been successfully inserted\n" );
        } else if ( strcmp ( command, "find" ) == 0 ) {
            printf ( "[-----------------------------------------------------------------------------]\n" );
            int node_location = searchNode ( head, name );
            printf ( "the node is located at %d", node_location );
        } else if ( strcmp ( command, "list" ) == 0 ) {
            printf ( "[-----------------------------------------------------------------------------]\n" );
            traverseNode ( head );
        } else if ( strcmp ( command, "delete" ) == 0 ) {
            printf ( "[-----------------------------------------------------------------------------]\n" );
            deleteNode ( &head, name, file_ptr );
            printf ( "node has been deleted\n" );
        } else if ( strcmp ( command, "q" ) == 0 ) {
            printf ( "[-----------------------------------------------------------------------------]\n" );
            break;
        }
    }

    free_node ( &head );
    /* traverseNode(head); */
    return 0;
}

struct composite *create_node () {
    struct composite *newnode;

    newnode = malloc ( sizeof ( struct composite ) );
    if ( newnode == NULL ) {
        fprintf ( stderr, "failed to allocate memory for %s \n", "newnode" );
    }

    /* copying all the contents of the parameters in to the struct  */
    strcpy ( newnode->school_name, name );
    strcpy ( newnode->country, country_name );
    newnode->size = size;
    newnode->next_node = NULL;

    return newnode;
}

int insertNode ( FILE *file_p, struct composite **node ) {
    struct composite *newnode; /* used to the address of the recent node */
    struct composite *current; /* this is used to hold the current address */

    newnode = create_node (); /* this stores the return address of create_node to newnode */
    if ( *node == NULL ) {
        printf ( "come" );
        *node = newnode;
        fwrite ( newnode, sizeof ( struct composite ), 1, file_p ); /* this writes the content of newnode into the file "file_p" */
        return 0;
    }

    /* this section runs when the node is not empty */
    current = *node;
    while ( current->next_node != NULL ) {
        current = current->next_node; /* current moveing to the next node */
    }
    fseek ( file_p, 0, SEEK_END );
    fwrite ( newnode, sizeof ( struct composite ), 1, file_p ); /* writing to the file */
    current->next_node = newnode;                               /* updating the next pointer */

    return 0;
}

void traverseNode ( struct composite *node ) {
    struct composite *current;

    current = node; /* used a single node because we are not to change any thing */
    if ( current == NULL ) {
        printf ( "head is null\n" );
        return;
    }

    /* this loop helps use move around hte list */
    while ( current != NULL ) {
        printf ( "%s %s %d\n", current->school_name, current->country, current->size );
        current = current->next_node;
    }

    return;
}

void load_from_file ( struct composite **node, FILE *file_p ) {
    struct composite *current = NULL; /* this is used to quitly move down the list */
    struct composite temp;            /* this are the pointers that we need for the programs */

    /* checking if the file was fully open so we won't make any mistake though we did check it before */
    if ( file_p == NULL ) {
        fprintf ( stderr, "Error opening file" );
        exit ( 9 );
    }

    /* this read from the binary file */
    while ( fread ( &temp, sizeof ( struct composite ), 1, file_p ) == 1 ) /* will only exit when fread don't return 1 */
    {
        struct composite *newnode = malloc ( sizeof ( struct composite ) ); /*this is used to store the content read from the file */
        /* printf("current->country= %s\n", current->country); */
        *newnode = temp;           /*copy data read from the file */
        newnode->next_node = NULL; /* this gives current which is a struct pointer the address of the next pointer */

        if ( *node == NULL ) {
            *node = newnode;
            current = *node;
        } else {
            current->next_node = newnode;
            current = newnode;
        }
    }
}

int searchNode ( struct composite *node, char name[] ) {
    struct composite *current;

    current = node; /* used a single node because we are not to change any thing */
    if ( current == NULL ) {
        fprintf ( stderr, "head is null" );
        exit ( 9 );
    }

    /* this loop helps use move around hte list */
    printf ( "\nhead->" );
    while ( current != NULL ) {
        if ( strcmp ( current->school_name, "name" ) ) {
            return location;
        }
        /* printf("%s %s %d\n", current->school_name, current->country, current->size); */
        current = current->next_node;
        ++location;
    }

    return 0;
}

void deleteNode ( struct composite **node, char name[], FILE *file_p ) {
    struct composite *current = NULL;
    struct composite *prev = NULL;
    struct composite *temp = NULL;

    current = *node; /* used a single node because we are not to change any thing */
    if ( current == NULL ) {
        fprintf ( stderr, "head is null" );
        exit ( 9 );
    }

    const char *filename = "storage.bin";

    // Open file in write-binary mode (truncates content)
    FILE *file = fopen ( filename, "wb" );
    if ( file == NULL ) {
        perror ( "Failed to open file" );
        return;
    }

    // Nothing else to do; just closing the file

    /* this loop helps use move around hte list */
    while ( current != NULL ) {

        temp = current->next_node; /* next pointer so that i can easily free */

        if ( strcmp ( current->school_name, name ) == 0 ) {
            if ( prev == NULL ) {
                /* deleting the head node */
                *node = temp;
            } else {
                prev->next_node = temp;
            }
            free ( current ); /* freeing the prev pointer */
        } else {
            fwrite ( current, sizeof ( struct composite ), 1, file_p ); /* writing to the file */
            prev = current;
        }
        current = temp;

        printf ( "2" );
    }

    fclose ( file );
    return;
}

void free_node ( struct composite **node ) {
    struct composite *temp; /* stores the previous pointer */
    struct composite *prev;
    struct composite *current; /* stores the main pointer from the list */

    current = *node;
    if ( current == NULL ) {
        printf ( "the node is empty\n" );
    }

    while ( current != NULL ) {
        temp = current->next_node;
        free ( current );
        current = temp;
    }

    *node = NULL;
}
