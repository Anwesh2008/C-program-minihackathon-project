/* Mini hackathon topic: “FairAid – Smart Relief Kit Allocation System”.
Theme: Disaster Management + Fair Resource Distribution.
Problem Statement: During natural disasters, relief resources are often limited while many affected families require immediate assistance. FairAid is a C-based relief management system designed to identify and prioritize families based on their level of need, considering factors such as children, senior citizens, pregnancy, medical and disability-related needs, damage severity, and previous assistance. The system also manages relief-kit inventory, allocation records, family data, and reports, providing a transparent and organized approach to distributing limited disaster-relief resources. */


#include <stdio.h>
#include <string.h>

#define MAX_FAMILIES 100
#define MAX_HISTORY 500

#define DATA_FILE "fairaid_data.txt"
#define REPORT_FILE "fairaid_report.txt"
#define HISTORY_FILE "allocation_history.txt"

/*
   Prototype login only.
   Hard-coded credentials are NOT suitable
   for a real production system.
*/
#define ADMIN_USER "Admin"
#define ADMIN_PIN "2468"


/* =========================================================
   ENUMS
   ========================================================= */

typedef enum
{
    LOW,
    MEDIUM,
    HIGH,
    CRITICAL
} Priority;


typedef enum
{
    MINOR = 1,
    MODERATE,
    SEVERE,
    DESTROYED
} DamageLevel;


typedef enum
{
    FOOD = 1,
    MEDICAL,
    HYGIENE,
    SHELTER
} KitType;


/* =========================================================
   UNION
   ========================================================= */

typedef union
{
    char phone[20];
    char email[50];
} Contact;


/* =========================================================
   FAMILY STRUCTURE
   ========================================================= */

typedef struct
{
    char id[20];
    char name[50];
    char location[50];

    int members;

    int children;
    int adults;
    int seniors;

    int pregnant;
    int medicalNeed;
    int disabilityNeed;

    /*
       Emergency is an ADMIN controlled flag.
    */
    int emergency;

    DamageLevel damage;

    int received;

    int score;

    int contactType;

    Contact contact;

} Family;


/* =========================================================
   RELIEF INVENTORY STRUCTURE
   ========================================================= */

typedef struct
{
    int food;
    int medical;
    int hygiene;
    int shelter;

} ReliefStock;


/* =========================================================
   ALLOCATION HISTORY STRUCTURE
   ========================================================= */

typedef struct
{
    char familyID[20];
    char familyName[50];

    char kitType[20];

    int quantity;

} Allocation;


/* =========================================================
   FUNCTION PROTOTYPES
   ========================================================= */

int damageScore(DamageLevel d);

const char *damageText(DamageLevel d);

int calculateScore(Family f);

Priority getPriority(int score);

const char *priorityText(Priority p);

int isValidFamily(Family f);

void generateFamilyID(Family families[],
                      int n,
                      char id[]);

void inputFamily(Family *f,
                 Family families[],
                 int n);

void displayFamily(Family f);

int shouldSwap(Family a, Family b);

void swapFamily(Family *a, Family *b);

void sortByPriority(Family families[], int n);

void sortByName(Family families[], int n);

void sortByLocation(Family families[], int n);

void displayPriorityList(Family families[], int n);

int searchByID(Family families[],
               int n,
               const char id[]);

void searchMenu(Family families[], int n);

void updateFamily(Family families[], int n);

void deleteFamily(Family families[], int *n);

void showInventory(ReliefStock stock);

int *stockPointer(ReliefStock *stock,
                  KitType type);

const char *kitText(KitType type);

void restock(ReliefStock *stock);

void addHistory(Allocation history[],
                int *historyCount,
                Family f,
                KitType type,
                int quantity);

void allocateKits(Family families[],
                  int n,
                  ReliefStock *stock,
                  Allocation history[],
                  int *historyCount);

void showHistory(Allocation history[],
                 int historyCount);

void showStatistics(Family families[],
                    int n);

void locationAnalysis(Family families[],
                      int n);

void saveHistoryReport(Allocation history[],
                       int historyCount);

void saveData(Family families[],
              int n,
              ReliefStock stock,
              Allocation history[],
              int historyCount);

int loadData(Family families[],
             ReliefStock *stock,
             Allocation history[],
             int *historyCount);

void createReport(Family families[],
                  int n,
                  ReliefStock stock,
                  Allocation history[],
                  int historyCount);

int login(void);

void displayMenu(void);


/* =========================================================
   DAMAGE SCORE
   ========================================================= */

int damageScore(DamageLevel d)
{
    switch (d)
    {
        case MINOR:
            return 1;

        case MODERATE:
            return 3;

        case SEVERE:
            return 6;

        case DESTROYED:
            return 10;

        default:
            return 0;
    }
}


/* =========================================================
   DAMAGE TEXT
   ========================================================= */

const char *damageText(DamageLevel d)
{
    switch (d)
    {
        case MINOR:
            return "Minor";

        case MODERATE:
            return "Moderate";

        case SEVERE:
            return "Severe";

        case DESTROYED:
            return "Destroyed";

        default:
            return "Unknown";
    }
}


/* =========================================================
   CALCULATE NEED SCORE

   Children        = 3 points each
   Adults          = 2 points each
   Seniors         = 4 points each
   Pregnancy       = +5
   Medical Need    = +6
   Disability Need = +5

   Damage:
   Minor           = +1
   Moderate        = +3
   Severe          = +6
   Destroyed       = +10

   Previous Aid    = -8
   ========================================================= */

int calculateScore(Family f)
{
    int score;

    score = (f.children * 3)
          + (f.adults * 2)
          + (f.seniors * 4)
          + (f.pregnant * 5)
          + (f.medicalNeed * 6)
          + (f.disabilityNeed * 5)
          + damageScore(f.damage)
          - (f.received * 8);

    if (score < 0)
    {
        score = 0;
    }

    return score;
}


/* =========================================================
   PRIORITY CATEGORY
   ========================================================= */

Priority getPriority(int score)
{
    if (score >= 35)
    {
        return CRITICAL;
    }

    else if (score >= 24)
    {
        return HIGH;
    }

    else if (score >= 12)
    {
        return MEDIUM;
    }

    else
    {
        return LOW;
    }
}


