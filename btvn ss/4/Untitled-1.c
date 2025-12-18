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

int main() {
    Student students[MAX_STUDENTS];
    int n;

    // Nhập số lượng sinh viên (chỉ cho phép nhập số, không nhập linh tinh)
    n = inputInt("Nhap so luong sinh vien (toi da 5): ", 1, MAX_STUDENTS);

    // Nhập thông tin cho từng sinh viên với kiểm tra đầu vào
    for (int i = 0; i < n; i++) {
        printf("Nhap thong tin cho sinh vien thu %d:\n", i + 1);
        students[i].id = inputInt("\tID: ", 1, 1000000); // ID phải >0

        inputName("\tTen: ", students[i].name, MAX_NAME_LENGTH);

        students[i].age = inputInt("\tTuoi: ", 1, 150); // Tuổi hợp lý

        students[i].gpa = inputFloat("\tGPA: ", 0.0f, 4.0f); // GPA hợp lệ (0-4 điểm)
    }

    // In danh sách sinh viên dưới dạng bảng
    printf("\n%-4s %-19s %-4s %-4s\n", "ID", "| Name", "| Age", "| GPA");
    printf("--------------------------------------------------\n");
    // Định nghĩa hàm đọc từ file và nạp vào mảng Student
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
                count++;
            }
        }
        fclose(fp);
        return count;
    }

    // Đọc lại danh sách từ file và in ra màn hình
    int n_from_file = loadFromFile("students.txt", students, MAX_STUDENTS);
    printf("\nDanh sach sinh vien doc tu file:\n");
    printf("%-4s %-19s %-4s %-4s\n", "ID", "| Name", "| Age", "| GPA");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < n_from_file; i++) {
        printf("%-5d %-20s %-5d %-5.2f\n", students[i].id, students[i].name, students[i].age, students[i].gpa);
    }

    // Gọi hàm lưu vào file
    saveToFile("students.txt", students, n);

    return 0;
}
