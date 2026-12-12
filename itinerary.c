#include <stdio.h>
#include <string.h>

#define MAX_STOPS 50

struct Stop {
    char name[40];
    int  day;        /* day number of the trip */
    int  start;      /* minutes from midnight  */
    int  end;
    float cost;
};

struct Stop stops[MAX_STOPS];
int count = 0;

int to_min(int h, int m) { return h * 60 + m; }

void add_stop(char *name, int day, int sh, int sm, int eh, int em, float cost) {
    struct Stop *s = &stops[count++];
    strncpy(s->name, name, sizeof(s->name) - 1);
    s->name[sizeof(s->name) - 1] = '\0';
    s->day = day;  s->start = to_min(sh, sm);
    s->end = to_min(eh, em);  s->cost = cost;
}

/* sort by day, then by start time */
void sort_stops(void) {
    for (int i = 0; i < count - 1; i++)
        for (int j = 0; j < count - i - 1; j++) {
            struct Stop a = stops[j], b = stops[j + 1];
            if (a.day > b.day || (a.day == b.day && a.start > b.start)) {
                stops[j] = b;  stops[j + 1] = a;
            }
        }
}

void show_plan(void) {
    int day = 0;
    float total = 0, day_cost = 0;
    sort_stops();
    for (int i = 0; i < count; i++) {
        if (stops[i].day != day) {
            if (day) printf("  Day %d cost: Rs %.2f\n", day, day_cost);
            day = stops[i].day;  day_cost = 0;
            printf("\n--- Day %d ---\n", day);
        }
        printf("  %02d:%02d-%02d:%02d  %-18s Rs %.2f\n",
               stops[i].start / 60, stops[i].start % 60,
               stops[i].end / 60, stops[i].end % 60,
               stops[i].name, stops[i].cost);
        day_cost += stops[i].cost;  total += stops[i].cost;
    }
    if (day) printf("  Day %d cost: Rs %.2f\n", day, day_cost);
    printf("\nTOTAL TRIP COST: Rs %.2f\n", total);
}

/* level up: warn when two stops on the same day overlap */
void check_overlaps(void) {
    for (int i = 0; i < count; i++)
        for (int j = i + 1; j < count; j++)
            if (stops[i].day == stops[j].day &&
                stops[i].start < stops[j].end &&
                stops[j].start < stops[i].end)
                printf("WARNING: '%s' overlaps '%s' on Day %d\n",
                       stops[i].name, stops[j].name, stops[i].day);
}

/* ---------- input helpers ---------- */

/* read a line and strip the trailing newline; returns 0 on EOF */
int read_line(char *buf, int size) {
    if (!fgets(buf, size, stdin)) return 0;
    buf[strcspn(buf, "\n")] = '\0';
    return 1;
}

int read_int(const char *prompt, int min, int max) {
    char line[100];
    int value;
    while (1) {
        printf("%s", prompt);
        if (!read_line(line, sizeof(line))) return min;
        if (sscanf(line, "%d", &value) == 1 && value >= min && value <= max)
            return value;
        printf("  Invalid input. Enter a number between %d and %d.\n", min, max);
    }
}

float read_float(const char *prompt) {
    char line[100];
    float value;
    while (1) {
        printf("%s", prompt);
        if (!read_line(line, sizeof(line))) return 0;
        if (sscanf(line, "%f", &value) == 1 && value >= 0)
            return value;
        printf("  Invalid input. Enter a non-negative amount.\n");
    }
}

/* read a time in HH:MM (24-hour) format */
void read_time(const char *prompt, int *h, int *m) {
    char line[100];
    while (1) {
        printf("%s", prompt);
        if (!read_line(line, sizeof(line))) { *h = 0; *m = 0; return; }
        if (sscanf(line, "%d:%d", h, m) == 2 &&
            *h >= 0 && *h <= 23 && *m >= 0 && *m <= 59)
            return;
        printf("  Invalid time. Use HH:MM in 24-hour format (e.g. 09:30).\n");
    }
}

int main() {
    char trip[60], name[40];
    int n, day, sh, sm, eh, em;
    float cost;

    printf("Enter trip name: ");
    if (!read_line(trip, sizeof(trip)) || trip[0] == '\0')
        strcpy(trip, "My Trip");

    n = read_int("How many stops do you want to add? ", 1, MAX_STOPS);

    for (int i = 0; i < n; i++) {
        printf("\n--- Stop %d of %d ---\n", i + 1, n);

        printf("Stop name: ");
        if (!read_line(name, sizeof(name)) || name[0] == '\0')
            strcpy(name, "Unnamed Stop");

        day = read_int("Day number: ", 1, 365);

        while (1) {
            read_time("Start time (HH:MM): ", &sh, &sm);
            read_time("End time   (HH:MM): ", &eh, &em);
            if (to_min(eh, em) > to_min(sh, sm)) break;
            printf("  End time must be after start time. Try again.\n");
        }

        cost = read_float("Cost (Rs): ");
        add_stop(name, day, sh, sm, eh, em, cost);
    }

    printf("\nTrip: %s\n", trip);
    show_plan();
    printf("\n");
    check_overlaps();
    return 0;
}
