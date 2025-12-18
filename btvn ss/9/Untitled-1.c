#include <stdio.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_STUDENTS 100

typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
    int age;
    float gpa;
} Student;

/* ================= SORT GPA ================= */
void sortByGPA(Student *students, int n) {
    for (int i = 0; i < n - 1; ++i) {
        for (int j = 0; j < n - 1 - i; ++j) {
            if (students[j].gpa > students[j + 1].gpa) {
                Student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }
}

/* ================= INPUT ================= */
int isIDUnique(Student* students, int n, int id) {
    for (int i = 0; i < n; i++)
        if (students[i].id == id) return 0;
    return 1;
}

int inputInt(const char* prompt, int min, int max) {
    int val;
    char c;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &val) != 1) {
            printf("Chi duoc nhap so!\n");
            while ((c = getchar()) != '\n' && c != EOF);
            continue;
        }
        while ((c = getchar()) != '\n' && c != EOF);
        if (val < min || val > max) {
            printf("Gia tri trong [%d, %d]\n", min, max);
            continue;
        }
        return val;
    }
}

float inputFloat(const char* prompt, float min, float max) {
    float val;
    char c;
    while (1) {
        printf("%s", prompt);
        if (scanf("%f", &val) != 1) {
            printf("Nhap so thuc!\n");
            while ((c = getchar()) != '\n' && c != EOF);
            continue;
        }
        while ((c = getchar()) != '\n' && c != EOF);
        if (val < min || val > max) {
            printf("GPA trong [%.1f, %.1f]\n", min, max);
            continue;
        }
        return val;
    }
}

void inputName(const char* prompt, char* dest, int maxlen) {
    char temp[100];
    while (1) {
        printf("%s", prompt);
        fgets(temp, sizeof(temp), stdin);
        temp[strcspn(temp, "\n")] = 0;
        if (strlen(temp) == 0) {
            printf("Ten khong duoc rong!\n");
            continue;
        }
        strncpy(dest, temp, maxlen - 1);
        dest[maxlen - 1] = '\0';
        return;
    }
}

/* ================= CORE ================= */
void addStudents(Student* students, int* n) {
    if (*n >= MAX_STUDENTS) {
        printf("Danh sach da day!\n");
        return;
    }

    int maxAllow = (*n + 5 <= MAX_STUDENTS) ? 5 : MAX_STUDENTS - *n;
    int num = inputInt("Nhap so SV muon them (toi da 5): ", 1, maxAllow);

    for (int i = 0; i < num; i++) {
        printf("\nSinh vien %d:\n", i + 1);
        int id;
        do {
            id = inputInt("ID: ", 1, 1000000);
        } while (!isIDUnique(students, *n, id));

        students[*n].id = id;
        inputName("Ten: ", students[*n].name, MAX_NAME_LENGTH);
        students[*n].age = inputInt("Tuoi: ", 1, 150);
        students[*n].gpa = inputFloat("GPA: ", 0, 4);
        (*n)++;
    }
}

void printStudentList(Student* students, int n) {
    if (n == 0) {
        printf("Danh sach rong!\n");
        return;
    }
    printf("\n%-5s %-20s %-5s %-5s\n", "ID", "Name", "Age", "GPA");
    printf("----------------------------------\n");
    for (int i = 0; i < n; i++)
        printf("%-5d %-20s %-5d %-5.2f\n",
               students[i].id, students[i].name,
               students[i].age, students[i].gpa);
}

float calculateGPA(Student* students, int n) {
    float sum = 0;
    for (int i = 0; i < n; i++) sum += students[i].gpa;
    return (n == 0) ? 0 : sum / n;
}

/* ================= DELETE ================= */
int deleteStudentByID(Student* students, int* n, int id) {
    for (int i = 0; i < *n; i++) {
        if (students[i].id == id) {
            for (int j = i; j < *n - 1; j++)
                students[j] = students[j + 1];
            (*n)--;
            return 1;
        }
    }
    return 0;
}

/* ================= FILE ================= */
void saveToFile(const char* filename, Student* students, int n) {
    FILE* fp = fopen(filename, "w");
    if (!fp) {
        printf("Khong mo duoc file!\n");
        return;
    }
    fprintf(fp, "ID,Name,Age,GPA\n");
    for (int i = 0; i < n; i++)
        fprintf(fp, "%d,%s,%d,%.2f\n",
                students[i].id, students[i].name,
                students[i].age, students[i].gpa);
    fclose(fp);
}

int loadFromFile(const char* filename, Student* students) {
    FILE* fp = fopen(filename, "r");
    if (!fp) {
        printf("Khong mo duoc file!\n");
        return 0;
    }
    char line[256];
    int count = 0;
    fgets(line, sizeof(line), fp);
    while (fgets(line, sizeof(line), fp) && count < MAX_STUDENTS) {
        sscanf(line, "%d,%49[^,],%d,%f",
               &students[count].id,
               students[count].name,
               &students[count].age,
               &students[count].gpa);
        count++;
    }
    fclose(fp);
    return count;
}

/* ================= MENU ================= */
void menu() {
    printf("\n========== MENU ==========\n");
    printf("1. Them sinh vien\n");
    printf("2. Hien thi danh sach\n");
    printf("3. Luu vao file\n");
    printf("4. Doc tu file\n");
    printf("5. Tinh GPA trung binh\n");
    printf("6. Sap xep theo GPA\n");
    printf("8. Xoa sinh vien theo ID\n");
    printf("0. Thoat\n");
    printf("==========================\n");
}

/* ================= MAIN ================= */
int main() {
    Student students[MAX_STUDENTS] = {
        {1001, "Nguyen Van An", 20, 3.2},
        {1002, "Tran Thi Binh", 19, 3.6},
        {1003, "Le Van Cuong", 21, 2.8},
        {1004, "Pham Thi Dao", 20, 3.9},
        {1005, "Hoang Van Em", 22, 2.5},
        {1006, "Vo Thi Giang", 19, 3.4},
        {1007, "Dang Van Hung", 21, 3.0},
        {1008, "Bui Thi Hoa", 20, 3.7},
        {1009, "Do Van Kien", 23, 2.9},
        {1010, "Ngo Thi Lan", 18, 3.8}
    };

    int n = 10;          // đã có sẵn 10 sinh viên
    int running = 1;

    while (running) {
        menu();
        int choice = inputInt("Lua chon: ", 0, 8);
        char filename[100];

        switch (choice) {
        case 1:
            addStudents(students, &n);
            break;
        case 2:
            printStudentList(students, n);
            break;
        case 3:
            printf("Ten file: ");
            scanf("%99s", filename);
            while (getchar() != '\n');
            saveToFile(filename, students, n);
            break;
        case 4:
            printf("Ten file: ");
            scanf("%99s", filename);
            while (getchar() != '\n');
            n = loadFromFile(filename, students);
            break;
        case 5:
            printf("GPA TB: %.2f\n", calculateGPA(students, n));
            break;
        case 6:
            sortByGPA(students, n);
            printf("Da sap xep!\n");
            break;
        case 8: {
            int id = inputInt("Nhap ID can xoa: ", 1, 1000000);
            if (deleteStudentByID(students, &n, id))
                printf("Xoa thanh cong!\n");
            else
                printf("Khong tim thay ID!\n");
            break;
        }
        case 0:
            running = 0;
            printf("Tam biet!\n");
            break;
        }
    }
    return 0;
}

