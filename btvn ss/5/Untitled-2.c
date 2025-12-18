#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_NAME_LENGTH 50
#define MAX_STUDENTS 5

typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
    int age;
    float gpa;
} Student;

// Hàm xóa bộ đệm stdin
void clearInputBuffer() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

// Hàm kiểm tra ID đã tồn tại trong danh sách sinh viên chưa
int isIDUnique(Student* students, int n, int id) {
    for (int i = 0; i < n; i++) {
        if (students[i].id == id)
            return 0; // Không unique
    }
    return 1; // Unique
}

// Hàm nhập số nguyên với kiểm tra hợp lệ
int inputInt(const char* prompt, int min, int max) {
    int val;
    char temp[128];
    char extra;
    while (1) {
        printf("%s", prompt);
        if (fgets(temp, sizeof(temp), stdin) == NULL) {
            printf("Loi nhap du lieu. Moi nhap lai!\n");
            continue;
        }
        // Kiểm tra số nguyên và không nhập thừa ký tự
        if (sscanf(temp, "%d %c", &val, &extra) != 1) {
            printf("Chi duoc nhap so! Moi nhap lai.\n");
            continue;
        }
        if (val < min || val > max) {
            printf("Gia tri nam trong khoang [%d, %d]. Moi nhap lai.\n", min, max);
            continue;
        }
        return val;
    }
}

// Hàm nhập một xâu ký tự không được để trống
void inputName(const char* prompt, char* dest, int maxlen) {
    while (1) {
        printf("%s", prompt);
        if (fgets(dest, maxlen, stdin) == NULL) {
            printf("Loi nhap du lieu. Moi nhap lai!\n");
            continue;
        }
        // Bỏ ký tự '\n' (nếu có)
        size_t len = strlen(dest);
        if (len > 0 && dest[len - 1] == '\n') dest[len - 1] = '\0';

        // Loại bỏ khoảng trắng đầu/cuối
        char *start = dest;
        while (isspace((unsigned char)*start)) start++;
        char *end = dest + strlen(dest) - 1;
        while (end > start && isspace((unsigned char)*end)) *end-- = '\0';

        size_t valid_len = strlen(start);
        if (valid_len == 0) {
            printf("Khong duoc de trong ten! Moi nhap lai.\n");
            continue;
        }
        if (start != dest)
            memmove(dest, start, valid_len + 1);
        break;
    }
}

// Hàm nhập số thực với kiểm tra hợp lệ
float inputFloat(const char* prompt, float min, float max) {
    float val;
    char temp[128];
    char extra;
    while (1) {
        printf("%s", prompt);
        if (fgets(temp, sizeof(temp), stdin) == NULL) {
            printf("Loi nhap du lieu. Moi nhap lai!\n");
            continue;
        }
        // Kiểm tra số thực và không nhập thừa ký tự
        if (sscanf(temp, "%f %c", &val, &extra) != 1) {
            printf("Chi duoc nhap so thuc! Moi nhap lai.\n");
            continue;
        }
        if (val < min || val > max) {
            printf("Gia tri GPA nam trong khoang [%.2f, %.2f]. Moi nhap lai.\n", min, max);
            continue;
        }
        return val;
    }
}

// Hàm lưu danh sách sinh viên vào tệp students.txt
void saveToFile(const char* filename, Student* students, int n) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        printf("Khong the mo file de ghi!\n");
        return;
    }
    fprintf(fp, "%-4s %-19s %-4s %-4s\n", "ID", "| Name", "| Age", "| GPA");
    fprintf(fp, "--------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        fprintf(fp, "%-5d %-20s %-5d %-5.2f\n", students[i].id, students[i].name, students[i].age, students[i].gpa);
    }
    fclose(fp);
    printf("Da luu danh sach sinh vien vao file '%s'\n", filename);
}

// Hàm đọc danh sách sinh viên từ tệp
int loadFromFile(const char* filename, Student* students, int max_students) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        printf("Khong the mo file de doc!\n");
        return 0;
    }
    char line[256];
    int count = 0;

    // Bỏ qua hai dòng tiêu đề đầu tiên của file
    fgets(line, sizeof(line), fp);
    fgets(line, sizeof(line), fp);

    while (fgets(line, sizeof(line), fp) && count < max_students) {
        if (sscanf(line, "%d %19s %d %f", 
            &students[count].id, students[count].name, &students[count].age, &students[count].gpa) == 4) {
            // Kiểm tra trùng ID trong file (mặc định file không chứa ID trùng, nhưng phòng ngừa)
            if (isIDUnique(students, count, students[count].id)) {
                count++;
            }
        }
    }
    fclose(fp);
    return count;
}

