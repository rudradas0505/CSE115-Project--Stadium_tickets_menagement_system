#include <stdio.h>
#include <string.h>

#define MAX_TIMES        3
#define NUM_TYPES         5   /* Regular, Premium, VIP, Front Row, Back Row */
#define MAX_MATCHES       3
#define NUM_CATEGORIES    3
#define ADMIN_PASSWORD    "admin123"

/* Ticket type names, in fixed order */
const char *TYPE_NAMES[NUM_TYPES] = {"Regular", "Premium", "VIP", "Front Row", "Back Row"};

/* ---------- STRUCTS ---------- */
struct Match {
    int id;
    char name[100];
    char date[20];
    char times[MAX_TIMES][10];
    int timeCount;

    float prices[NUM_TYPES];    /* indexed same order as TYPE_NAMES         */
    int available[NUM_TYPES];   /* how many of that ticket type are left    */
    int sold[NUM_TYPES];        /* how many of that ticket type sold so far */
};

struct Category {
    char name[20];       /* "Football", "Cricket", "Concert" */
    struct Match matches[MAX_MATCHES];
    int matchCount;
};

/* ---------- Prototypes ---------- */
void mainMenu(struct Category categories[]);

/* Admin side */
void adminLogin(struct Category categories[]);
void adminMenu(struct Category categories[]);
void addEvent(struct Category categories[]);
void updateEvent(struct Category categories[]);
void deleteEvent(struct Category categories[]);
void viewSales(struct Category categories[]);
void viewAvailableSeats(struct Category categories[]);

/* Customer side */
void customerMenu(struct Category categories[]);
void viewEvents(struct Category categories[]);
void buyTicket(struct Category categories[]);
int  selectCategory(struct Category categories[]);
int  selectMatch(struct Category *cat);
int  selectTime(struct Match *m);
void selectTicketTypeAndBuy(struct Match *m, const char *catName, const char *timeStr);

/* Shared helpers */
int  reNumberIds(struct Category *cat); /* keeps match ids 1,2,3... after add/delete */
void setupData(struct Category categories[]);

int main() {
    struct Category categories[NUM_CATEGORIES];
    setupData(categories);

    printf("========================================\n");
    printf("      SPORTS STADIUM MANAGEMENT\n");
    printf("========================================\n\n");

    mainMenu(categories);

    printf("Thank you for using Stadium Management. Goodbye!\n");
    return 0;
}

