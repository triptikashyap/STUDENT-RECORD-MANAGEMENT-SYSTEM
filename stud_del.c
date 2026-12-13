#include "student.h"

int delete_by_roll(struct student **head, int rollno, int silent) {
    if (head == NULL || *head == NULL) {
        if (!silent) {
            printf("No student records available.\n");
        }
        return 0;
    }

    struct student *curr = *head;
    struct student *prev = NULL;

    while (curr != NULL) {
        if (curr->rollno == rollno) {
            if (prev == NULL) {
                *head = curr->next;
            } else {
                prev->next = curr->next;
            }
            free(curr);
            if (!silent) {
                printf("Deleted Roll No. %d successfully.\n", rollno);
            }
            return 1;
        }
        prev = curr;
        curr = curr->next;
    }

    if (!silent) {
        printf("Record with Roll No. %d not found.\n", rollno);
    }
    return 0;
}

static void delete_by_name(struct student **head) {
    char target[NAME_LEN];
    if (!read_name("Enter name to delete: ", target, sizeof(target))) {
        printf("Name cannot be empty.\n");
        return;
    }

    int count = 0;
    const struct student *curr = *head;
    while (curr != NULL) {
        if (same_text(curr->name, target)) {
            count++;
        }
        curr = curr->next;
    }

    if (count == 0) {
        printf("No record found with name \"%s\".\n", target);
        return;
    }

    if (count > 1) {
        printf("\nMatching records for \"%s\":\n", target);
        print_header();
        curr = *head;
        while (curr != NULL) {
            if (same_text(curr->name, target)) {
                print_row(curr);
            }
            curr = curr->next;
        }
        printf("-----------------------------------------------------------\n");
    }

    int roll = 0;
    if (!read_int("Enter Roll No. to delete: ", &roll) || roll <= 0) {
        printf("Invalid roll number.\n");
        return;
    }

    int valid = 0;
    curr = *head;
    while (curr != NULL) {
        if (curr->rollno == roll && same_text(curr->name, target)) {
            valid = 1;
            break;
        }
        curr = curr->next;
    }

    if (!valid) {
        printf("Roll No. %d does not match \"%s\".\n", roll, target);
        return;
    }

    delete_by_roll(head, roll, 0);
}

void delete_record_menu(struct student **head) {
    if (head == NULL || *head == NULL) {
        printf("No student records available.\n");
        return;
    }

    char ch = 0;
    printf("\nR/r : Enter roll number to delete\n");
    printf("N/n : Enter name to delete\n");
    printf("Enter choice: ");
    if (scanf(" %c", &ch) != 1) {
        clear_buffer();
        printf("Invalid input.\n");
        return;
    }
    clear_buffer();

    if (ch == 'R' || ch == 'r') {
        int roll = 0;
        if (!read_int("Enter roll number to delete: ", &roll) || roll <= 0) {
            printf("Invalid roll number.\n");
            return;
        }
        delete_by_roll(head, roll, 0);
    } else if (ch == 'N' || ch == 'n') {
        delete_by_name(head);
    } else {
        printf("Invalid option.\n");
    }
}

void free_all_records(struct student **head) {
    if (head == NULL) {
        return;
    }
    struct student *curr = *head;
    while (curr != NULL) {
        struct student *next = curr->next;
        free(curr);
        curr = next;
    }
    *head = NULL;
}
