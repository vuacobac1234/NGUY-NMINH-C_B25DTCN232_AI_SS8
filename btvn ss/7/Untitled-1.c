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

// =================== GPT GIẢI THÍCH THUẬT TOÁN SẮP XẾP =======================
// Thuật toán sắp xếp nổi bọt (Bubble Sort): 
// Lặp qua các phần tử nhiều lần, so sánh 2 phần tử liền kề, nếu phần tử phía trước có GPA lớn hơn thì đổi chỗ cho nhau. 
// Lặp lại quá trình đến khi mảng đã được sắp xếp tăng dần theo GPA.
// Điều này đảm bảo phần tử lớn nhất "nổi" về cuối dãy sau mỗi lượt duyệt.
// ============================================================================
void sortByGPA(Student *students, int n) {
    for (int i = 0; i < n-1; ++i) {
        for (int j = 0; j < n-1-i; ++j) {
            if (students[j].gpa > students[j+1].gpa) {
                // Hoán đổi hai sinh viên
                Student temp = students[j];
                students[j] = students[j+1];
                students[j+1] = temp;
            }
        }
    }
}

// Kiểm tra ID đã tồn tại chưa
int isIDUnique(Student* students, int n, int id) {
    for (int i = 0; i < n; i++) {
        if (students[i].id == id)
            return 0;
    }
    return 1;
}

// Nhập số nguyên có kiểm tra
int inputInt(const char* prompt, int min, int max) {
    int val;
    char c;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &val) != 1) {
            printf("Chi duoc nhap so! Moi nhap lai.\n");
            while ((c = getchar()) != '\n' && c != EOF); // Xóa bộ đệm
            continue;
        }
        while ((c = getchar()) != '\n' && c != EOF); // Xóa bộ đệm
        if (val < min || val > max) {
            printf("Gia tri nam trong khoang [%d, %d]. Moi nhap lai.\n", min, max);
            continue;
        }
        return val;
    }
}

// Nhập tên không để trống
void inputName(const char* prompt, char* dest, int maxlen) {
    char temp[MAX_NAME_LENGTH + 10];
    while (1) {
        printf("%s", prompt);
        if (fgets(temp, sizeof(temp), stdin) == NULL) {
            printf("Loi nhap du lieu. Moi nhap lai!\n");
            continue;
        }
        // Bỏ ký tự '\n'
        size_t len = strlen(temp);
        if (len > 0 && temp[len - 1] == '\n') temp[len - 1] = '\0';
        // Kiểm tra tên hợp lệ
        if (strlen(temp) == 0) {
            printf("Khong duoc de trong ten! Moi nhap lai.\n");
            continue;
        }
        strncpy(dest, temp, maxlen - 1);
        dest[maxlen - 1] = '\0';
        break;
    }
}

float inputFloat(const char* prompt, float min, float max) {
    float val;
    char c;
    while (1) {
        printf("%s", prompt);
        if (scanf("%f", &val) != 1) {
            printf("Chi duoc nhap so thuc! Moi nhap lai.\n");
            while ((c = getchar()) != '\n' && c != EOF);
            continue;
        }
        while ((c = getchar()) != '\n' && c != EOF);
        if (val < min || val > max) {
            printf("Gia tri GPA nam trong khoang [%.2f, %.2f]. Moi nhap lai.\n", min, max);
            continue;
        }
        return val;
    }
}

// Lưu danh sách sinh viên vào file
void saveToFile(const char* filename, Student* students, int n) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        printf("Khong the mo file de ghi!\n");
        return;
    }
    fprintf(fp, "ID,Name,Age,GPA\n");
    for (int i = 0; i < n; i++) {
        fprintf(fp, "%d,%s,%d,%.2f\n", students[i].id, students[i].name, students[i].age, students[i].gpa);
    }
    fclose(fp);
    printf("Da luu danh sach sinh vien vao file '%s'\n", filename);
}

// Đọc danh sách sinh viên từ file
int loadFromFile(const char* filename, Student* students, int max_students) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        printf("Khong the mo file de doc!\n");
        return 0;
    }
    char line[256];
    int count = 0;
    fgets(line, sizeof(line), fp); // Bỏ dòng tiêu đề
    while (fgets(line, sizeof(line), fp) && count < max_students) {
        if (sscanf(line, "%d,%49[^,],%d,%f", &students[count].id, students[count].name, &students[count].age, &students[count].gpa) == 4) {
            // Kiểm tra ID trùng
            if (isIDUnique(students, count, students[count].id)) {
                count++;
            }
        }
    }
    fclose(fp);
    return count;
}

// Tìm sinh viên theo ID
Student* searchStudentByID(Student* students, int n, int id) {
    for (int i = 0; i < n; ++i) {
        if (students[i].id == id) {
            return &students[i];
        }
    }
    return NULL;
}

// In danh sách sinh viên
void printStudentList(Student* students, int n) {
    if (n == 0) {
        printf("Danh sach sinh vien rong.\n");
        return;
    }
    printf("\n%-4s %-20s %-5s %-5s\n", "ID", "Name", "Age", "GPA");
    printf("---------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%-4d %-20s %-5d %-5.2f\n", students[i].id, students[i].name, students[i].age, students[i].gpa);
    }
}

float calculateGPA(Student* students, int n) {
    float sum = 0.0f;
    if (n == 0) return 0.0f;
    for (int i = 0; i < n; i++) {
        sum += students[i].gpa;
    }
    return sum / n;
}