/* =========================================================
   PRIORITY TEXT
   ========================================================= */

const char *priorityText(Priority p)
{
    switch (p)
    {
        case CRITICAL:
            return "CRITICAL";

        case HIGH:
            return "HIGH";

        case MEDIUM:
            return "MEDIUM";

        case LOW:
            return "LOW";

        default:
            return "UNKNOWN";
    }
}


/* =========================================================
   FAMILY VALIDATION
   ========================================================= */

int isValidFamily(Family f)
{
    if (f.members < 1)
    {
        return 0;
    }


    if (f.children < 0 ||
        f.adults < 0 ||
        f.seniors < 0)
    {
        return 0;
    }


    /*
       Every family member must belong to
       exactly one age group.
    */

    if (f.children +
        f.adults +
        f.seniors != f.members)
    {
        return 0;
    }


    if (f.pregnant != 0 &&
        f.pregnant != 1)
    {
        return 0;
    }


    if (f.medicalNeed != 0 &&
        f.medicalNeed != 1)
    {
        return 0;
    }


    if (f.disabilityNeed != 0 &&
        f.disabilityNeed != 1)
    {
        return 0;
    }


    if (f.emergency != 0 &&
        f.emergency != 1)
    {
        return 0;
    }


    if (f.received != 0 &&
        f.received != 1)
    {
        return 0;
    }


    if (f.damage < MINOR ||
        f.damage > DESTROYED)
    {
        return 0;
    }


    return 1;
}


/* =========================================================
   AUTOMATIC FAMILY ID
   ========================================================= */

void generateFamilyID(Family families[],
                      int n,
                      char id[])
{
    int number = 1;

    int used;

    int i;


    do
    {
        used = 0;


        sprintf(id,
                "F%03d",
                number);


        for (i = 0; i < n; i++)
        {
            if (strcmp(families[i].id,
                       id) == 0)
            {
                used = 1;

                break;
            }
        }


        number++;

    } while (used);
}


/* =========================================================
   FAMILY REGISTRATION
   ========================================================= */

void inputFamily(Family *f,
                 Family families[],
                 int n)
{
    int damage;


    generateFamilyID(families,
                     n,
                     f->id);


    printf("\n");
    printf("+----------------------------------------------------------+\n");
    printf("|                  NEW FAMILY REGISTRATION                 |\n");
    printf("+----------------------------------------------------------+\n");


    printf("Auto-generated Family ID : %s\n",
           f->id);


    printf("Family Name              : ");

    scanf(" %49[^\n]",
          f->name);


    printf("Location / Area          : ");

    scanf(" %49[^\n]",
          f->location);


    printf("\n--- FAMILY COMPOSITION ------------------------------------\n");


    printf("Total Family Members     : ");

    scanf("%d",
          &f->members);


    printf("Children (below 18)      : ");

    scanf("%d",
          &f->children);


    printf("Adults (18 to 60)        : ");

    scanf("%d",
          &f->adults);


    printf("Senior Citizens (>60)    : ");

    scanf("%d",
          &f->seniors);


    printf("\n--- VULNERABILITY ASSESSMENT ------------------------------\n");


    printf("Pregnant woman? (1/0)    : ");

    scanf("%d",
          &f->pregnant);


    printf("Serious medical need?    : ");

    scanf("%d",
          &f->medicalNeed);


    printf("Disability-related need? : ");

    scanf("%d",
          &f->disabilityNeed);


    /*
       In a real system, this should be controlled
       only by authorized personnel.
    */

    printf("Emergency case? (1/0)    : ");

    scanf("%d",
          &f->emergency);


    printf("\nDamage Level\n");

    printf("1. Minor\n");
    printf("2. Moderate\n");
    printf("3. Severe\n");
    printf("4. Completely Destroyed\n");


    printf("Choose damage level      : ");

    scanf("%d",
          &damage);


    f->damage =
        (DamageLevel)damage;


    printf("Previously assisted?     : ");

    scanf("%d",
          &f->received);


    printf("\n--- CONTACT INFORMATION -----------------------------------\n");


    printf("1. Phone\n");

    printf("2. Email\n");


    printf("Preferred Contact        : ");

    scanf("%d",
          &f->contactType);


    if (f->contactType == 2)
    {
        printf("Email Address             : ");

        scanf("%49s",
              f->contact.email);
    }

    else
    {
        f->contactType = 1;


        printf("Phone Number              : ");

        scanf("%19s",
              f->contact.phone);
    }


    f->score =
        calculateScore(*f);


    printf("------------------------------------------------------------\n");

    printf("Calculated Need Score    : %d\n",
           f->score);

    printf("Priority Level           : %s\n",
           priorityText(
               getPriority(f->score)
           ));

    printf("+----------------------------------------------------------+\n");
}


/* =========================================================
   DISPLAY COMPLETE FAMILY
   ========================================================= */

void displayFamily(Family f)
{
    printf("\n");
    printf("+----------------------------------------------------------+\n");
    printf("|                     FAMILY DETAILS                       |\n");
    printf("+----------------------------------------------------------+\n");


    printf("ID / Name          : %s / %s\n",
           f.id,
           f.name);


    printf("Location           : %s\n",
           f.location);


    printf("Members            : %d\n",
           f.members);


    printf("  Children         : %d\n",
           f.children);

    printf("  Adults           : %d\n",
           f.adults);

    printf("  Seniors          : %d\n",
           f.seniors);


    printf("Pregnant           : %s\n",
           f.pregnant ? "Yes" : "No");


    printf("Medical Need       : %s\n",
           f.medicalNeed ? "Yes" : "No");


    printf("Disability Need    : %s\n",
           f.disabilityNeed ? "Yes" : "No");


    printf("Emergency Override : %s\n",
           f.emergency ? "ACTIVE" : "No");


    printf("Damage             : %s\n",
           damageText(f.damage));


    printf("Previously Assisted: %s\n",
           f.received ? "Yes" : "No");


    printf("Need Score         : %d\n",
           f.score);


    printf("Priority           : %s\n",
           priorityText(
               getPriority(f.score)
           ));


    if (f.contactType == 1)
    {
        printf("Phone              : %s\n",
               f.contact.phone);
    }

    else
    {
        printf("Email              : %s\n",
               f.contact.email);
    }


    printf("+----------------------------------------------------------+\n");
}