/* ================= MAIN MENU ================= */
void mainMenu(struct Category categories[]) {
    int choice;
    do {
        printf("========================================\n");
        printf("      SPORTS STADIUM MANAGEMENT\n");
        printf("========================================\n");
        printf("1. Admin\n");
        printf("2. Customer\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        printf("\n");

        switch (choice) {
            case 1: adminLogin(categories);   break;
            case 2: customerMenu(categories); break;
            case 3: break; /* exit loop */
            default: printf("Invalid choice, try again.\n\n");
        }
    } while (choice != 3);
}

/* ================================================================
   ADMIN SIDE
   ================================================================ */

void adminLogin(struct Category categories[]) {
    char password[30];
    int attempts = 3;

    printf("========== ADMIN LOGIN ==========\n");
    while (attempts > 0) {
        printf("Enter Admin Password: ");
        scanf("%s", password);

        if (strcmp(password, ADMIN_PASSWORD) == 0) {
            printf("\nLogin successful.\n\n");
            adminMenu(categories);
            return;
        }

        attempts--;
        if (attempts > 0) {
            printf("Incorrect password. %d attempt(s) left.\n\n", attempts);
        }
    }
    printf("\nToo many failed attempts. Returning to main menu.\n\n");
}

void adminMenu(struct Category categories[]) {
    int choice;
    do {
        printf("========== ADMIN PANEL ==========\n");
        printf("1. Add Event\n");
        printf("2. View Events\n");
        printf("3. Update Event\n");
        printf("4. Delete Event\n");
        printf("5. View Ticket Sales\n");
        printf("6. View Available Seats\n");
        printf("7. Logout\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        printf("\n");

        switch (choice) {
            case 1: addEvent(categories);           break;
            case 2: viewEvents(categories);          break;
            case 3: updateEvent(categories);         break;
            case 4: deleteEvent(categories);         break;
            case 5: viewSales(categories);           break;
            case 6: viewAvailableSeats(categories);  break;
            case 7: printf("Logging out...\n\n");    break;
            default: printf("Invalid choice, try again.\n\n");
        }
    } while (choice != 7);
}

/* ---------- Add Event ---------- */
void addEvent(struct Category categories[]) {
    printf("========== ADD EVENT ==========\n");
    printf("Select Category:\n");
    for (int i = 0; i < NUM_CATEGORIES; i++) {
        printf("%d. %s\n", i + 1, categories[i].name);
    }
    printf("Enter choice: ");
    int catChoice;
    scanf("%d", &catChoice);
    printf("\n");

    if (catChoice < 1 || catChoice > NUM_CATEGORIES) {
        printf("Invalid category.\n\n");
        return;
    }
    struct Category *cat = &categories[catChoice - 1];

    if (cat->matchCount >= MAX_MATCHES) {
        printf("%s is full (max %d events). Delete one first.\n\n", cat->name, MAX_MATCHES);
        return;
    }

    struct Match *m = &cat->matches[cat->matchCount];

    printf("Event Name: ");
    scanf(" %99[^\n]", m->name);

    printf("Date (e.g. 25 August 2026): ");
    scanf(" %19[^\n]", m->date);

    printf("How many time slots? (max %d): ", MAX_TIMES);
    scanf("%d", &m->timeCount);
    if (m->timeCount < 1) m->timeCount = 1;
    if (m->timeCount > MAX_TIMES) m->timeCount = MAX_TIMES;

    for (int t = 0; t < m->timeCount; t++) {
        printf("Time slot %d (e.g. 7:00 PM): ", t + 1);
        scanf(" %9[^\n]", m->times[t]);
    }

    printf("\nEnter prices:\n");
    for (int t = 0; t < NUM_TYPES; t++) {
        printf("%s Price: ", TYPE_NAMES[t]);
        scanf("%f", &m->prices[t]);
    }

    printf("\nEnter total seats available for each type:\n");
    for (int t = 0; t < NUM_TYPES; t++) {
        printf("%s Seats: ", TYPE_NAMES[t]);
        scanf("%d", &m->available[t]);
        m->sold[t] = 0;
    }

    cat->matchCount++;
    reNumberIds(cat);

    printf("\nEvent added successfully to %s.\n\n", cat->name);
}

/* ---------- Update Event ---------- */
void updateEvent(struct Category categories[]) {
    int catIdx = selectCategory(categories);
    if (catIdx == -1) { printf("Invalid category.\n\n"); return; }

    int matchIdx = selectMatch(&categories[catIdx]);
    if (matchIdx == -1) { printf("Invalid event.\n\n"); return; }

    struct Match *m = &categories[catIdx].matches[matchIdx];

    printf("Updating: %s\n\n", m->name);
    printf("1. Name\n");
    printf("2. Date\n");
    printf("3. Prices\n");
    printf("4. Cancel\n");
    printf("What do you want to update? ");
    int field;
    scanf("%d", &field);
    printf("\n");

    switch (field) {
        case 1:
            printf("New Name: ");
            scanf(" %99[^\n]", m->name);
            printf("\nUpdated.\n\n");
            break;
        case 2:
            printf("New Date: ");
            scanf(" %19[^\n]", m->date);
            printf("\nUpdated.\n\n");
            break;
        case 3:
            for (int t = 0; t < NUM_TYPES; t++) {
                printf("New %s Price (was %.2f): ", TYPE_NAMES[t], m->prices[t]);
                scanf("%f", &m->prices[t]);
            }
            printf("\nUpdated.\n\n");
            break;
        case 4:
            printf("Cancelled.\n\n");
            break;
        default:
            printf("Invalid choice.\n\n");
    }
}

/* ---------- Delete Event ---------- */
void deleteEvent(struct Category categories[]) {
    int catIdx = selectCategory(categories);
    if (catIdx == -1) { printf("Invalid category.\n\n"); return; }

    struct Category *cat = &categories[catIdx];
    int matchIdx = selectMatch(cat);
    if (matchIdx == -1) { printf("Invalid event.\n\n"); return; }

    printf("Delete \"%s\"? 1 = Yes, 2 = No: ", cat->matches[matchIdx].name);
    int confirm;
    scanf("%d", &confirm);
    printf("\n");

    if (confirm != 1) {
        printf("Cancelled.\n\n");
        return;
    }

    /* shift everything after matchIdx one place left */
    for (int i = matchIdx; i < cat->matchCount - 1; i++) {
        cat->matches[i] = cat->matches[i + 1];
    }
    cat->matchCount--;
    reNumberIds(cat);

    printf("Event deleted.\n\n");
}

/* ---------- View Ticket Sales ---------- */
void viewSales(struct Category categories[]) {
    printf("========== TICKET SALES ==========\n");
    for (int c = 0; c < NUM_CATEGORIES; c++) {
        for (int m = 0; m < categories[c].matchCount; m++) {
            struct Match *match = &categories[c].matches[m];
            printf("[%s] %s\n", categories[c].name, match->name);

            int totalSoldForMatch = 0;
            float totalRevenue = 0;
            for (int t = 0; t < NUM_TYPES; t++) {
                printf("   %-10s sold: %-4d revenue: %.2f Tk\n",
                       TYPE_NAMES[t], match->sold[t], match->sold[t] * match->prices[t]);
                totalSoldForMatch += match->sold[t];
                totalRevenue += match->sold[t] * match->prices[t];
            }
            printf("   -> Total tickets sold: %d | Total revenue: %.2f Tk\n\n",
                   totalSoldForMatch, totalRevenue);
        }
    }
}

/* ---------- View Available Seats ---------- */
void viewAvailableSeats(struct Category categories[]) {
    printf("========== AVAILABLE SEATS ==========\n");
    for (int c = 0; c < NUM_CATEGORIES; c++) {
        for (int m = 0; m < categories[c].matchCount; m++) {
            struct Match *match = &categories[c].matches[m];
            printf("[%s] %s\n", categories[c].name, match->name);
            for (int t = 0; t < NUM_TYPES; t++) {
                printf("   %-10s available: %d\n", TYPE_NAMES[t], match->available[t]);
            }
            printf("\n");
        }
    }
}

/* ================================================================
   CUSTOMER SIDE
   ================================================================ */

void customerMenu(struct Category categories[]) {
    int choice;
    do {
        printf("========== CUSTOMER MENU ==========\n");
        printf("1. View Events\n");
        printf("2. Buy Ticket\n");
        printf("3. Logout\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        printf("\n");

        switch (choice) {
            case 1: viewEvents(categories); break;
            case 2: buyTicket(categories);  break;
            case 3: printf("Logging out...\n\n"); break;
            default: printf("Invalid choice, try again.\n\n");
        }
    } while (choice != 3);
}

/* ---------- View Events — read only ---------- */
void viewEvents(struct Category categories[]) {
    for (int c = 0; c < NUM_CATEGORIES; c++) {
        printf("========== %s ==========\n", categories[c].name);
        if (categories[c].matchCount == 0) {
            printf("(No events yet)\n\n");
            continue;
        }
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

/* ---------- Buy Ticket — full drill-down flow ---------- */
void buyTicket(struct Category categories[]) {
    int catIdx = selectCategory(categories);
    if (catIdx == -1) { printf("Invalid category.\n\n"); return; }

    if (categories[catIdx].matchCount == 0) {
        printf("No events available in %s yet.\n\n", categories[catIdx].name);
        return;
    }

    int matchIdx = selectMatch(&categories[catIdx]);
    if (matchIdx == -1) { printf("Invalid match.\n\n"); return; }

    struct Match *match = &categories[catIdx].matches[matchIdx];

    int timeIdx = selectTime(match);
    if (timeIdx == -1) { printf("Invalid time.\n\n"); return; }

    selectTicketTypeAndBuy(match, categories[catIdx].name, match->times[timeIdx]);
}

/* ---------- Step 1: category ---------- */
int selectCategory(struct Category categories[]) {
    printf("========== SELECT CATEGORY ==========\n");
    for (int i = 0; i < NUM_CATEGORIES; i++) {
        printf("%d. %s\n", i + 1, categories[i].name);
    }
    printf("Enter choice: ");
    int choice;
    scanf("%d", &choice);
    printf("\n");

    if (choice < 1 || choice > NUM_CATEGORIES) return -1;
    return choice - 1;
}

/* ---------- Step 2: match within category ---------- */
int selectMatch(struct Category *cat) {
    printf("========== %s EVENTS ==========\n", cat->name);
    for (int i = 0; i < cat->matchCount; i++) {
        printf("%d. %s\n   Date: %s\n\n", i + 1, cat->matches[i].name, cat->matches[i].date);
    }
    printf("Enter event choice: ");
    int choice;
    scanf("%d", &choice);
    printf("\n");

    if (choice < 1 || choice > cat->matchCount) return -1;
    return choice - 1;
}

/* ---------- Step 3: time slot ---------- */
int selectTime(struct Match *m) {
    printf("========== EVENT DETAILS ==========\n");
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

/* ---------- Step 4: ticket type + quantity (no individual seat numbers) ---------- */
void selectTicketTypeAndBuy(struct Match *m, const char *catName, const char *timeStr) {
    printf("========== TICKET TYPE ==========\n");
    for (int t = 0; t < NUM_TYPES; t++) {
        printf("%d. %-10s %.0f Tk   (%d left)\n", t + 1, TYPE_NAMES[t], m->prices[t], m->available[t]);
    }
    printf("Enter ticket type: ");
    int typeChoice;
    scanf("%d", &typeChoice);
    printf("\n");

    if (typeChoice < 1 || typeChoice > NUM_TYPES) {
        printf("Invalid ticket type. Returning to menu.\n\n");
        return;
    }
    int typeIdx = typeChoice - 1;

    printf("How many tickets? ");
    int quantity;
    scanf("%d", &quantity);
    printf("\n");

    if (quantity <= 0) {
        printf("Quantity must be at least 1.\n\n");
        return;
    }
    if (quantity > m->available[typeIdx]) {
        printf("Sorry, only %d %s tickets left.\n\n", m->available[typeIdx], TYPE_NAMES[typeIdx]);
        return;
    }

    float total = m->prices[typeIdx] * quantity;

    printf("========== ORDER SUMMARY ==========\n");
    printf("Category    : %s\n", catName);
    printf("Event       : %s\n", m->name);
    printf("Date        : %s\n", m->date);
    printf("Time        : %s\n", timeStr);
    printf("Ticket Type : %s\n", TYPE_NAMES[typeIdx]);
    printf("Quantity    : %d\n", quantity);
    printf("Total Price : %.2f Tk\n", total);
    printf("------------------------------------\n");
    printf("1. Confirm\n");
    printf("2. Cancel\n");
    printf("Confirm Purchase? ");

    int confirm;
    scanf("%d", &confirm);
    printf("\n");

    if (confirm == 1) {
        m->available[typeIdx] -= quantity;
        m->sold[typeIdx]      += quantity;
        printf("Booking confirmed! Enjoy the event.\n\n");
    } else {
        printf("Booking cancelled.\n\n");
    }
}

/* ================================================================
   SHARED HELPERS
   ================================================================ */

/* Keeps ids 1,2,3... in order after Add/Delete changes matchCount */
int reNumberIds(struct Category *cat) {
    for (int i = 0; i < cat->matchCount; i++) {
        cat->matches[i].id = i + 1;
    }
    return cat->matchCount;
}

/* ================= Starting sample data (Admin can add more on top of this) ================= */
void setupData(struct Category categories[]) {
    /* ---- Football ---- */
    strcpy(categories[0].name, "Football");
    categories[0].matchCount = 1;
    strcpy(categories[0].matches[0].name, "Bangladesh vs India");
    strcpy(categories[0].matches[0].date, "25 August 2026");
    categories[0].matches[0].timeCount = 2;
    strcpy(categories[0].matches[0].times[0], "3:00 PM");
    strcpy(categories[0].matches[0].times[1], "7:00 PM");

    /* ---- Cricket ---- */
    strcpy(categories[1].name, "Cricket");
    categories[1].matchCount = 1;
    strcpy(categories[1].matches[0].name, "Bangladesh vs Pakistan");
    strcpy(categories[1].matches[0].date, "22 August 2026");
    categories[1].matches[0].timeCount = 1;
    strcpy(categories[1].matches[0].times[0], "6:30 PM");

    /* ---- Concert ---- */
    strcpy(categories[2].name, "Concert");
    categories[2].matchCount = 1;
    strcpy(categories[2].matches[0].name, "Summer Music Fest");
    strcpy(categories[2].matches[0].date, "30 August 2026");
    categories[2].matches[0].timeCount = 1;
    strcpy(categories[2].matches[0].times[0], "7:00 PM");

    /* ---- Prices + starting stock, same pattern for all three starter events ---- */
    float footballPrices[NUM_TYPES] = {500, 1000, 2000, 3000, 700};
    float cricketPrices[NUM_TYPES]  = {600, 1200, 2500, 3500, 800};
    float concertPrices[NUM_TYPES]  = {800, 1500, 3000, 4500, 1000};
    int   startingStock[NUM_TYPES]  = {100, 60, 30, 20, 50};

    for (int t = 0; t < NUM_TYPES; t++) {
        categories[0].matches[0].prices[t]    = footballPrices[t];
        categories[0].matches[0].available[t] = startingStock[t];
        categories[0].matches[0].sold[t]      = 0;

        categories[1].matches[0].prices[t]    = cricketPrices[t];
        categories[1].matches[0].available[t] = startingStock[t];
        categories[1].matches[0].sold[t]      = 0;

        categories[2].matches[0].prices[t]    = concertPrices[t];
        categories[2].matches[0].available[t] = startingStock[t];
        categories[2].matches[0].sold[t]      = 0;
    }

    for (int c = 0; c < NUM_CATEGORIES; c++) {
        reNumberIds(&categories[c]);
    }
}
