#include <math.h>
#include <string.h>
#include "student.h"

static int edit_node(struct student *node) {
    if (node == NULL) {
        return 0;
    }

    printf("\nCurrent Details:\n");
    print_header();
    print_row(node);
    printf("-----------------------------------------------------------\n");

    char new_name[NAME_LEN];
    float new_pct = 0.0f;

    if (!read_name("Enter updated name: ", new_name, sizeof(new_name))) {
        printf("Name cannot be empty. Modification cancelled.\n");
        return 0;
    }

    while (1) {
        if (!read_float("Enter updated percentage (0.00 - 100.00): ", &new_pct)) {
            printf("Invalid input. Enter a valid number.\n");
            continue;
        }
        if (new_pct < 0.0f || new_pct > 100.0f) {
            printf("Percentage must be between 0.00 and 100.00.\n");
            continue;
        }
        break;
    }

    strncpy(node->name, new_name, NAME_LEN - 1);
    node->name[NAME_LEN - 1] = '\0';
    node->percentage = new_pct;
    printf("Updated Roll No. %d successfully.\n", node->rollno);
    return 1;
}

static void modify_by_name(struct student *head) {
    char target[NAME_LEN];
    if (!read_name("Enter name to search: ", target, sizeof(target))) {
        printf("Name cannot be empty.\n");
        return;
    }

    int count = 0;
    struct student *match = NULL;
    struct student *curr = head;
    while (curr != NULL) {
        if (same_text(curr->name, target)) {
            count++;
            match = curr;
        }
        curr = curr->next;
    }

    if (count == 0) {
        printf("No record found with name \"%s\".\n", target);
        return;
    }
    if (count == 1) {
        edit_node(match);
        return;
    }

    printf("\nMultiple records found for \"%s\":\n", target);
    print_header();
    curr = head;
    while (curr != NULL) {
        if (same_text(curr->name, target)) {
            print_row(curr);
        }
        curr = curr->next;
    }
    printf("-----------------------------------------------------------\n");

    int roll = 0;
    if (!read_int("Enter Roll No. to modify: ", &roll) || roll <= 0) {
        printf("Invalid roll number.\n");
        return;
    }

    curr = head;
    while (curr != NULL) {
        if (curr->rollno == roll && same_text(curr->name, target)) {
            edit_node(curr);
            return;
        }
        curr = curr->next;
    }
    printf("No matching record found.\n");
}

static void modify_by_percentage(struct student *head) {
    float target = 0.0f;
    if (!read_float("Enter percentage to search (0.00 - 100.00): ", &target) ||
        target < 0.0f || target > 100.0f) {
        printf("Invalid percentage.\n");
        return;
    }

    const float eps = 0.005f;
    int count = 0;
    struct student *match = NULL;
    struct student *curr = head;
    while (curr != NULL) {
        if (fabsf(curr->percentage - target) <= eps) {
            count++;
            match = curr;
        }
        curr = curr->next;
    }

    if (count == 0) {
        printf("No record found with percentage %.2f.\n", target);
        return;
    }
    if (count == 1) {
        edit_node(match);
        return;
    }

    printf("\nMultiple records found near %.2f:\n", target);
    print_header();
    curr = head;
    while (curr != NULL) {
        if (fabsf(curr->percentage - target) <= eps) {
            print_row(curr);
        }
        curr = curr->next;
    }
    printf("-----------------------------------------------------------\n");

    int roll = 0;
    if (!read_int("Enter Roll No. to modify: ", &roll) || roll <= 0) {
        printf("Invalid roll number.\n");
        return;
    }

    curr = head;
    while (curr != NULL) {
        if (curr->rollno == roll && fabsf(curr->percentage - target) <= eps) {
            edit_node(curr);
            return;
        }
        curr = curr->next;
    }
    printf("No matching record found.\n");
}

void modify_record_menu(struct student *head) {
    if (head == NULL) {
        printf("No student records available.\n");
        return;
    }

    char ch = 0;
    printf("\nEnter which record to search for modification\n");
    printf("R/r : Search by roll number\n");
    printf("N/n : Search by name\n");
    printf("P/p : Search by percentage\n");
    printf("Enter choice: ");
    if (scanf(" %c", &ch) != 1) {
        clear_buffer();
        printf("Invalid input.\n");
        return;
    }
    clear_buffer();

    if (ch == 'R' || ch == 'r') {
        int roll = 0;
        if (!read_int("Enter roll number: ", &roll) || roll <= 0) {
            printf("Invalid roll number.\n");
            return;
        }
        struct student *curr = head;
        while (curr != NULL) {
            if (curr->rollno == roll) {
                edit_node(curr);
                return;
            }
            curr = curr->next;
        }
        printf("Record with Roll No. %d not found.\n", roll);
    } else if (ch == 'N' || ch == 'n') {
        modify_by_name(head);
    } else if (ch == 'P' || ch == 'p') {
        modify_by_percentage(head);
    } else {
        printf("Invalid option.\n");
    }
}