/* =========================================================
   PRIORITY COMPARISON

   Priority hierarchy:

   1. Emergency override
   2. Higher Need Score
   3. More Seniors
   4. More Children
   5. Larger Family
   6. Earlier Registration
   ========================================================= */

int shouldSwap(Family a,
               Family b)
{
    if (a.emergency < b.emergency)
    {
        return 1;
    }


    if (a.emergency == b.emergency &&
        a.score < b.score)
    {
        return 1;
    }


    if (a.emergency == b.emergency &&
        a.score == b.score &&
        a.seniors < b.seniors)
    {
        return 1;
    }


    if (a.emergency == b.emergency &&
        a.score == b.score &&
        a.seniors == b.seniors &&
        a.children < b.children)
    {
        return 1;
    }


    if (a.emergency == b.emergency &&
        a.score == b.score &&
        a.seniors == b.seniors &&
        a.children == b.children &&
        a.members < b.members)
    {
        return 1;
    }


    /*
       No swap means original registration
       order is preserved.
    */

    return 0;
}


/* =========================================================
   SWAP COMPLETE FAMILY STRUCTURES
   ========================================================= */

void swapFamily(Family *a,
                Family *b)
{
    Family temp;


    temp = *a;

    *a = *b;

    *b = temp;
}


/* =========================================================
   SORT BY OFFICIAL PRIORITY
   ========================================================= */

void sortByPriority(Family families[],
                    int n)
{
    int i;

    int j;


    for (i = 0;
         i < n - 1;
         i++)
    {
        for (j = 0;
             j < n - i - 1;
             j++)
        {
            if (shouldSwap(
                    families[j],
                    families[j + 1]))
            {
                swapFamily(
                    &families[j],
                    &families[j + 1]
                );
            }
        }
    }
}


/* =========================================================
   SORT BY NAME
   ========================================================= */

void sortByName(Family families[],
                int n)
{
    int i;

    int j;


    for (i = 0;
         i < n - 1;
         i++)
    {
        for (j = 0;
             j < n - i - 1;
             j++)
        {
            if (strcmp(
                    families[j].name,
                    families[j + 1].name
                ) > 0)
            {
                swapFamily(
                    &families[j],
                    &families[j + 1]
                );
            }
        }
    }
}


/* =========================================================
   SORT BY LOCATION
   ========================================================= */

void sortByLocation(Family families[],
                    int n)
{
    int i;

    int j;


    for (i = 0;
         i < n - 1;
         i++)
    {
        for (j = 0;
             j < n - i - 1;
             j++)
        {
            if (strcmp(
                    families[j].location,
                    families[j + 1].location
                ) > 0)
            {
                swapFamily(
                    &families[j],
                    &families[j + 1]
                );
            }
        }
    }
}


/* =========================================================
   DISPLAY PRIORITY TABLE
   ========================================================= */

void displayPriorityList(Family families[],
                         int n)
{
    int i;


    if (n == 0)
    {
        printf("\nNo family records available.\n");

        return;
    }


    sortByPriority(families,
                   n);


    printf("\n");
    printf("================================================================================================\n");

    printf("                                      FAIRAID PRIORITY LIST\n");

    printf("================================================================================================\n");


    printf("%-5s %-7s %-20s %-15s %-7s %-10s %-10s\n",
           "Rank",
           "ID",
           "Family",
           "Location",
           "Score",
           "Priority",
           "Emergency");


    printf("------------------------------------------------------------------------------------------------\n");


    for (i = 0;
         i < n;
         i++)
    {
        printf("%-5d %-7s %-20s %-15s %-7d %-10s %-10s\n",
               i + 1,
               families[i].id,
               families[i].name,
               families[i].location,
               families[i].score,
               priorityText(
                   getPriority(
                       families[i].score
                   )
               ),
               families[i].emergency
                   ? "YES"
                   : "NO");
    }


    printf("================================================================================================\n");
}


/* =========================================================
   SEARCH BY ID
   ========================================================= */

int searchByID(Family families[],
               int n,
               const char id[])
{
    int i;


    for (i = 0;
         i < n;
         i++)
    {
        if (strcmp(
                families[i].id,
                id) == 0)
        {
            return i;
        }
    }


    return -1;
}


/* =========================================================
   SEARCH MENU
   ========================================================= */

void searchMenu(Family families[],
                int n)
{
    int choice;

    int i;

    int found = 0;

    char search[50];


    printf("\n");
    printf("+--------------------------------------+\n");
    printf("|            SEARCH FAMILY             |\n");
    printf("+--------------------------------------+\n");

    printf("| 1. Search by Family ID               |\n");
    printf("| 2. Search by Family Name             |\n");
    printf("| 3. Search by Location                |\n");

    printf("+--------------------------------------+\n");


    printf("Enter choice: ");

    scanf("%d",
          &choice);


    if (choice == 1)
    {
        printf("Enter Family ID: ");

        scanf("%49s",
              search);


        i = searchByID(
                families,
                n,
                search
            );


        if (i >= 0)
        {
            displayFamily(
                families[i]
            );
        }

        else
        {
            printf("\nNo matching family found.\n");
        }


        return;
    }


    printf("Enter search text: ");

    scanf(" %49[^\n]",
          search);


    for (i = 0;
         i < n;
         i++)
    {
        if ((choice == 2 &&
             strstr(
                 families[i].name,
                 search
             ) != NULL)

             ||

            (choice == 3 &&
             strstr(
                 families[i].location,
                 search
             ) != NULL))
        {
            displayFamily(
                families[i]
            );

            found = 1;
        }
    }


    if (!found)
    {
        printf("\nNo matching family found.\n");
    }
}


/* =========================================================
   UPDATE FAMILY
   ========================================================= */

