#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CARS 100
#define PLATE_LEN 30
#define OWNER_LEN 60
#define MAKE_LEN 40
#define DATA_FILE "data/cars.txt"

typedef struct {
    char plate[PLATE_LEN];
    char owner[OWNER_LEN];
    char make[MAKE_LEN];
    int violations;
} Car;

static int readLine(const char *prompt, char *out, size_t size);
static int readInt(const char *prompt, int min, int max);
static void loadCars(Car cars[], int *count);
static int saveCars(const Car cars[], int count);
static int findCarByPlate(const Car cars[], int count, const char *plate);
static int countAllowedDays(int lastDigit, int day);
static void addCar(Car cars[], int *count);
static void listCars(const Car cars[], int count);
static void filterByDay(const Car cars[], int count);
static void searchByPlate(const Car cars[], int count);
static void sortByViolations(Car cars[], int count);
static void recordViolation(Car cars[], int count);
static void showMenu(void);

int main(void)
{
    Car cars[MAX_CARS];
    int count = 0, choice = 0;
    loadCars(cars, &count);
    do {
        showMenu();
        choice = readInt("Songoltoo oruulna uu: ", 1, 7);
        switch (choice) {
            case 1: addCar(cars, &count); break;
            case 2: listCars(cars, count); break;
            case 3: filterByDay(cars, count); break;
            case 4: searchByPlate(cars, count); break;
            case 5: sortByViolations(cars, count); listCars(cars, count); break;
            case 6: recordViolation(cars, count); break;
            case 7: if (!saveCars(cars, count)) puts("Hadgalahad aldaa garlaa."); break;
        }
    } while (choice != 7);
    puts("Bayartai.");
    return 0;
}

static int readLine(const char *prompt, char *out, size_t size)
{
    size_t len;
    int ch;
    for (;;) {
        printf("%s", prompt);
        if (!fgets(out, (int)size, stdin)) exit(EXIT_SUCCESS);
        len = strlen(out);
        if (len > 0 && out[len - 1] == '\n') out[--len] = '\0';
        else if (!feof(stdin)) {
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            puts("Het urt baina. Dahin oruulna uu.");
            continue;
        }
        if (len == 0 || strchr(out, '|')) {
            puts("Hooson utga esvel | temdegt ashiglaj bolohgui.");
            continue;
        }
        return 1;
    }
}

static int readInt(const char *prompt, int min, int max)
{
    char line[100], *end;
    long value;
    for (;;) {
        readLine(prompt, line, sizeof line);
        errno = 0;
        value = strtol(line, &end, 10);
        while (isspace((unsigned char)*end)) end++;
        if (errno == 0 && end != line && *end == '\0' && value >= min && value <= max)
            return (int)value;
        printf("%d-%d hoorond buhel too oruulna uu.\n", min, max);
    }
}

static void loadCars(Car cars[], int *count)
{
    FILE *file = fopen(DATA_FILE, "r");
    char plate[PLATE_LEN], owner[OWNER_LEN], make[MAKE_LEN];
    int violations;
    *count = 0;
    if (!file) return;
    while (*count < MAX_CARS &&
           fscanf(file, "%29[^|]|%59[^|]|%39[^|]|%d\n",
                  plate, owner, make, &violations) == 4) {
        if (strrchr(plate, '0') || strrchr(plate, '1') || strrchr(plate, '2') ||
            strrchr(plate, '3') || strrchr(plate, '4') || strrchr(plate, '5') ||
            strrchr(plate, '6') || strrchr(plate, '7') || strrchr(plate, '8') ||
            strrchr(plate, '9')) {
            strcpy(cars[*count].plate, plate);
            strcpy(cars[*count].owner, owner);
            strcpy(cars[*count].make, make);
            cars[*count].violations = violations < 0 ? 0 : violations;
            (*count)++;
        }
    }
    fclose(file);
}

static int saveCars(const Car cars[], int count)
{
    FILE *file = fopen(DATA_FILE, "w");
    int i;
    if (!file) {
        perror(DATA_FILE);
        return 0;
    }
    for (i = 0; i < count; i++)
        fprintf(file, "%s|%s|%s|%d\n", cars[i].plate, cars[i].owner,
                cars[i].make, cars[i].violations);
    return fclose(file) == 0;
}

