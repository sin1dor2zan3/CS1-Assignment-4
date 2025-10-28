/*
COP3502 Summer 2025 Assignment 3
Coyright 2025 Zanfardino_Sinclair
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 100


// Define Hub Struct

typedef struct hub {
    char name[MAX_NAME_LEN];
    int distance;
    int hour;
    struct hub* next;
} Hub;


// Delete List Declaration

void deleteList(Hub* head);


// Return if Chain is Empty

int is_empty(Hub* head) {
    return head == NULL;
}


// Inserts a New Hub at the Beginning of Chain

void insert_at_head(Hub** head, const char* name, int distance, int hour) {
    Hub* new_hub = (Hub*)malloc(sizeof(Hub));
    strncpy(new_hub->name, name, MAX_NAME_LEN);
    new_hub->distance = distance;
    new_hub->hour = hour;
    new_hub->next = *head;
    *head = new_hub;
}


// Inserts a New Hub at the End of the Chain (Recursively)

void insert_at_tail(Hub** head, const char* name, int distance, int hour) {
    if (*head == NULL) {
        insert_at_head(head, name, distance, hour);
        return;
    }
    insert_at_tail(&((*head)->next), name, distance, hour);
}


// Prints the Entire Delivery Chain

void print_chain(Hub* head) {
    while (head != NULL) {
        printf("%s - %d km, %dh\n", head->name, head->distance, head->hour);
        head = head->next;
    }
}


// Calculates Total Distance

int total_distance(Hub* head) {
    int total = 0;
    while (head != NULL) {
        total += head->distance;
        head = head->next;
    }
    return total;
}


// Prints the Delivery Chain in Reverse (Recursivley)

void print_chain_reverse(Hub* head) {
    if (head == NULL) return;
    print_chain_reverse(head->next);
    printf("%s - %d km, %dh\n", head->name, head->distance, head->hour);
}


// Finds the Largest Gap Between Hubs

void display_bottleneck(Hub* head) {
    if (head == NULL || head->next == NULL) return;
    int max_diff = -1;
    Hub* max_start = NULL;
    Hub* curr = head;
    while (curr->next != NULL) {
        int diff = curr->next->hour - curr->hour;
        if (diff > max_diff) {
            max_diff = diff;
            max_start = curr;
        }
        curr = curr->next;
    }
    if (max_start) {
        printf("Bottleneck between %s and %s: %d hours\n", max_start->name, max_start->next->name, max_diff);
    }
}


// Searches the Delivery Chain

Hub search_hub(Hub* head, const char* keyword) {
    while (head != NULL) {
        if (strstr(head->name, keyword)) {
            Hub copy;
            strncpy(copy.name, head->name, MAX_NAME_LEN);
            copy.distance = head->distance;
            copy.hour = head->hour;
            copy.next = NULL;
            return copy;
        }
        head = head->next;
    }
    Hub none = { "None", -1, -1, NULL };
    return none;
}


// Remove the First Hub from the Delivery Chain

void remove_first_match(Hub** head, const char* keyword) {
    Hub* curr = *head;
    Hub* prev = NULL;

    while (curr != NULL) {
        if (strstr(curr->name, keyword)) {
            if (prev == NULL) {
                *head = curr->next;
            } else {
                prev->next = curr->next;
            }
            free(curr);
            return;
        }
        prev = curr;
        curr = curr->next;
    }
}


// Test Main Function

int main(void) {
    printf("=== ParcelTrack Delivery Chain Test ===\n\n");
    Hub* chain = NULL;

    // Test insert_at_head and insert_at_tail
    insert_at_head(&chain, "Orlando", 0, 9);
    insert_at_tail(&chain, "Atlanta", 400, 14);
    insert_at_tail(&chain, "Charlotte", 350, 17);

    printf("Delivery chain:\n");
    print_chain(chain);
    printf("\n");

    // Test total_distance
    int total = total_distance(chain);
    printf("Total distance: %d km\n\n", total);

    // Test display_bottleneck
    display_bottleneck(chain);
    printf("\n");

    // Test search_hub
    Hub found = search_hub(chain, "lanta");
    if (strcmp(found.name, "None")) {
        printf("Search result: Found ");
        printf("\"{%s, %d, %d}\"\n\n", found.name, found.distance, found.hour);
    } else {
        printf("Search result: No match found\n\n");
    }

    // Test print_chain_reverse
    printf("Reverse delivery chain:\n");
    print_chain_reverse(chain);
    printf("\n");

    // Test remove_first_match
    remove_first_match(&chain, "lanta");
    printf("After removing first match for \"lanta\":\n");
    print_chain(chain);
    printf("\n");

    deleteList(chain);
    chain = NULL;
    return 0;
}

void deleteList(Hub *head) {
    Hub *temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

