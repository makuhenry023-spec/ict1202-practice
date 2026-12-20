#include <stdio.h>

#define GROUP_TAG "D-G18"
#define CASE_VERSION "Case 33, Version C"
#define CLIENT_NAME "A small events company"

#define MIN_GUESTS 1
#define MAX_GUESTS 200

#define RATE_SMALL_BASIC    20000
#define RATE_SMALL_STANDARD 25000
#define RATE_SMALL_PREMIUM  30000

#define RATE_MED_BASIC      35000
#define RATE_MED_STANDARD   40000
#define RATE_MED_PREMIUM    45000

#define RATE_LRG_BASIC      50000
#define RATE_LRG_STANDARD   55000
#define RATE_LRG_PREMIUM    60000

static void clear_input_buffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

int main(void) {
    int guests = 0;
    int menu_choice = 0;
    int receipt_no = 0;
    int rate_per_plate = 0;
    long long catering_cost = 0;
    const char *band_name = "";
    const char *menu_name = "";

    printf("@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
    printf("Event & Venue Hire Calculator | %s | %s\n", CASE_VERSION, GROUP_TAG);
    printf("Client: %s\n", CLIENT_NAME);
    printf("@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n\n");

    printf("ENTER NUMBER OF GUESTS (%d-%d): ", MIN_GUESTS, MAX_GUESTS);
    if (scanf("%d", &guests) != 1) {
        clear_input_buffer();
        printf("Error: guests must be a valid whole number.\n");
        return 1;
    }
    if (guests < MIN_GUESTS || guests > MAX_GUESTS) {
        printf("Error: guests (%d) is outside the allowed range %d-%d.\n",
               guests, MIN_GUESTS, MAX_GUESTS);
        return 1;
    }

    printf("Enter menu choice (1=Basic, 2=Standard, 3=Premium): ");
    if (scanf("%d", &menu_choice) != 1) {
        clear_input_buffer();
        printf("Error: menu choice must be a valid whole number.\n");
        return 1;
    }

    switch (menu_choice) {
        case 1: menu_name = "Basic";
        break;
        case 2: menu_name = "Standard";
        break;
        case 3: menu_name = "Premium";
        break;
        default:
            printf("Error: unknown menu choice (%d). Use 1, 2, or 3.\n", menu_choice);
            return 1;
    }

    printf("ENTER RECEIPT NUMBER (positive integer): ");
    if (scanf("%d", &receipt_no) != 1 || receipt_no <= 0) {
        clear_input_buffer();
        printf("Error: receipt number must be a positive whole number.\n");
        return 1;
    }

    if (guests <= 50) {
        band_name = "Small";
        rate_per_plate = (menu_choice == 1) ? RATE_SMALL_BASIC :
                         (menu_choice == 2) ? RATE_SMALL_STANDARD : RATE_SMALL_PREMIUM;
    } else if (guests <= 100) {
        band_name = "Medium";
        rate_per_plate = (menu_choice == 1) ? RATE_MED_BASIC :
                         (menu_choice == 2) ? RATE_MED_STANDARD : RATE_MED_PREMIUM;
    } else {
        band_name = "Large";
        rate_per_plate = (menu_choice == 1) ? RATE_LRG_BASIC :
                         (menu_choice == 2) ? RATE_LRG_STANDARD : RATE_LRG_PREMIUM;
    }

    catering_cost = (long long)guests * (long long)rate_per_plate;

    printf("\n@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
    printf("                  BOOKING RECEIPT\n");
    printf("@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
    printf("%-20s #%d\n", "Receipt No:", receipt_no);
    printf("%-20s %s\n", "Group:", GROUP_TAG);
    printf("%-20s %s\n", "Case & Version:", CASE_VERSION);
    printf("%-20s %d (%s)\n", "Guests:", guests, band_name);
    printf("%-20s %s\n", "Menu:", menu_name);
    printf("UGX %-20s %d\n", "Rate per plate:", rate_per_plate);
    printf("@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
    printf("UGX %-20s %lld\n", "TOTAL (UGX):", catering_cost);
    printf("@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");

    return 0;
}
