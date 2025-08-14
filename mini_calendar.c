#include <stdio.h>
#include <stdbool.h>

// Funktion: prüft, ob Jahr ein Schaltjahr ist
bool is_leap_year(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

// Tage je Monat (Index 1 = Januar)
int days_in_month[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

void add_days_to_date(int *mm, int *dd, int *yy, int days_left_to_add) {
    int days_left_in_month;

    while (days_left_to_add > 0) {
        days_left_in_month = days_in_month[*mm] - *dd;
        
        // Wenn Februar in einem Schaltjahr
        if (*mm == 2 && is_leap_year(*yy)) {
            days_left_in_month++;
        }

        if (days_left_to_add > days_left_in_month) {
            days_left_to_add -= (days_left_in_month + 1);
            *dd = 1;
            if (*mm == 12) {
                *yy += 1;
                *mm = 1;
            } else {
                *mm += 1;
            }
        } else {
            *dd += days_left_to_add;
            days_left_to_add = 0;
        }
    }
}

int main() {
    int mm, dd, yy, days_to_add;

    printf("Enter a date (mm dd yyyy) and number of days to add: ");
    scanf("%d %d %d %d", &mm, &dd, &yy, &days_to_add);

    add_days_to_date(&mm, &dd, &yy, days_to_add);

    printf("New date: %02d %02d %04d\n", mm, dd, yy);

    return 0;
}