void updateFamily(Family families[],
                  int n)
{
    char id[20];

    int index;

    int choice;

    int damage;


    printf("\nEnter Family ID to update: ");

    scanf("%19s",
          id);


    index =
        searchByID(
            families,
            n,
            id
        );


    if (index < 0)
    {
        printf("\nFamily not found.\n");

        return;
    }


    do
    {
        printf("\n");
        printf("+--------------------------------------+\n");
        printf("|            UPDATE FAMILY             |\n");
        printf("+--------------------------------------+\n");

        printf("| 1. Family Name                       |\n");
        printf("| 2. Location                          |\n");
        printf("| 3. Family Age Groups                 |\n");
        printf("| 4. Pregnancy Status                  |\n");
        printf("| 5. Medical Need                      |\n");
        printf("| 6. Disability Need                   |\n");
        printf("| 7. Emergency Status                  |\n");
        printf("| 8. Damage Level                      |\n");
        printf("| 9. Contact Information               |\n");
        printf("| 0. Finish Update                     |\n");

        printf("+--------------------------------------+\n");


        printf("Enter choice: ");

        scanf("%d",
              &choice);


        switch (choice)
        {
            case 1:

                printf("New Family Name: ");

                scanf(" %49[^\n]",
                      families[index].name);

                break;


            case 2:

                printf("New Location: ");

                scanf(" %49[^\n]",
                      families[index].location);

                break;


            case 3:

                printf("Total Members: ");

                scanf("%d",
                      &families[index].members);


                printf("Children: ");

                scanf("%d",
                      &families[index].children);


                printf("Adults: ");

                scanf("%d",
                      &families[index].adults);


                printf("Seniors: ");

                scanf("%d",
                      &families[index].seniors);

                break;


            case 4:

                printf("Pregnant (1/0): ");

                scanf("%d",
                      &families[index].pregnant);

                break;


            case 5:

                printf("Medical Need (1/0): ");

                scanf("%d",
                      &families[index].medicalNeed);

                break;


            case 6:

                printf("Disability Need (1/0): ");

                scanf("%d",
                      &families[index].disabilityNeed);

                break;


            case 7:

                printf("Emergency Status (1/0): ");

                scanf("%d",
                      &families[index].emergency);

                break;


            case 8:

                printf("1.Minor  2.Moderate  3.Severe  4.Destroyed\n");

                printf("Damage Level: ");

                scanf("%d",
                      &damage);


                families[index].damage =
                    (DamageLevel)damage;

                break;


            case 9:

                printf("1.Phone  2.Email: ");

                scanf("%d",
                      &families[index].contactType);


                if (families[index].contactType == 2)
                {
                    printf("Email: ");

                    scanf("%49s",
                          families[index].contact.email);
                }

                else
                {
                    families[index].contactType = 1;

                    printf("Phone: ");

                    scanf("%19s",
                          families[index].contact.phone);
                }

                break;
        }


        families[index].score =
            calculateScore(
                families[index]
            );


        if (!isValidFamily(
                families[index]))
        {
            printf("\nWARNING: Current record is invalid.\n");

            printf("Children + Adults + Seniors must equal total members,\n");

            printf("and Yes/No values must be either 0 or 1.\n");
        }


    } while (choice != 0);


    printf("\nFamily record update completed.\n");
}


/* =========================================================
   DELETE FAMILY
   ========================================================= */

void deleteFamily(Family families[],
                  int *n)
{
    char id[20];

    int index;

    int i;

    int confirm;


    printf("\nEnter Family ID to delete: ");

    scanf("%19s",
          id);


    index =
        searchByID(
            families,
            *n,
            id
        );


    if (index < 0)
    {
        printf("\nFamily not found.\n");

        return;
    }


    printf("\nDeleting: %s (%s)\n",
           families[index].name,
           families[index].id);


    printf("Enter 1 to confirm deletion: ");

    scanf("%d",
          &confirm);


    if (confirm != 1)
    {
        printf("\nDeletion cancelled.\n");

        return;
    }


    for (i = index;
         i < *n - 1;
         i++)
    {
        families[i] =
            families[i + 1];
    }


    (*n)--;


    printf("\nFamily record deleted successfully.\n");
}


/* =========================================================
   DISPLAY INVENTORY
   ========================================================= */

void showInventory(ReliefStock stock)
{
    printf("\n");
    printf("+--------------------------------------+\n");
    printf("|          RELIEF INVENTORY            |\n");
    printf("+--------------------------------------+\n");

    printf("| Food Kits       : %-18d|\n",
           stock.food);

    printf("| Medical Kits    : %-18d|\n",
           stock.medical);

    printf("| Hygiene Kits    : %-18d|\n",
           stock.hygiene);

    printf("| Shelter Kits    : %-18d|\n",
           stock.shelter);

    printf("+--------------------------------------+\n");
}


/* =========================================================
   GET INVENTORY ADDRESS
   ========================================================= */

int *stockPointer(ReliefStock *stock,
                  KitType type)
{
    if (type == FOOD)
    {
        return &stock->food;
    }

    if (type == MEDICAL)
    {
        return &stock->medical;
    }

    if (type == HYGIENE)
    {
        return &stock->hygiene;
    }


    return &stock->shelter;
}


/* =========================================================
   KIT TYPE TEXT
   ========================================================= */

const char *kitText(KitType type)
{
    if (type == FOOD)
    {
        return "Food";
    }

    if (type == MEDICAL)
    {
        return "Medical";
    }

    if (type == HYGIENE)
    {
        return "Hygiene";
    }


    return "Shelter";
}


/* =========================================================
   RESTOCK SUPPLIES
   ========================================================= */

void restock(ReliefStock *stock)
{
    int type;

    int quantity;

    int *available;


    showInventory(*stock);


    printf("\nRestock Type\n");

    printf("1. Food\n");
    printf("2. Medical\n");
    printf("3. Hygiene\n");
    printf("4. Shelter\n");


    printf("Choose kit type: ");

    scanf("%d",
          &type);


    if (type < 1 ||
        type > 4)
    {
        printf("\nInvalid kit type.\n");

        return;
    }


    printf("Quantity received: ");

    scanf("%d",
          &quantity);


    if (quantity <= 0)
    {
        printf("\nQuantity must be positive.\n");

        return;
    }


    available =
        stockPointer(
            stock,
            (KitType)type
        );


    *available += quantity;


    printf("\n%d %s kit(s) successfully added.\n",
           quantity,
           kitText((KitType)type));


    printf("Current stock: %d\n",
           *available);
}


