#include <string.h>
#include "student.h"

int next_roll_number(const struct student *head) {
    int roll = 1;
    while (1) {
        int found = 0;
        const struct student *curr = head;
        while (curr != NULL) {
            if (curr->rollno == roll) {
                found = 1;
                break;
            }
            curr = curr->next;
        }
        if (!found) {
            return roll;
        }
        roll++;
    }
}

void add_record(struct student **head) {
    if (head == NULL) {
        return;
    }

    char name[NAME_LEN];
    float pct = 0.0f;

    if (!read_name("Enter student name: ", name, sizeof(name))) {
        printf("Name cannot be empty. Record not added.\n");
        return;
    }

    while (1) {
        if (!read_float("Enter percentage (0.00 - 100.00): ", &pct)) {
            printf("Invalid input. Enter a valid number.\n");
            continue;
        }
        if (pct < 0.0f || pct > 100.0f) {
            printf("Percentage must be between 0.00 and 100.00.\n");
            continue;
        }
        break;
    }

    struct student *node = (struct student *)malloc(sizeof(struct student));
    if (node == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    node->rollno = next_roll_number(*head);
    strncpy(node->name, name, NAME_LEN - 1);
    node->name[NAME_LEN - 1] = '\0';
    node->percentage = pct;
    node->next = NULL;

    if (*head == NULL) {
        *head = node;
    } else {
        struct student *curr = *head;
        while (curr->next != NULL) {
            curr = curr->next;
        }
        curr->next = node;
    }

    printf("Record added with Roll No. %d.\n", node->rollno);
}