static int findCarByPlate(const Car cars[], int count, const char *plate)
{
    int i;
    for (i = 0; i < count; i++)
        if (strcmp(cars[i].plate, plate) == 0) return i;
    return -1;
}

static int countAllowedDays(int lastDigit, int day)
{
    if (day > 7) return 0;
    return (day % 2 == lastDigit % 2) +
           countAllowedDays(lastDigit, day + 1);
}

static int plateLastDigit(const char *plate)
{
    size_t len = strlen(plate);
    if (len == 0 || !isdigit((unsigned char)plate[len - 1])) return -1;
    return plate[len - 1] - '0';
}

static void addCar(Car cars[], int *count)
{
    Car car;
    if (*count >= MAX_CARS) {
        puts("Burtgel duursen.");
        return;
    }
    readLine("Dugaar (suuliin temdegt too baih): ", car.plate, sizeof car.plate);
    if (plateLastDigit(car.plate) < 0) {
        puts("Dugaar too-r tugssun baih yostoi.");
        return;
    }
    if (findCarByPlate(cars, *count, car.plate) >= 0) {
        puts("Ene dugaar burtgeltei baina.");
        return;
    }
    readLine("Ezэмshigchiin ner: ", car.owner, sizeof car.owner);
    readLine("Mashin mark: ", car.make, sizeof car.make);
    car.violations = 0;
    cars[*count] = car;
    (*count)++;
    puts("Mashin burtgelee.");
}

static void listCars(const Car cars[], int count)
{
    int i;
    if (count == 0) {
        puts("Burtgel hooson baina.");
        return;
    }
    printf("%-16s %-22s %-14s %s\n", "Dugaar", "Ezэмshigch", "Mark", "Zurchil");
    for (i = 0; i < count; i++)
        printf("%-16s %-22s %-14s %d\n", cars[i].plate, cars[i].owner,
               cars[i].make, cars[i].violations);
}

static void filterByDay(const Car cars[], int count)
{
    int day = readInt("Garag (1=Davaa ... 7=Nyam): ", 1, 7);
    int i, found = 0;
    for (i = 0; i < count; i++) {
        int digit = plateLastDigit(cars[i].plate);
        if (digit >= 0 && day % 2 == digit % 2) {
            printf("%s - %s (%d udur/7 honog)\n", cars[i].plate, cars[i].owner,
                   countAllowedDays(digit, 1));
            found = 1;
        }
    }
    if (!found) puts("Ene garagt yavah erhtei mashin alga.");
}

static void searchByPlate(const Car cars[], int count)
{
    char plate[PLATE_LEN];
    int index;
    readLine("Haikh dugaaraa oruulna uu: ", plate, sizeof plate);
    index = findCarByPlate(cars, count, plate);
    if (index < 0) puts("Mashin oldsongui.");
    else printf("%s | %s | %s | zurchil: %d\n", cars[index].plate,
                cars[index].owner, cars[index].make, cars[index].violations);
}

static void sortByViolations(Car cars[], int count)
{
    int i, j;
    for (i = 0; i < count - 1; i++)
        for (j = 0; j < count - i - 1; j++)
            if (cars[j].violations < cars[j + 1].violations) {
                Car temp = cars[j];
                cars[j] = cars[j + 1];
                cars[j + 1] = temp;
            }
    puts("Zurchliin toogoor buurah erembeer erэмblev.");
}

static void recordViolation(Car cars[], int count)
{
    char plate[PLATE_LEN];
    int index;
    readLine("Zurchil nemekh mashinii dugaar: ", plate, sizeof plate);
    index = findCarByPlate(cars, count, plate);
    if (index < 0) {
        puts("Mashin oldsongui.");
        return;
    }
    if (cars[index].violations < 999999) cars[index].violations++;
    printf("Shine zurchliin too: %d\n", cars[index].violations);
}

static void showMenu(void)
{
    puts("\n=== Mashinii burtgel ba yavah erh ===");
    puts("1. Mashin nemekh");
    puts("2. Buh mashin harakh");
    puts("3. Garaгaar yavah erhtei mashin shuuх");
    puts("4. Dugaaraar haih");
    puts("5. Zurchliin toogoor erembeleh");
    puts("6. Zurchil burtgeh");
    puts("7. Hadgalaad garah");
}
