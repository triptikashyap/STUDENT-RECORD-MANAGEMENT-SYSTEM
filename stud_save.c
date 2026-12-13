#include <string.h>
#include "student.h"

struct file_student {
    int rollno;
    char name[NAME_LEN];
    float percentage;
};

int load_records(struct student **head, const char *filename) {
    if (head == NULL || filename == NULL) {
        return 0;
    }

    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        *head = NULL;
        return 0;
    }

    free_all_records(head);

    struct file_student rec;
    struct student *tail = NULL;
    int count = 0;

    while (fread(&rec, sizeof(rec), 1, fp) == 1) {
        struct student *node = (struct student *)malloc(sizeof(struct student));
        if (node == NULL) {
            fclose(fp);
            free_all_records(head);
            return -1;
        }
        node->rollno = rec.rollno;
        strncpy(node->name, rec.name, NAME_LEN - 1);
        node->name[NAME_LEN - 1] = '\0';
        node->percentage = rec.percentage;
        node->next = NULL;

        if (*head == NULL) {
            *head = node;
            tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
        count++;
    }

    fclose(fp);
    return count;
}

int save_records(const struct student *head, const char *filename) {
    if (filename == NULL) {
        return 0;
    }

    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Unable to open %s for writing.\n", filename);
        return 0;
    }

    const struct student *curr = head;
    int count = 0;

    while (curr != NULL) {
        struct file_student rec;
        memset(&rec, 0, sizeof(rec));
        rec.rollno = curr->rollno;
        strncpy(rec.name, curr->name, NAME_LEN - 1);
        rec.percentage = curr->percentage;

        if (fwrite(&rec, sizeof(rec), 1, fp) != 1) {
            fclose(fp);
            return 0;
        }
        count++;
        curr = curr->next;
    }

    fclose(fp);
    printf("Saved %d record(s) to %s.\n", count, filename);
    return 1;
}
