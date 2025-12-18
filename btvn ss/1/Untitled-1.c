#include <stdio.h>

#define MAX_NAME_LENGTH 50

typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
    int age;
    float gpa;
} Student;

int main() {
    // Khởi tạo sẵn 3 sinh viên
    Student students[3] = {
        {1, "Nguyen Van A", 20, 3.5},
        {2, "Tran Thi B", 21, 3.8},
        {3, "Le Van C", 19, 3.2}
    };

    // In danh sách sinh viên dưới dạng bảng
    printf("%-4s %-19s %-4s %-4s\n", "ID", "| Name", "| Age", "| GPA");
    printf("--------------------------------------------------\n");
    for(int i = 0; i < 3; i++) {
        printf("%-5d %-20s %-5d %-5.2f\n", students[i].id, students[i].name, students[i].age, students[i].gpa);
    }

    return 0;
}
