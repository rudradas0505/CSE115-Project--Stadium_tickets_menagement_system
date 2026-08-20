#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_TIMES        3
#define SEATS_PER_TYPE    5
#define NUM_TYPES         5   /* Regular, Premium, VIP, Front Row, Back Row */
#define MAX_MATCHES       3
#define NUM_CATEGORIES    3

/* Ticket type names and their seat-letter prefixes, in fixed order */
const char *TYPE_NAMES[NUM_TYPES]   = {"Regular", "Premium", "VIP", "Front Row", "Back Row"};
const char  TYPE_LETTERS[NUM_TYPES] = {'A', 'B', 'C', 'D', 'E'};

/* ---------- STRUCTS ---------- */
struct Match {
    int id;
    char name[100];
    char date[20];
    char times[MAX_TIMES][10];
    int timeCount;

    float prices[NUM_TYPES];                 /* indexed same order as TYPE_NAMES  */
    int seatBooked[NUM_TYPES][SEATS_PER_TYPE]; /* 0 = free, 1 = booked              */
};

struct Category {
    char name[20];       /* "Football", "Cricket", "Concert" */
    char emoji[10];
    struct Match matches[MAX_MATCHES];
    int matchCount;
};

/* ---------- Prototypes ---------- */
void customerMenu(struct Category categories[], int catCount);
void viewEvents(struct Category categories[], int catCount);
void buyTicket(struct Category categories[], int catCount);

int  selectCategory(struct Category categories[], int catCount);
int  selectMatch(struct Category *cat);
int  selectTime(struct Match *m);
void selectSeatAndBuy(struct Match *m, const char *catName, const char *timeStr);

void setupData(struct Category categories[]);

int main() {
    struct Category categories[NUM_CATEGORIES];
    setupData(categories);

    printf("========================================\n");
    printf("      ROYAL STADIUM\n");
    printf("========================================\n\n");

    customerMenu(categories, NUM_CATEGORIES);

    printf("Thank you for using Stadium Management. Goodbye!\n");
    return 0;
}

