#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#define MAX_COURSE 2
#define FILENAME "course.txt"

typedef struct {
    int id;
    char name[20];
    int courseNum;
    char courses[MAX_COURSE][30];
} Student;

typedef struct Node {
    Student data;
    struct Node *next;
} Node, *LinkList;

void showMenu();
void readFileToList(LinkList *L);
void inputStudents(LinkList *L);
void showStudents(LinkList L);
void findStudent(LinkList L);
void modifyStudent(LinkList L);
void addStudent(LinkList *L);
void deleteStudent(LinkList *L);
void sortStudents(LinkList L);
void writeListToFile(LinkList L);
void freeList(LinkList *L);
int getStudentCount(LinkList L);
void clearInput();

int main() {
    LinkList L = NULL;
    int choice;

    printf("===== 学生选修课管理系统 =====\n");
    system("pause");

    while (1) {
        system("cls");
        showMenu();
        printf("请输入操作序号：");
        scanf("%d", &choice);
        clearInput();

        switch (choice) {
            case 1:
                readFileToList(&L);
                printf("读取成功！");
                break;
            case 2:
                inputStudents(&L);
                break;
            case 3:
                showStudents(L);
                break;
            case 4:
                findStudent(L);
                break;
            case 5:
                modifyStudent(L);
                break;
            case 6:
                addStudent(&L);
                break;
            case 7:
                deleteStudent(&L);
                break;
            case 8:
                sortStudents(L);
                break;
            case 0:
                writeListToFile(L);
                freeList(&L);
                printf("数据已保存，系统退出！\n");
                return 0;
            default:
                printf("输入错误！");
                break;
        }
        printf("\n按回车键返回菜单...");
        getchar();
    }
}

void showMenu() {
    printf("\n========= 功能菜单 =========\n");
    printf("1. 从文件读取学生信息\n");
    printf("2. 录入学生信息\n");
    printf("3. 浏览所有学生\n");
    printf("4. 查找学生\n");
    printf("5. 修改学生信息\n");
    printf("6. 增加学生\n");
    printf("7. 删除学生\n");
    printf("8. 按学号排序\n");
    printf("0. 退出系统（自动保存）\n");
    printf("===========================\n");
}

void readFileToList(LinkList *L) {
    freeList(L);
    FILE *fp = fopen(FILENAME, "r");
    if (!fp) {
        printf("文件不存在！");
        return;
    }
    Student s;
    Node *p, *tail = NULL;
    int i;
    while (fscanf(fp, "%d %s %d ", &s.id, s.name, &s.courseNum) != EOF) {
        for (i = 0; i < s.courseNum; i++) {
            fscanf(fp, "%s ", s.courses[i]);
        }
        p = (Node *)malloc(sizeof(Node));
        p->data = s;
        p->next = NULL;
        if (*L == NULL) *L = p;
        else tail->next = p;
        tail = p;
    }
    fclose(fp);
}

// 修复后的录入：不清空 + 能正常追加 + 保存有效
void inputStudents(LinkList *L) {
    int n, i, j;
    Node *tail;

    // 找到链表尾部
    tail = *L;
    while (tail != NULL && tail->next != NULL) {
        tail = tail->next;
    }

    printf("请输入录入人数：");
    scanf("%d", &n);
    clearInput();

    for (i = 0; i < n; i++) {
        Node *p = (Node *)malloc(sizeof(Node));
        p->next = NULL;
        printf("\n第%d个学生\n", i + 1);
        printf("学号：");
        scanf("%d", &p->data.id);
        clearInput();
        printf("姓名：");
        gets(p->data.name);
        printf("选课数(0~2)：");
        scanf("%d", &p->data.courseNum);
        clearInput();

        if (p->data.courseNum < 0) p->data.courseNum = 0;
        if (p->data.courseNum > 2) p->data.courseNum = 2;

        for (j = 0; j < p->data.courseNum; j++) {
            printf("课程%d：", j + 1);
            gets(p->data.courses[j]);
        }
        if (*L == NULL)
            *L = p;
        else
            tail->next = p;
        tail = p;
    }
    printf("录入完成！");
}

void showStudents(LinkList L) {
    if (!L) {
        printf("暂无信息！");
        return;
    }
    Node *p = L;
    int i = 1;
    printf("\n=====================================================================\n");
    printf("序号   学号     姓名      选课数   课程1           课程2\n");
    printf("=====================================================================\n");
    while (p) {
        printf("%-4d %-8d %-10s %-8d ", i++, p->data.id, p->data.name, p->data.courseNum);
        printf("%-15s ", p->data.courseNum >= 1 ? p->data.courses[0] : "无");
        printf("%-15s ", p->data.courseNum >= 2 ? p->data.courses[1] : "无");
        printf("\n");
        p = p->next;
    }	 		
    printf("=====================================================================\n");
}

