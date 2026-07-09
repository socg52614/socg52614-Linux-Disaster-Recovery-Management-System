// 实训作业.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TASKS 100
#define MAX_PATH 256

typedef struct {
    char task_id[20];
    char source_path[MAX_PATH];
    char dest_path[MAX_PATH];
    char type[20];
    char status[20];
    char timestamp[50];
} BackupTask;

BackupTask tasks[MAX_TASKS];
int task_count = 0;

void save_task_to_db(BackupTask task) {
    FILE* fp = fopen("backup_tasks.txt", "a");
    if (fp == NULL) {
        perror("Error opening file");
        return;
    }
    fprintf(fp, "%s,%s,%s,%s,%s,%s\n",
        task.task_id, task.source_path, task.dest_path,
        task.type, task.status, task.timestamp);
    fclose(fp);
}

char* generate_task_id() {
    time_t now = time(NULL);
    struct tm* tm_info = localtime(&now);
    static char id[50];
    sprintf(id, "TASK_%d%02d%02d_%02d%02d%02d",
        tm_info->tm_year + 1900, tm_info->tm_mon + 1, tm_info->tm_mday,
        tm_info->tm_hour, tm_info->tm_min, tm_info->tm_sec);
    return id;
}

// 修改此处：将第三个参数改为 const char*
void perform_backup(char* source, char* dest, const char* type) {
    BackupTask task;
    strcpy(task.task_id, generate_task_id());
    strcpy(task.source_path, source);
    strcpy(task.dest_path, dest);
    strcpy(task.type, type);  // 安全，因为我们复制到非 const 数组
    strcpy(task.status, "SUCCESS");
    time_t now = time(NULL);
    strcpy(task.timestamp, ctime(&now));

    printf("正在执行%s备份：%s -> %s\n", type, source, dest);
    printf("备份完成！任务ID：%s\n", task.task_id);

    save_task_to_db(task);
    task_count++;
}

void perform_restore(char* image_path, char* target_disk) {
    printf("正在从镜像恢复系统：%s -> %s\n", image_path, target_disk);
    printf("恢复完成！请重启系统验证\n");
}

void view_backup_logs() {
    FILE* fp = fopen("backup_tasks.txt", "r");
    if (fp == NULL) {
        printf("暂无备份日志\n");
        return;
    }

    char line[200];
    printf("---------------- 备份日志 ----------------\n");
    printf("任务ID\t\t类型\t状态\t时间\t\t源路径\t\t目标路径\n");
    while (fgets(line, sizeof(line), fp)) {
        BackupTask task;
        sscanf(line, "%[^,],%[^,],%[^,],%[^,],%[^,],%[^\n]",
            task.task_id, task.source_path, task.dest_path,
            task.type, task.status, task.timestamp);
        printf("%s\t%s\t%s\t%s\t%s\t%s\n",
            task.task_id, task.type, task.status, task.timestamp,
            task.source_path, task.dest_path);
    }
    fclose(fp);
}

void show_menu() {
    printf("\n===== Linux灾备管理系统 =====\n");
    printf("1. 执行数据备份（增量）\n");
    printf("2. 执行系统恢复\n");
    printf("3. 查看备份日志\n");
    printf("4. 退出系统\n");
    printf("请选择操作（1-4）：");
}

int main() {
    int choice;
    char source_path[MAX_PATH], dest_path[MAX_PATH], image_path[MAX_PATH], target_disk[MAX_PATH];

    while (1) {
        show_menu();
        scanf("%d", &choice);
        getchar(); // 消耗换行符

        switch (choice) {
        case 1:
            printf("请输入源路径（如/data）：");
            fgets(source_path, sizeof(source_path), stdin);
            source_path[strcspn(source_path, "\n")] = 0;

            printf("请输入目标路径（如/backup/data）：");
            fgets(dest_path, sizeof(dest_path), stdin);
            dest_path[strcspn(dest_path, "\n")] = 0;

            // 现在可以直接传递字符串字面量
            perform_backup(source_path, dest_path, "增量");
            break;

        case 2:
            printf("请输入镜像路径（如/backup/system.img.gz）：");
            fgets(image_path, sizeof(image_path), stdin);
            image_path[strcspn(image_path, "\n")] = 0;

            printf("请输入目标磁盘（如/dev/sdb）：");
            fgets(target_disk, sizeof(target_disk), stdin);
            target_disk[strcspn(target_disk, "\n")] = 0;

            perform_restore(image_path, target_disk);
            break;

        case 3:
            view_backup_logs();
            break;

        case 4:
            printf("退出系统\n");
            exit(0);

        default:
            printf("无效选择，请重新输入\n");
        }
    }
    return 0;
}

// 运行程序: Ctrl + F5 或调试 >“开始执行(不调试)”菜单
// 调试程序: F5 或调试 >“开始调试”菜单

// 入门使用技巧: 
//   1. 使用解决方案资源管理器窗口添加/管理文件
//   2. 使用团队资源管理器窗口连接到源代码管理
//   3. 使用输出窗口查看生成输出和其他消息
//   4. 使用错误列表窗口查看错误
//   5. 转到“项目”>“添加新项”以创建新的代码文件，或转到“项目”>“添加现有项”以将现有代码文件添加到项目
//   6. 将来，若要再次打开此项目，请转到“文件”>“打开”>“项目”并选择 .sln 文件