/* ================= CUSTOMER MENU (top level, loops until Exit) ================= */
void customerMenu(struct Category categories[], int catCount) {
    int choice;
    do {
        printf("========== CUSTOMER MENU ==========\n");
        printf("1. View Events\n");
        printf("2. Buy Ticket\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        printf("\n");

        switch (choice) {
            case 1: viewEvents(categories, catCount); break;
            case 2: buyTicket(categories, catCount);  break;
            case 3: break; /* exit loop */
            default: printf("Invalid choice, try again.\n\n");
        }
    } while (choice != 3);
}

/* ================= VIEW EVENTS — read only, never leads anywhere ================= */
void viewEvents(struct Category categories[], int catCount) {
    for (int c = 0; c < catCount; c++) {
        printf("========== %s %s ==========\n", categories[c].emoji, categories[c].name);
        for (int m = 0; m < categories[c].matchCount; m++) {
            struct Match *match = &categories[c].matches[m];
            printf("%d. %s | Date: %s | Times: ", m + 1, match->name, match->date);
            for (int t = 0; t < match->timeCount; t++) {
                printf("%s%s", match->times[t], (t < match->timeCount - 1) ? ", " : "");
            }
            printf("\n");
        }
        printf("\n");
    }
}

/* ================= BUY TICKET — the full drill-down flow ================= */
void buyTicket(struct Category categories[], int catCount) {
    int catIdx = selectCategory(categories, catCount);
    if (catIdx == -1) { printf("Invalid category.\n\n"); return; }

    int matchIdx = selectMatch(&categories[catIdx]);
    if (matchIdx == -1) { printf("Invalid match.\n\n"); return; }

    struct Match *match = &categories[catIdx].matches[matchIdx];

    int timeIdx = selectTime(match);
    if (timeIdx == -1) { printf("Invalid time.\n\n"); return; }

    selectSeatAndBuy(match, categories[catIdx].name, match->times[timeIdx]);
    /* After this returns, we fall straight back into customerMenu() — never
       back into "View Events / Buy Ticket / Exit" mid-flow. */
}

/* ---------- Step 1: category ---------- */
int selectCategory(struct Category categories[], int catCount) {
    printf("========== SELECT CATEGORY ==========\n");
    for (int i = 0; i < catCount; i++) {
        printf("%d. %s %s\n", i + 1, categories[i].emoji, categories[i].name);
    }
    printf("Enter choice: ");
    int choice;
    scanf("%d", &choice);
    printf("\n");

    if (choice < 1 || choice > catCount) return -1;
    return choice - 1;
}

/* ---------- Step 2: match within category ---------- */
int selectMatch(struct Category *cat) {
    printf("========== %s MATCHES ==========\n", cat->name);
    for (int i = 0; i < cat->matchCount; i++) {
        printf("%d. %s\n   Date: %s\n\n", i + 1, cat->matches[i].name, cat->matches[i].date);
    }
    printf("Enter match choice: ");
    int choice;
    scanf("%d", &choice);
    printf("\n");

    if (choice < 1 || choice > cat->matchCount) return -1;
    return choice - 1;
}

/* ---------- Step 3: time slot ---------- */
int selectTime(struct Match *m) {
    printf("========== MATCH DETAILS ==========\n");
    printf("%s\n", m->name);
    printf("Date: %s\n\n", m->date);
    printf("Available Times:\n");
    for (int i = 0; i < m->timeCount; i++) {
        printf("%d. %s\n", i + 1, m->times[i]);
    }
    printf("Enter time choice: ");
    int choice;
    scanf("%d", &choice);
    printf("\n");

    if (choice < 1 || choice > m->timeCount) return -1;
    return choice - 1;
}

/* ---------- Step 4: seat (ticket type is derived from the seat letter) ---------- */
void selectSeatAndBuy(struct Match *m, const char *catName, const char *timeStr) {
    printf("========== SEAT SELECTION ==========\n\n");
    printf("Available Seats:\n\n");

    for (int t = 0; t < NUM_TYPES; t++) {
        printf("%s (%.0f Tk):\n", TYPE_NAMES[t], m->prices[t]);
        for (int s = 0; s < SEATS_PER_TYPE; s++) {
            if (!m->seatBooked[t][s]) {
                printf("%c%d ", TYPE_LETTERS[t], s + 1);
            }
        }
        printf("\n\n");
    }

    char seatInput[10];
    printf("Enter seat (e.g. C3): ");
    scanf("%s", seatInput);
    printf("\n");

    char letter = toupper(seatInput[0]);
    int number = atoi(seatInput + 1);

    int typeIdx = -1;
    for (int t = 0; t < NUM_TYPES; t++) {
        if (TYPE_LETTERS[t] == letter) { typeIdx = t; break; }
    }

    if (typeIdx == -1 || number < 1 || number > SEATS_PER_TYPE) {
        printf("Invalid seat code. Returning to menu.\n\n");
        return;
    }
    if (m->seatBooked[typeIdx][number - 1]) {
        printf("Sorry, that seat is already booked. Returning to menu.\n\n");
        return;
    }

    float price = m->prices[typeIdx];

    printf("========== ORDER SUMMARY ==========\n");
    printf("Category    : %s\n", catName);
    printf("Match       : %s\n", m->name);
    printf("Date        : %s\n", m->date);
    printf("Time        : %s\n", timeStr);
    printf("Seat        : %s\n", seatInput);
    printf("Ticket Type : %s\n", TYPE_NAMES[typeIdx]);
    printf("Price       : %.2f Tk\n", price);
    printf("------------------------------------\n");
    printf("1. Confirm\n");
    printf("2. Cancel\n");
    printf("Confirm Purchase? ");

    int confirm;
    scanf("%d", &confirm);
    printf("\n");

    if (confirm == 1) {
        m->seatBooked[typeIdx][number - 1] = 1; /* lock the seat only now */
        printf("Booking confirmed! Enjoy the event.\n\n");
    } else {
        printf("Booking cancelled.\n\n");
    }
}

/* ================= Hardcoded sample data (Admin will replace this in Stage 4) ================= */
void setupData(struct Category categories[]) {
    /* ---- Football ---- */
    strcpy(categories[0].name, "Football");
    strcpy(categories[0].emoji, "");
    categories[0].matchCount = 3;

    strcpy(categories[0].matches[0].name, "Bangladesh vs India");
    strcpy(categories[0].matches[0].date, "25 August 2026");
    categories[0].matches[0].timeCount = 2;
    strcpy(categories[0].matches[0].times[0], "3:00 PM");
    strcpy(categories[0].matches[0].times[1], "7:00 PM");

    strcpy(categories[0].matches[1].name, "Brazil vs Argentina");
    strcpy(categories[0].matches[1].date, "28 August 2026");
    categories[0].matches[1].timeCount = 1;
    strcpy(categories[0].matches[1].times[0], "6:00 PM");

    strcpy(categories[0].matches[2].name, "Spain vs France");
    strcpy(categories[0].matches[2].date, "30 August 2026");
    categories[0].matches[2].timeCount = 2;
    strcpy(categories[0].matches[2].times[0], "5:00 PM");
    strcpy(categories[0].matches[2].times[1], "8:00 PM");

    /* ---- Cricket ---- */
    strcpy(categories[1].name, "Cricket");
    strcpy(categories[1].emoji, "");
    categories[1].matchCount = 3;

    strcpy(categories[1].matches[0].name, "Bangladesh vs Pakistan");
    strcpy(categories[1].matches[0].date, "22 August 2026");
    categories[1].matches[0].timeCount = 1;
    strcpy(categories[1].matches[0].times[0], "6:30 PM");

    strcpy(categories[1].matches[1].name, "India vs Australia");
    strcpy(categories[1].matches[1].date, "26 August 2026");
    categories[1].matches[1].timeCount = 2;
    strcpy(categories[1].matches[1].times[0], "2:00 PM");
    strcpy(categories[1].matches[1].times[1], "7:00 PM");

    strcpy(categories[1].matches[2].name, "England vs South Africa");
    strcpy(categories[1].matches[2].date, "29 August 2026");
    categories[1].matches[2].timeCount = 1;
    strcpy(categories[1].matches[2].times[0], "1:00 PM");

    /* ---- Concert ---- */
    strcpy(categories[2].name, "Concert");
    strcpy(categories[2].emoji, "");
    categories[2].matchCount = 2;

    strcpy(categories[2].matches[0].name, "Summer Music Fest");
    strcpy(categories[2].matches[0].date, "30 August 2026");
    categories[2].matches[0].timeCount = 1;
    strcpy(categories[2].matches[0].times[0], "7:00 PM");

    strcpy(categories[2].matches[1].name, "Rock Night Live");
    strcpy(categories[2].matches[1].date, "31 August 2026");
    categories[2].matches[1].timeCount = 2;
    strcpy(categories[2].matches[1].times[0], "6:00 PM");
    strcpy(categories[2].matches[1].times[1], "9:00 PM");

    /* ---- Prices per category (Regular, Premium, VIP, Front Row, Back Row) ---- */
    float footballPrices[NUM_TYPES] = {500, 1000, 2000, 3000, 700};
    float cricketPrices[NUM_TYPES]  = {600, 1200, 2500, 3500, 800};
    float concertPrices[NUM_TYPES]  = {800, 1500, 3000, 4500, 1000};

    for (int m = 0; m < categories[0].matchCount; m++)
        for (int t = 0; t < NUM_TYPES; t++)
            categories[0].matches[m].prices[t] = footballPrices[t];

    for (int m = 0; m < categories[1].matchCount; m++)
        for (int t = 0; t < NUM_TYPES; t++)
            categories[1].matches[m].prices[t] = cricketPrices[t];

    for (int m = 0; m < categories[2].matchCount; m++)
        for (int t = 0; t < NUM_TYPES; t++)
            categories[2].matches[m].prices[t] = concertPrices[t];

    /* Assign each match an id, numbered fresh (1, 2, 3...) within its OWN category —
       this was previously left unset, which is why you saw garbage numbers earlier. */
    for (int c = 0; c < NUM_CATEGORIES; c++)
        for (int m = 0; m < categories[c].matchCount; m++)
            categories[c].matches[m].id = m + 1;

    /* All seats start unbooked (0) — the struct's global storage is zero-initialized,
       but we clear explicitly to be safe/clear for beginners. */
    for (int c = 0; c < NUM_CATEGORIES; c++)
        for (int m = 0; m < categories[c].matchCount; m++)
            for (int t = 0; t < NUM_TYPES; t++)
                for (int s = 0; s < SEATS_PER_TYPE; s++)
                    categories[c].matches[m].seatBooked[t][s] = 0;
}