/* =========================================================
   ADD ALLOCATION HISTORY
   ========================================================= */

void addHistory(Allocation history[],
                int *historyCount,
                Family f,
                KitType type,
                int quantity)
{
    if (*historyCount >= MAX_HISTORY)
    {
        return;
    }


    strcpy(
        history[*historyCount].familyID,
        f.id
    );


    strcpy(
        history[*historyCount].familyName,
        f.name
    );


    strcpy(
        history[*historyCount].kitType,
        kitText(type)
    );


    history[*historyCount].quantity =
        quantity;


    (*historyCount)++;
}


/* =========================================================
   ALLOCATE RELIEF KIT
   ========================================================= */

void allocateKits(Family families[],
                  int n,
                  ReliefStock *stock,
                  Allocation history[],
                  int *historyCount)
{
    char id[20];

    int index;

    int type;

    int quantity;

    int *available;

    int i;


    if (n == 0)
    {
        printf("\nNo registered families available.\n");

        return;
    }


    /*
       Always show official priority before allocation.
    */

    displayPriorityList(
        families,
        n
    );


    showInventory(*stock);


    printf("\nEnter Family ID for allocation: ");

    scanf("%19s",
          id);


    index =
        searchByID(
            families,
            n,
            id
        );


    if (index < 0)
    {
        printf("\nFamily not found.\n");

        return;
    }


    printf("\nKit Type\n");

    printf("1. Food\n");
    printf("2. Medical\n");
    printf("3. Hygiene\n");
    printf("4. Shelter\n");


    printf("Choose kit type: ");

    scanf("%d",
          &type);


    if (type < 1 ||
        type > 4)
    {
        printf("\nInvalid kit type.\n");

        return;
    }


    printf("Quantity: ");

    scanf("%d",
          &quantity);


    if (quantity <= 0)
    {
        printf("\nInvalid quantity.\n");

        return;
    }


    available =
        stockPointer(
            stock,
            (KitType)type
        );


    if (*available < quantity)
    {
        printf("\nInsufficient stock.\n");

        printf("Available quantity: %d\n",
               *available);

        return;
    }


    if ((KitType)type == MEDICAL &&
        !families[index].medicalNeed)
    {
        printf("\nNOTE: This family is not currently marked\n");

        printf("as having a serious medical need.\n");
    }


    *available -= quantity;


    families[index].received = 1;


    addHistory(
        history,
        historyCount,
        families[index],
        (KitType)type,
        quantity
    );


    /*
       Recalculate score after assistance.
    */

    for (i = 0;
         i < n;
         i++)
    {
        families[i].score =
            calculateScore(
                families[i]
            );
    }


    printf("\n");
    printf("+----------------------------------------------------------+\n");

    printf("|                    ALLOCATION SUCCESS                    |\n");

    printf("+----------------------------------------------------------+\n");


    printf("Family     : %s (%s)\n",
           families[index].name,
           families[index].id);


    printf("Kit Type   : %s\n",
           kitText((KitType)type));


    printf("Quantity   : %d\n",
           quantity);


    printf("Stock Left : %d\n",
           *available);


    printf("+----------------------------------------------------------+\n");
}


/* =========================================================
   DISPLAY ALLOCATION HISTORY
   ========================================================= */

void showHistory(Allocation history[],
                 int historyCount)
{
    int i;


    if (historyCount == 0)
    {
        printf("\nNo allocation history available.\n");

        return;
    }


    printf("\n");
    printf("======================================================================\n");

    printf("                         ALLOCATION HISTORY\n");

    printf("======================================================================\n");


    printf("%-5s %-8s %-22s %-15s %-8s\n",
           "No.",
           "ID",
           "Family",
           "Kit Type",
           "Qty");


    printf("----------------------------------------------------------------------\n");


    for (i = 0;
         i < historyCount;
         i++)
    {
        printf("%-5d %-8s %-22s %-15s %-8d\n",
               i + 1,
               history[i].familyID,
               history[i].familyName,
               history[i].kitType,
               history[i].quantity);
    }


    printf("======================================================================\n");
}


/* =========================================================
   STATISTICS
   ========================================================= */

void showStatistics(Family families[],
                    int n)
{
    int i;

    int critical = 0;
    int high = 0;
    int medium = 0;
    int low = 0;

    int people = 0;

    int children = 0;
    int adults = 0;
    int seniors = 0;

    int emergency = 0;

    float average = 0.0;


    if (n == 0)
    {
        printf("\nNo records available.\n");

        return;
    }


    for (i = 0;
         i < n;
         i++)
    {
        people +=
            families[i].members;

        children +=
            families[i].children;

        adults +=
            families[i].adults;

        seniors +=
            families[i].seniors;

        emergency +=
            families[i].emergency;

        average +=
            families[i].score;


        switch (
            getPriority(
                families[i].score
            ))
        {
            case CRITICAL:

                critical++;

                break;


            case HIGH:

                high++;

                break;


            case MEDIUM:

                medium++;

                break;


            case LOW:

                low++;

                break;
        }
    }


    average =
        average / n;


    printf("\n");
    printf("+------------------------------------------------+\n");

    printf("|               FAIRAID STATISTICS               |\n");

    printf("+------------------------------------------------+\n");


    printf("Registered Families : %d\n",
           n);

    printf("Total People        : %d\n",
           people);

    printf("Children            : %d\n",
           children);

    printf("Adults              : %d\n",
           adults);

    printf("Senior Citizens     : %d\n",
           seniors);

    printf("Emergency Cases     : %d\n",
           emergency);


    printf("\nPriority Distribution\n");

    printf("Critical            : %d\n",
           critical);

    printf("High                : %d\n",
           high);

    printf("Medium              : %d\n",
           medium);

    printf("Low                 : %d\n",
           low);


    printf("\nAverage Need Score  : %.2f\n",
           average);


    printf("+------------------------------------------------+\n");
}


/* =========================================================
   LOCATION ANALYSIS
   ========================================================= */