// Hàm tìm sinh viên theo ID
Student* searchStudentByID(Student* students, int n, int id) {
    if (id <= 0) return NULL; // ID hợp lệ phải > 0
    for (int i = 0; i < n; ++i) {
        if (students[i].id == id) {
            return &students[i];
        }
    }
    return NULL;
}

// Hàm hiển thị danh sách sinh viên
void printStudentList(Student* students, int n) {
    printf("\n%-4s %-19s %-4s %-4s\n", "ID", "| Name", "| Age", "| GPA");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%-5d %-20s %-5d %-5.2f\n", students[i].id, students[i].name, students[i].age, students[i].gpa);
    }
}

// Hàm thêm sinh viên (vẫn giữ, nhưng tắt vai trò ở menu vì đã có sẵn nhân viên)
void addStudents(Student* students, int* n) {
    int num;
    num = inputInt("Nhap so luong sinh vien muon them (toi da 5): ", 1, MAX_STUDENTS);
    *n = num;
    for (int i = 0; i < num; i++) {
        printf("Nhap thong tin cho sinh vien thu %d:\n", i + 1);

        // --- Không cho phép nhập ID trùng ---
        int input_id;
        while (1) {
            input_id = inputInt("\tID: ", 1, 1000000); // ID phải >0 và duy nhất
            if (isIDUnique(students, i, input_id)) {
                students[i].id = input_id;
                break;
            } else {
                printf("ID nay da ton tai! Moi nhap mot ID khac.\n");
            }
        }
        // -------------------------------------

        inputName("\tTen: ", students[i].name, MAX_NAME_LENGTH);
        students[i].age = inputInt("\tTuoi: ", 1, 150);
        students[i].gpa = inputFloat("\tGPA: ", 0.0f, 4.0f);
    }
    printf("Da nhap thong tin %d sinh vien!\n", num);
}

// Menu chương trình
void menu() {
    printf("\n======= CHUONG TRINH QUAN LY SINH VIEN =======\n");
    printf("1. (KHONG SU DUNG) Nhap danh sach sinh vien\n");
    printf("2. Hien thi danh sach sinh vien\n");
    printf("3. Luu danh sach vao file\n");
    printf("4. Doc danh sach tu file\n");
    printf("5. Tim kiem sinh vien theo ID\n");
    printf("0. Thoat\n");
    printf("==============================================\n");
}

int main() {
    // Để sẵn 5 nhân viên ngẫu nhiên có ID từ 1 đến 5
    Student students[MAX_STUDENTS] = {
        {1, "NguyenVanA", 25, 3.4f},
        {2, "LeThiB", 32, 3.9f},
        {3, "TranVanC", 28, 2.8f},
        {4, "PhamThiD", 40, 3.2f},
        {5, "HoangVanE", 22, 3.0f},
    };
    int n = 5; // đã có sẵn 5 nhân viên
    int loaded = 0; // cờ đã đọc từ file
    int running = 1;

    while (running) {
        menu();
        int choice = inputInt("Moi chon chuc nang: ", 0, 5);

        switch (choice) {
        case 1:
            printf("Danh sach nhan vien da duoc khoi tao san!\n");
            //addStudents(students, &n); // không cho nhập mới
            break;
        case 2:
            if (n == 0)
                printf("Danh sach sinh vien rong. Hay nhap du lieu truoc!\n");
            else
                printStudentList(students, n);
            break;
        case 3:
            if (n == 0)
                printf("Khong co sinh vien de luu. Hay nhap du lieu truoc!\n");
            else
                saveToFile("students.txt", students, n);
            break;
        case 4: {
            int read_n = loadFromFile("students.txt", students, MAX_STUDENTS);
            if (read_n > 0) {
                n = read_n;
                loaded = 1;
                printf("Doc danh sach sinh vien tu file thanh cong!\n");
                printStudentList(students, n);
            } else {
                printf("Khong the doc duoc danh sach sinh vien.\n");
            }
            break;
        }
        case 5: {
            if (n == 0) {
                printf("Khong co sinh vien de tim. Hay nhap hoac doc tu file truoc!\n");
                break;
            }
            int search_id = inputInt("Nhap ID sinh vien can tim: ", 1, 1000000);
            Student* found = searchStudentByID(students, n, search_id);
            if (found) {
                printf("Tim thay sinh vien:\n");
                printf("%-4s %-19s %-4s %-4s\n", "ID", "| Name", "| Age", "| GPA");
                printf("--------------------------------------------------\n");
                printf("%-5d %-20s %-5d %-5.2f\n", found->id, found->name, found->age, found->gpa);
            } else {
                printf("Khong tim thay sinh vien voi ID = %d\n", search_id);
            }
            break;
        }
        case 0:
            printf("Thoat chuong trinh. Tam biet!\n");
            running = 0;
            break;
        default:
            printf("Lua chon khong hop le. Moi chon lai!\n");
            break;
        }
    }
    return 0;
}