// Thêm sinh viên mới
void addStudents(Student* students, int* n) {
    int num;
    if (*n >= MAX_STUDENTS) {
        printf("Danh sach da day, khong the them sinh vien moi!\n");
        return;
    }
    int maxAllow = (*n + 5 <= MAX_STUDENTS) ? 5 : (MAX_STUDENTS - *n);
    num = inputInt("Nhap so luong sinh vien muon them (toi da 5): ", 1, maxAllow);
    for (int i = 0; i < num; i++) {
        printf("Nhap thong tin cho sinh vien thu %d:\n", i + 1);
        int input_id;
        while (1) {
            input_id = inputInt("  ID: ", 1, 1000000);
            if (isIDUnique(students, *n + i, input_id)) {
                students[*n + i].id = input_id;
                break;
            } else {
                printf("ID da ton tai! Nhap lai.\n");
            }
        }
        inputName("  Ten: ", students[*n + i].name, MAX_NAME_LENGTH);
        students[*n + i].age = inputInt("  Tuoi: ", 1, 150);
        students[*n + i].gpa = inputFloat("  GPA: ", 0.0f, 4.0f);
    }
    *n += num;
    printf("Da nhap thong tin %d sinh vien!\n", num);
}

// Menu
void menu() {
    printf("\n========== MENU ==========\n");
    printf("1. Nhap danh sach sinh vien\n");
    printf("2. Hien thi danh sach sinh vien\n");
    printf("3. Luu danh sach vao file\n");
    printf("4. Doc danh sach tu file\n");
    printf("5. Tim kiem sinh vien theo ID\n");
    printf("6. Tinh GPA trung binh cua danh sach\n");
    printf("7. Sap xep sinh vien tang dan theo GPA\n");
    printf("0. Thoat\n");
    printf("==========================\n");
}

// ================================== TEST CASE ==============================
void testCaseGPAEqual() {
    printf("\n==== TEST CASE: GPA bằng nhau ====\n");
    Student students[3] = {
        {1, "A", 20, 3.0},
        {2, "B", 21, 3.0},
        {3, "C", 19, 3.0}
    };
    int n = 3;
    printf("Truoc khi sap xep:\n");
    printStudentList(students, n);
    sortByGPA(students, n);
    printf("Sau khi sap xep:\n");
    printStudentList(students, n);
}

void testCaseGPASorted() {
    printf("\n==== TEST CASE: GPA tăng dần sẵn ====\n");
    Student students[4] = {
        {1, "A", 20, 1.5},
        {2, "B", 21, 2.0},
        {3, "C", 22, 3.0},
        {4, "D", 23, 4.0}
    };
    int n = 4;
    printf("Truoc khi sap xep:\n");
    printStudentList(students, n);
    sortByGPA(students, n);
    printf("Sau khi sap xep:\n");
    printStudentList(students, n);
}
void testCaseGPARandom() {
    printf("\n==== TEST CASE: GPA ngẫu nhiên ====\n");
    Student students[5] = {
        {1, "A", 20, 3.5},
        {2, "B", 21, 2.8},
        {3, "C", 22, 3.9},
        {4, "D", 23, 1.7},
        {5, "E", 19, 4.0}
    };
    int n = 5;
    printf("Truoc khi sap xep:\n");
    printStudentList(students, n);
    sortByGPA(students, n);
    printf("Sau khi sap xep:\n");
    printStudentList(students, n);
}

// ============================ MAIN CHƯƠNG TRÌNH ===========================
int main() {
    Student students[MAX_STUDENTS] = {
        {1, "NguyenVanA", 25, 3.4f},
        {2, "LeThiB", 32, 3.9f},
        {3, "TranVanC", 28, 2.8f},
        {4, "PhamThiD", 40, 3.2f},
        {5, "HoangVanE", 22, 3.0f},
    };
    int n = 5;
    int running = 1;

    // Chạy test case tham khảo:
    testCaseGPAEqual();
    testCaseGPASorted();
    testCaseGPARandom();

    while (running) {
        menu();
        int choice = inputInt("Ban chon: ", 0, 7);

        switch (choice) {
        case 1:
            addStudents(students, &n);
            break;
        case 2:
            printStudentList(students, n);
            break;
        case 3:
            if (n == 0)
                printf("Khong co sinh vien de luu!\n");
            else
                saveToFile("students.txt", students, n);
            break;
        case 4: {
            int read_n = loadFromFile("students.txt", students, MAX_STUDENTS);
            if (read_n > 0) {
                n = read_n;
                printf("Doc du lieu thanh cong!\n");
                printStudentList(students, n);
            } else {
                printf("Khong the doc duoc danh sach sinh vien.\n");
            }
            break;
        }
        case 5: {
            if (n == 0) {
                printf("Khong co sinh vien de tim.\n");
                break;
            }
            int search_id = inputInt("Nhap ID can tim: ", 1, 1000000);
            Student* found = searchStudentByID(students, n, search_id);
            if (found) {
                printf("Tim thay sinh vien:\n");
                printf("%-4s %-20s %-5s %-5s\n", "ID", "Name", "Age", "GPA");
                printf("---------------------------------------------\n");
                printf("%-4d %-20s %-5d %-5.2f\n", found->id, found->name, found->age, found->gpa);
            } else {
                printf("Khong tim thay sinh vien voi ID = %d\n", search_id);
            }
            break;
        }
        case 6: {
            if (n == 0) {
                printf("Khong co sinh vien de tinh GPA.\n");
            } else {
                float avgGPA = calculateGPA(students, n);
                printf("GPA trung binh: %.2f\n", avgGPA);
            }
            break;
        }
        case 7:
            if (n == 0) {
                printf("Khong co sinh vien de sap xep!\n");
            } else {
                sortByGPA(students, n);
                printf("Da sap xep danh sach sinh vien theo GPA tang dan!\n");
                printStudentList(students, n);
            }
            break;
        case 0:
            running = 0;
            printf("Tam biet!\n");
            break;
        default:
            printf("Lua chon khong hop le!\n");
            break;
        }
    }
    return 0;
}