void locationAnalysis(Family families[],
                      int n)
{
    char locations[MAX_FAMILIES][50];

    int familyCount[MAX_FAMILIES] = {0};

    int peopleCount[MAX_FAMILIES] = {0};

    int locationCount = 0;

    int i;

    int j;

    int index;


    if (n == 0)
    {
        printf("\nNo records available.\n");

        return;
    }


    for (i = 0;
         i < n;
         i++)
    {
        index = -1;


        for (j = 0;
             j < locationCount;
             j++)
        {
            if (strcmp(
                    locations[j],
                    families[i].location
                ) == 0)
            {
                index = j;

                break;
            }
        }


        if (index == -1)
        {
            index =
                locationCount;


            strcpy(
                locations[index],
                families[i].location
            );


            locationCount++;
        }


        familyCount[index]++;


        peopleCount[index] +=
            families[i].members;
    }


    printf("\n");
    printf("====================================================\n");

    printf("              LOCATION-WISE ANALYSIS\n");

    printf("====================================================\n");


    printf("%-22s %-12s %-10s\n",
           "Location",
           "Families",
           "People");


    printf("----------------------------------------------------\n");


    for (i = 0;
         i < locationCount;
         i++)
    {
        printf("%-22s %-12d %-10d\n",
               locations[i],
               familyCount[i],
               peopleCount[i]);
    }


    printf("====================================================\n");
}


/* =========================================================
   SAVE ALLOCATION HISTORY REPORT
   ========================================================= */

void saveHistoryReport(Allocation history[],
                       int historyCount)
{
    FILE *fp;

    int i;


    fp =
        fopen(
            HISTORY_FILE,
            "w"
        );


    if (fp == NULL)
    {
        return;
    }


    fprintf(
        fp,
        "FAIRAID ALLOCATION HISTORY\n"
    );

    fprintf(
        fp,
        "==========================\n\n"
    );


    for (i = 0;
         i < historyCount;
         i++)
    {
        fprintf(
            fp,
            "%d. %s (%s) - %s Kit - Quantity: %d\n",
            i + 1,
            history[i].familyName,
            history[i].familyID,
            history[i].kitType,
            history[i].quantity
        );
    }


    fclose(fp);
}


/* =========================================================
   SAVE PERSISTENT DATA
   ========================================================= */

void saveData(Family families[],
              int n,
              ReliefStock stock,
              Allocation history[],
              int historyCount)
{
    FILE *fp;

    int i;


    fp =
        fopen(
            DATA_FILE,
            "w"
        );


    if (fp == NULL)
    {
        printf("\nUnable to save data.\n");

        return;
    }


    fprintf(
        fp,
        "%d %d %d %d %d %d\n",
        n,
        stock.food,
        stock.medical,
        stock.hygiene,
        stock.shelter,
        historyCount
    );


    for (i = 0;
         i < n;
         i++)
    {
        fprintf(
            fp,
            "%s|%s|%s|"
            "%d|%d|%d|%d|"
            "%d|%d|%d|%d|"
            "%d|%d|%d|",
            families[i].id,
            families[i].name,
            families[i].location,
            families[i].members,
            families[i].children,
            families[i].adults,
            families[i].seniors,
            families[i].pregnant,
            families[i].medicalNeed,
            families[i].disabilityNeed,
            families[i].emergency,
            (int)families[i].damage,
            families[i].received,
            families[i].contactType
        );


        if (families[i].contactType == 1)
        {
            fprintf(
                fp,
                "%s\n",
                families[i].contact.phone
            );
        }

        else
        {
            fprintf(
                fp,
                "%s\n",
                families[i].contact.email
            );
        }
    }


    for (i = 0;
         i < historyCount;
         i++)
    {
        fprintf(
            fp,
            "%s|%s|%s|%d\n",
            history[i].familyID,
            history[i].familyName,
            history[i].kitType,
            history[i].quantity
        );
    }


    fclose(fp);


    saveHistoryReport(
        history,
        historyCount
    );
}


/* =========================================================
   LOAD PERSISTENT DATA
   ========================================================= */

int loadData(Family families[],
             ReliefStock *stock,
             Allocation history[],
             int *historyCount)
{
    FILE *fp;

    int n = 0;

    int i;

    int result;


    fp =
        fopen(
            DATA_FILE,
            "r"
        );


    if (fp == NULL)
    {
        stock->food = 0;
        stock->medical = 0;
        stock->hygiene = 0;
        stock->shelter = 0;

        *historyCount = 0;

        return 0;
    }


    result =
        fscanf(
            fp,
            "%d %d %d %d %d %d\n",
            &n,
            &stock->food,
            &stock->medical,
            &stock->hygiene,
            &stock->shelter,
            historyCount
        );


    if (result != 6 ||
        n < 0 ||
        n > MAX_FAMILIES ||
        *historyCount < 0 ||
        *historyCount > MAX_HISTORY)
    {
        fclose(fp);

        return 0;
    }


    for (i = 0;
         i < n;
         i++)
    {
        result =
            fscanf(
                fp,
                "%19[^|]|"
                "%49[^|]|"
                "%49[^|]|"
                "%d|%d|%d|%d|"
                "%d|%d|%d|%d|"
                "%d|%d|%d|",
                families[i].id,
                families[i].name,
                families[i].location,
                &families[i].members,
                &families[i].children,
                &families[i].adults,
                &families[i].seniors,
                &families[i].pregnant,
                &families[i].medicalNeed,
                &families[i].disabilityNeed,
                &families[i].emergency,
                (int *)&families[i].damage,
                &families[i].received,
                &families[i].contactType
            );


        if (result != 14)
        {
            fclose(fp);

            return i;
        }


        if (families[i].contactType == 1)
        {
            fscanf(
                fp,
                "%19[^\n]\n",
                families[i].contact.phone
            );
        }

        else
        {
            fscanf(
                fp,
                "%49[^\n]\n",
                families[i].contact.email
            );
        }


        families[i].score =
            calculateScore(
                families[i]
            );
    }


    for (i = 0;
         i < *historyCount;
         i++)
    {
        result =
            fscanf(
                fp,
                "%19[^|]|"
                "%49[^|]|"
                "%19[^|]|"
                "%d\n",
                history[i].familyID,
                history[i].familyName,
                history[i].kitType,
                &history[i].quantity
            );


        if (result != 4)
        {
            *historyCount = i;

            break;
        }
    }


    fclose(fp);


    return n;
}


