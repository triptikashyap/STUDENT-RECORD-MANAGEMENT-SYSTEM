#include "student.h"

void print_header(void) {
    printf("-----------------------------------------------------------\n");
    printf("%-10s %-32s %12s\n", "Roll No.", "Name", "Percentage");
    printf("-----------------------------------------------------------\n");
}

void print_row(const struct student *s) {
    if (s == NULL) {
        return;
    }
    printf("%-10d %-32s %11.2f\n", s->rollno, s->name, s->percentage);
}

void show_records(const struct student *head) {
    if (head == NULL) {
        printf("No student records available.\n");
        return;
    }

    print_header();
    const struct student *curr = head;
    while (curr != NULL) {
        print_row(curr);
        curr = curr->next;
    }
    printf("-----------------------------------------------------------\n");
}
