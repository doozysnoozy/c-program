#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct date {
    int year;
    int month;
    int day;
};

struct student {
    int number;
    char name[10];
    double grade;
    struct date *birthday;
    struct student *next;
};

struct student *create_student(int number, const char *name,
                               double grade, int year, int month, int day) {
    struct student *s = malloc(sizeof(struct student));

    if (s == NULL) {
        exit(1);
    }

    s->birthday = malloc(sizeof(struct date));

    if (s->birthday == NULL) {
        free(s);
        exit(1);
    }

    s->number = number;
    snprintf(s->name, sizeof(s->name), "%s", name);
    s->grade = grade;

    s->birthday->year = year;
    s->birthday->month = month;
    s->birthday->day = day;

    s->next = NULL;

    return s;
}

int main(void) {
    struct student *head;
    struct student *second;
    struct student *third;
    struct student *fourth;
    struct student *p;
    struct student *best;

    int number;
    char name[10];
    double grade;
    int year, month, day;
    double total = 0.0;
    double average;
    int i = 1;

    head = create_student(20261111, "Park", 3.42, 2005, 3, 15);
    second = create_student(20262222, "Kim", 4.31, 2004, 11, 2);
    third = create_student(20263333, "Lee", 2.98, 2006, 7, 21);

    if (scanf("%d %9s %lf", &number, name, &grade) != 3 ||
        scanf("%d %d %d", &year, &month, &day) != 3) {
        fprintf(stderr, "Invalid input.\n");
        p = head;
        while (p != NULL) {
            struct student *next = p->next;
            free(p->birthday);
            free(p);
            p = next;
        }
        return 1;
    }

    fourth = create_student(number, name, grade, year, month, day);

    head->next = second;
    second->next = third;
    third->next = fourth;
    fourth->next = NULL;

    best = head;

    for (p = head; p != NULL; p = p->next) {
        printf("Student %d: %d %s %.2f %04d-%02d-%02d\n",
               i,
               p->number,
               p->name,
               p->grade,
               p->birthday->year,
               p->birthday->month,
               p->birthday->day);

        total += p->grade;

        if (p->grade > best->grade) {
            best = p;
        }

        i++;
    }

    average = total / 4.0;

    printf("Total: %.2f\n", total);
    printf("Average: %.2f\n", average);
    printf("Best: %s\n", best->name);

    p = head;

    while (p != NULL) {
        struct student *next = p->next;

        free(p->birthday);
        free(p);

        p = next;
    }

    return 0;
}