/* =========================================================
   CREATE HUMAN-READABLE FINAL REPORT
   ========================================================= */

void createReport(Family families[],
                  int n,
                  ReliefStock stock,
                  Allocation history[],
                  int historyCount)
{
    FILE *fp;

    int i;

    int people = 0;

    int children = 0;

    int adults = 0;

    int seniors = 0;


    if (n == 0)
    {
        printf("\nNo family records to report.\n");

        return;
    }


    sortByPriority(
        families,
        n
    );


    for (i = 0;
         i < n;
         i++)
    {
        people +=
            families[i].members;

        children +=
            families[i].children;

        adults +=
            families[i].adults;

        seniors +=
            families[i].seniors;
    }


    fp =
        fopen(
            REPORT_FILE,
            "w"
        );


    if (fp == NULL)
    {
        printf("\nUnable to create report.\n");

        return;
    }


    fprintf(
        fp,
        "======================================================================\n"
    );

    fprintf(
        fp,
        "                         FAIRAID RELIEF REPORT\n"
    );

    fprintf(
        fp,
        "======================================================================\n\n"
    );


    fprintf(
        fp,
        "Registered Families : %d\n",
        n
    );

    fprintf(
        fp,
        "Total People        : %d\n",
        people
    );

    fprintf(
        fp,
        "Children            : %d\n",
        children
    );

    fprintf(
        fp,
        "Adults              : %d\n",
        adults
    );

    fprintf(
        fp,
        "Senior Citizens     : %d\n\n",
        seniors
    );


    fprintf(
        fp,
        "RELIEF INVENTORY\n"
    );

    fprintf(
        fp,
        "----------------\n"
    );


    fprintf(
        fp,
        "Food Kits           : %d\n",
        stock.food
    );

    fprintf(
        fp,
        "Medical Kits        : %d\n",
        stock.medical
    );

    fprintf(
        fp,
        "Hygiene Kits        : %d\n",
        stock.hygiene
    );

    fprintf(
        fp,
        "Shelter Kits        : %d\n\n",
        stock.shelter
    );


    fprintf(
        fp,
        "PRIORITY FAMILY RECORDS\n"
    );

    fprintf(
        fp,
        "-----------------------\n"
    );


    for (i = 0;
         i < n;
         i++)
    {
        fprintf(
            fp,
            "\n[%d] %s (%s)\n",
            i + 1,
            families[i].name,
            families[i].id
        );


        fprintf(
            fp,
            "Location            : %s\n",
            families[i].location
        );


        fprintf(
            fp,
            "Members             : %d\n",
            families[i].members
        );


        fprintf(
            fp,
            "  Children          : %d\n",
            families[i].children
        );

        fprintf(
            fp,
            "  Adults            : %d\n",
            families[i].adults
        );

        fprintf(
            fp,
            "  Seniors           : %d\n",
            families[i].seniors
        );


        fprintf(
            fp,
            "Pregnant            : %s\n",
            families[i].pregnant
                ? "Yes"
                : "No"
        );


        fprintf(
            fp,
            "Medical Need        : %s\n",
            families[i].medicalNeed
                ? "Yes"
                : "No"
        );


        fprintf(
            fp,
            "Disability Need     : %s\n",
            families[i].disabilityNeed
                ? "Yes"
                : "No"
        );


        fprintf(
            fp,
            "Emergency           : %s\n",
            families[i].emergency
                ? "YES"
                : "No"
        );


        fprintf(
            fp,
            "Damage              : %s\n",
            damageText(
                families[i].damage
            )
        );


        fprintf(
            fp,
            "Need Score          : %d\n",
            families[i].score
        );


        fprintf(
            fp,
            "Priority            : %s\n",
            priorityText(
                getPriority(
                    families[i].score
                )
            )
        );


        fprintf(
            fp,
            "Previously Assisted : %s\n",
            families[i].received
                ? "Yes"
                : "No"
        );
    }


    fprintf(
        fp,
        "\n\nALLOCATION HISTORY\n"
    );

    fprintf(
        fp,
        "------------------\n"
    );


    if (historyCount == 0)
    {
        fprintf(
            fp,
            "No allocations recorded.\n"
        );
    }


    for (i = 0;
         i < historyCount;
         i++)
    {
        fprintf(
            fp,
            "%d. %s (%s) - %s Kit x%d\n",
            i + 1,
            history[i].familyName,
            history[i].familyID,
            history[i].kitType,
            history[i].quantity
        );
    }


    fprintf(
        fp,
        "\n======================================================================\n"
    );

    fprintf(
        fp,
        "                         END OF REPORT\n"
    );

    fprintf(
        fp,
        "======================================================================\n"
    );


    fclose(fp);


    printf("\nReadable report created successfully.\n");

    printf("File: %s\n",
           REPORT_FILE);
}


/* =========================================================
   PROTOTYPE ADMIN LOGIN
   ========================================================= */

int login(void)
{
    char username[20];

    char pin[20];

    int attempts = 3;


    printf("\n");
    printf("============================================================\n");

    printf("                    FAIRAID ADMIN LOGIN\n");

    printf("============================================================\n");


    while (attempts > 0)
    {
        printf("Username : ");

        scanf("%19s",
              username);


        printf("PIN      : ");

        scanf("%19s",
              pin);


        if (strcmp(
                username,
                ADMIN_USER
            ) == 0

            &&

            strcmp(
                pin,
                ADMIN_PIN
            ) == 0)
        {
            printf("\nAccess granted.\n");

            return 1;
        }


        attempts--;


        printf("\nInvalid credentials.\n");

        printf("Attempts remaining: %d\n\n",
               attempts);
    }


    return 0;
}


/* =========================================================
   MAIN MENU
   ========================================================= */

