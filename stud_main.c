#include <ctype.h>
#include <string.h>
#include "student.h"

void clear_buffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

int read_int(const char *prompt, int *val) {
    char line[128];
    char extra;
    printf("%s", prompt);
    if (fgets(line, sizeof(line), stdin) == NULL) {
        return 0;
    }
    return sscanf(line, " %d %c", val, &extra) == 1;
}

int read_float(const char *prompt, float *val) {
    char line[128];
    char extra;
    printf("%s", prompt);
    if (fgets(line, sizeof(line), stdin) == NULL) {
        return 0;
    }
    return sscanf(line, " %f %c", val, &extra) == 1;
}

int read_name(const char *prompt, char *out, size_t size) {
    char buf[256];
    printf("%s", prompt);
    if (fgets(buf, sizeof(buf), stdin) == NULL) {
        return 0;
    }
    buf[strcspn(buf, "\r\n")] = '\0';

    const char *start = buf;
    while (*start && isspace((unsigned char)*start)) {
        start++;
    }
    size_t len = strlen(start);
    while (len > 0 && isspace((unsigned char)start[len - 1])) {
        len--;
    }
    if (len == 0) {
        return 0;
    }
    if (len >= size) {
        len = size - 1;
    }
    memcpy(out, start, len);
    out[len] = '\0';
    return 1;
}

int same_text(const char *a, const char *b) {
    if (a == NULL || b == NULL) {
        return 0;
    }
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return 0;
        }
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
}

static void split_nodes(struct student *src, struct student **front, struct student **back) {
    if (src == NULL || src->next == NULL) {
        *front = src;
        *back = NULL;
        return;
    }
    struct student *slow = src;
    struct student *fast = src->next;
    while (fast != NULL) {
        fast = fast->next;
        if (fast != NULL) {
            slow = slow->next;
            fast = fast->next;
        }
    }
    *front = src;
    *back = slow->next;
    slow->next = NULL;
}

static int before_node(const struct student *a, const struct student *b, int by_pct) {
    if (by_pct) {
        if (a->percentage != b->percentage) {
            return a->percentage > b->percentage;
        }
        return a->rollno < b->rollno;
    } else {
        int cmp = strcmp(a->name, b->name);
        if (cmp != 0) {
            return cmp < 0;
        }
        return a->rollno < b->rollno;
    }
}

static struct student *merge_sorted(struct student *a, struct student *b, int by_pct) {
    if (a == NULL) return b;
    if (b == NULL) return a;

    if (before_node(a, b, by_pct)) {
        a->next = merge_sorted(a->next, b, by_pct);
        return a;
    } else {
        b->next = merge_sorted(a, b->next, by_pct);
        return b;
    }
}

static void sort_list(struct student **head_ref, int by_pct) {
    if (head_ref == NULL || *head_ref == NULL || (*head_ref)->next == NULL) {
        return;
    }
    struct student *a = NULL;
    struct student *b = NULL;
    split_nodes(*head_ref, &a, &b);
    sort_list(&a, by_pct);
    sort_list(&b, by_pct);
    *head_ref = merge_sorted(a, b, by_pct);
}

void sort_records_menu(struct student **head) {
    if (head == NULL || *head == NULL) {
        printf("No student records available to sort.\n");
        return;
    }

    char ch = 0;
    printf("\nN/n : Sort with name\n");
    printf("P/p : Sort with percentage\n");
    printf("Enter choice: ");
    if (scanf(" %c", &ch) != 1) {
        clear_buffer();
        printf("Invalid input.\n");
        return;
    }
    clear_buffer();

    if (ch == 'N' || ch == 'n') {
        sort_list(head, 0);
        printf("Sorted alphabetically by name.\n");
    } else if (ch == 'P' || ch == 'p') {
        sort_list(head, 1);
        printf("Sorted by percentage (highest first).\n");
    } else {
        printf("Invalid sort option.\n");
    }
}

void reverse_records(struct student **head) {
    if (head == NULL || *head == NULL) {
        printf("No student records available to reverse.\n");
        return;
    }

    struct student *prev = NULL;
    struct student *curr = *head;
    struct student *next = NULL;

    while (curr != NULL) {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    *head = prev;
    printf("List reversed successfully.\n");
}

static void show_menu(void) {
    printf("\n******** STUDENT RECORD MENU ********\n");
    printf("a/A : Add new record\n");
    printf("d/D : Delete a record\n");
    printf("s/S : Show the list\n");
    printf("m/M : Modify a record\n");
    printf("v/V : Save records\n");
    printf("e/E : Exit\n");
    printf("t/T : Sort the list\n");
    printf("l/L : Delete all the records\n");
    printf("r/R : Reverse the list\n");
    printf("Enter your choice: ");
}

static int exit_program(struct student **head) {
    char ch = 0;
    printf("\nS/s : Save and exit\n");
    printf("E/e : Exit without saving\n");
    printf("Enter choice: ");
    if (scanf(" %c", &ch) != 1) {
        clear_buffer();
        printf("Invalid option.\n");
        return 0;
    }
    clear_buffer();

    if (ch == 'S' || ch == 's') {
        save_records(*head, DATA_FILE);
        free_all_records(head);
        printf("Memory freed. Exiting.\n");
        return 1;
    } else if (ch == 'E' || ch == 'e') {
        free_all_records(head);
        printf("Exited without saving. Memory freed.\n");
        return 1;
    } else {
        printf("Invalid option.\n");
        return 0;
    }
}

int main(void) {
    struct student *head = NULL;
    int loaded = load_records(&head, DATA_FILE);
    if (loaded > 0) {
        printf("Loaded %d record(s) from %s.\n", loaded, DATA_FILE);
    }

    char choice = 0;
    while (1) {
        show_menu();
        if (scanf(" %c", &choice) != 1) {
            clear_buffer();
            printf("Invalid input.\n");
            continue;
        }
        clear_buffer();

        switch (choice) {
            case 'a': case 'A': add_record(&head); break;
            case 'd': case 'D': delete_record_menu(&head); break;
            case 's': case 'S': show_records(head); break;
            case 'm': case 'M': modify_record_menu(head); break;
            case 'v': case 'V': save_records(head, DATA_FILE); break;
            case 't': case 'T': sort_records_menu(&head); break;
            case 'l': case 'L':
                free_all_records(&head);
                printf("All records deleted from memory.\n");
                break;
            case 'r': case 'R': reverse_records(&head); break;
            case 'e': case 'E':
                if (exit_program(&head)) {
                    return 0;
                }
                break;
            default:
                printf("Invalid choice '%c'.\n", choice);
                break;
        }
    }
}