void findStudent(LinkList L) {
    if (!L) { printf("暂无数据！"); return; }
    int id;
    printf("输入学号：");
    scanf("%d", &id);
    Node *p = L;
    while (p && p->data.id != id) p = p->next;
    if (!p) printf("未找到！");
    else {
        printf("\n学号：%d\n姓名：%s\n选课数：%d\n", p->data.id, p->data.name, p->data.courseNum);
        for (int i = 0; i < p->data.courseNum; i++)
            printf("课程%d：%s\n", i + 1, p->data.courses[i]);
    }
}

void modifyStudent(LinkList L) {
    if (!L) { printf("无数据！"); return; }
    int id;
    printf("输入要修改的学号：");
    scanf("%d", &id);
    clearInput();
    Node *p = L;
    while (p && p->data.id != id) p = p->next;
    if (!p) { printf("未找到！"); return; }
    printf("新姓名：");
    gets(p->data.name);
    printf("选课数：");
    scanf("%d", &p->data.courseNum);
    clearInput();
    if (p->data.courseNum < 0) p->data.courseNum = 0;
    if (p->data.courseNum > 2) p->data.courseNum = 2;
    for (int i = 0; i < p->data.courseNum; i++) {
        printf("课程%d：", i + 1);
        gets(p->data.courses[i]);
    }
    printf("修改成功！");
}

void addStudent(LinkList *L) {
    Node *p = (Node *)malloc(sizeof(Node));
    p->next = NULL;
    printf("学号：");
    scanf("%d", &p->data.id);
    clearInput();
    printf("姓名：");
    gets(p->data.name);
    printf("选课数：");
    scanf("%d", &p->data.courseNum);
    clearInput();
    if (p->data.courseNum < 0) p->data.courseNum = 0;
    if (p->data.courseNum > 2) p->data.courseNum = 2;
    for (int i = 0; i < p->data.courseNum; i++) {
        printf("课程%d：", i + 1);
        gets(p->data.courses[i]);
    }
    if (!*L) *L = p;
    else {
        Node *tail = *L;
        while (tail->next) tail = tail->next;
        tail->next = p;
    }
    printf("添加成功！");
}
// 删除
void deleteStudent(LinkList *L) {
    if (!*L) {
        printf("无数据！");
        return;
    }
    int id;
    printf("输入删除学号：");
    scanf("%d", &id);
    clearInput();
    Node *pre = NULL, *cur = *L;
    while (cur && cur->data.id != id) {
        pre = cur;
        cur = cur->next;
    }
    if (!cur) {
        printf("未找到该学生！");
        return;
    }
    if (!pre) *L = cur->next;
    else pre->next = cur->next;
    free(cur);

    // 这里加上提示！
    printf("删除成功！");
}

void sortStudents(LinkList L) {
    int cnt = getStudentCount(L);
    if (cnt <= 1) { printf("无需排序！"); return; }
    Student *arr = (Student *)malloc(cnt * sizeof(Student));
    Node *p = L;
    for (int i = 0; i < cnt; i++) {
        arr[i] = p->data;
        p = p->next;
    }
    for (int i = 0; i < cnt - 1; i++) {
        for (int j = 0; j < cnt - i - 1; j++) {
            if (arr[j].id > arr[j + 1].id) {
                Student t = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = t;
            }
        }
    }
    p = L;
    for (int i = 0; i < cnt; i++) {
        p->data = arr[i];
        p = p->next;
    }
    free(arr);
    printf("排序完成！");
}

void writeListToFile(LinkList L) {
    FILE *fp = fopen(FILENAME, "w");
    Node *p = L;
    while (p) {
        fprintf(fp, "%d %s %d ", p->data.id, p->data.name, p->data.courseNum);
        for (int i = 0; i < p->data.courseNum; i++)
            fprintf(fp, "%s ", p->data.courses[i]);
        fprintf(fp, "\n");
        p = p->next;
    }
    fclose(fp);
}

int getStudentCount(LinkList L) {
    int c = 0;
    while (L) { c++; L = L->next; }
    return c;
}

void freeList(LinkList *L) {
    Node *p, *q;
    p = *L;
    while (p) {
        q = p->next;
        free(p);
        p = q;
    }
    *L = NULL;
}

void clearInput() {
    char c;
    while ((c = getchar()) != '\n' && c != EOF);
}