void displayMenu(void)
{
    printf("\n\n");

    printf("+==========================================================+\n");

    printf("|                 FAIRAID MAIN MENU                   |\n");

    printf("+==========================================================+\n");

    printf("|  1. Register New Family                                 |\n");

    printf("|  2. View Official Priority List                         |\n");

    printf("|  3. Search Family                                       |\n");

    printf("|  4. Update Family Record                                |\n");

    printf("|  5. Delete Family Record                                |\n");

    printf("|  6. View Relief Inventory                               |\n");

    printf("|  7. Restock Relief Supplies                             |\n");

    printf("|  8. Allocate Relief Kits                                |\n");

    printf("|  9. View Allocation History                             |\n");

    printf("| 10. View Statistics                                     |\n");

    printf("| 11. Location-wise Analysis                              |\n");

    printf("| 12. Alternate Sort / View                               |\n");

    printf("| 13. Generate Final Report                               |\n");

    printf("| 14. Save All Data                                       |\n");

    printf("|  0. Save & Exit                                         |\n");

    printf("+==========================================================+\n");


    printf("Enter choice: ");
}


/* =========================================================
   MAIN FUNCTION
   ========================================================= */

int main(void)
{
    Family families[MAX_FAMILIES];

    Allocation history[MAX_HISTORY];

    ReliefStock stock;


    int n;

    int historyCount = 0;

    int choice;

    int sortChoice;


    if (!login())
    {
        printf("\nAccess denied.\n");

        return 0;
    }


    n =
        loadData(
            families,
            &stock,
            history,
            &historyCount
        );


    printf("\n");
    printf("============================================================\n");

    printf("                     FAIRAID \n");

    printf("             SMART RELIEF MANAGEMENT SYSTEM\n");

    printf("============================================================\n");


    printf("Loaded Family Records    : %d\n",
           n);

    printf("Loaded Allocation Records: %d\n",
           historyCount);


    do
    {
        displayMenu();


        if (scanf("%d",
                  &choice) != 1)
        {
            printf("\nInvalid input.\n");

            return 0;
        }


        switch (choice)
        {
            /* =============================================
               REGISTER FAMILY
               ============================================= */

            case 1:


                if (n >= MAX_FAMILIES)
                {
                    printf("\nMaximum family limit reached.\n");

                    break;
                }


                inputFamily(
                    &families[n],
                    families,
                    n
                );


                if (!isValidFamily(
                        families[n]))
                {
                    printf("\nREGISTRATION CANCELLED\n");

                    printf("Reason: Invalid family information.\n");

                    printf("Children + Adults + Seniors must equal total members.\n");

                    printf("All Yes/No inputs must be either 0 or 1.\n");

                    break;
                }


                n++;


                printf("\nFamily registered successfully.\n");


                break;



            /* =============================================
               OFFICIAL PRIORITY LIST
               ============================================= */

            case 2:


                displayPriorityList(
                    families,
                    n
                );


                break;



            /* =============================================
               SEARCH
               ============================================= */

            case 3:


                searchMenu(
                    families,
                    n
                );


                break;



            /* =============================================
               UPDATE
               ============================================= */

            case 4:


                updateFamily(
                    families,
                    n
                );


                break;



            /* =============================================
               DELETE
               ============================================= */

            case 5:


                deleteFamily(
                    families,
                    &n
                );


                break;



            /* =============================================
               INVENTORY
               ============================================= */

            case 6:


                showInventory(
                    stock
                );


                break;



            /* =============================================
               RESTOCK
               ============================================= */

            case 7:


                restock(
                    &stock
                );


                break;



            /* =============================================
               ALLOCATE
               ============================================= */

            case 8:


                allocateKits(
                    families,
                    n,
                    &stock,
                    history,
                    &historyCount
                );


                break;



            /* =============================================
               ALLOCATION HISTORY
               ============================================= */

            case 9:


                showHistory(
                    history,
                    historyCount
                );


                break;



            /* =============================================
               STATISTICS
               ============================================= */

            case 10:


                showStatistics(
                    families,
                    n
                );


                break;



            /* =============================================
               LOCATION ANALYSIS
               ============================================= */

            case 11:


                locationAnalysis(
                    families,
                    n
                );


                break;



            /* =============================================
               ALTERNATE SORT
               ============================================= */

            case 12:


                printf("\nAlternate View\n");

                printf("1. Priority\n");

                printf("2. Name A-Z\n");

                printf("3. Location A-Z\n");


                printf("Enter choice: ");

                scanf("%d",
                      &sortChoice);


                if (sortChoice == 2)
                {
                    sortByName(
                        families,
                        n
                    );


                    printf("\nRecords sorted by Family Name.\n");


                    /*
                       Display individual records because
                       displayPriorityList() intentionally
                       restores official priority order.
                    */

                    {
                        int i;

                        for (i = 0;
                             i < n;
                             i++)
                        {
                            printf(
                                "%d. %-20s %-15s %s\n",
                                i + 1,
                                families[i].name,
                                families[i].location,
                                families[i].id
                            );
                        }
                    }
                }

                else if (sortChoice == 3)
                {
                    sortByLocation(
                        families,
                        n
                    );


                    printf("\nRecords sorted by Location.\n");


                    {
                        int i;

                        for (i = 0;
                             i < n;
                             i++)
                        {
                            printf(
                                "%d. %-15s %-20s %s\n",
                                i + 1,
                                families[i].location,
                                families[i].name,
                                families[i].id
                            );
                        }
                    }
                }

                else
                {
                    displayPriorityList(
                        families,
                        n
                    );
                }


                break;



            /* =============================================
               GENERATE FINAL REPORT
               ============================================= */

            case 13:


                createReport(
                    families,
                    n,
                    stock,
                    history,
                    historyCount
                );


                break;



            /* =============================================
               SAVE
               ============================================= */

            case 14:


                saveData(
                    families,
                    n,
                    stock,
                    history,
                    historyCount
                );


                printf("\nAll data saved successfully.\n");

                printf("Data File    : %s\n",
                       DATA_FILE);

                printf("History File : %s\n",
                       HISTORY_FILE);


                break;



            /* =============================================
               SAVE AND EXIT
               ============================================= */

            case 0:


                saveData(
                    families,
                    n,
                    stock,
                    history,
                    historyCount
                );


                createReport(
                    families,
                    n,
                    stock,
                    history,
                    historyCount
                );


                printf("\n");
                printf("============================================================\n");

                printf("             DATA SAVED SUCCESSFULLY\n");

                printf("          Thank you for using FairAid \n");

                printf("============================================================\n");


                break;



            default:


                printf("\nInvalid menu choice. Please try again.\n");
        }


    } while (choice != 0);


    return 0;
}
