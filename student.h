#ifndef STUDENT_H
#define STUDENT_H

#include <stdio.h>
#include <stdlib.h>

#define NAME_LEN 50
#define DATA_FILE "student.dat"

struct student {
    int rollno;
    char name[NAME_LEN];
    float percentage;
    struct student *next;
};

/* Input & table helpers */
void clear_buffer(void);
int read_int(const char *prompt, int *val);
int read_float(const char *prompt, float *val);
int read_name(const char *prompt, char *out, size_t size);
int same_text(const char *a, const char *b);
void print_header(void);
void print_row(const struct student *s);

/* Core operations */
int next_roll_number(const struct student *head);
void add_record(struct student **head);
void delete_record_menu(struct student **head);
int delete_by_roll(struct student **head, int rollno, int silent);
void free_all_records(struct student **head);
void show_records(const struct student *head);
void modify_record_menu(struct student *head);
void sort_records_menu(struct student **head);
void reverse_records(struct student **head);
int load_records(struct student **head, const char *filename);
int save_records(const struct student *head, const char *filename);

#endif
