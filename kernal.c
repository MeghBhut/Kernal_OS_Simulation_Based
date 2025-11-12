#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <direct.h>
#include <time.h>

typedef struct Process {
    int pid;
    char name[50];
    char memory;
    time_t start_time;
    time_t end_time;
    int is_running;
} Process;
Process process_table[1000];
int process_count = 0;

void start_process(const char *name, int memory) {
    if (process_count >= 1000) {
        printf("Cannot start more processes!\n");
        return;
    }

    Process p;
    p.pid = process_count + 1;
    strcpy(p.name, name);
    p.memory = memory;
    p.start_time = time(NULL); // current time
    p.is_running = 1;

    process_table[process_count++] = p;

    printf("Process '%s' started with PID %d\n", name, p.pid);
}

void stop_process(int pid) {
    for (int i = 0; i < process_count; i++) {
        if (process_table[i].pid == pid && process_table[i].is_running) {
            process_table[i].end_time = time(NULL);
            process_table[i].is_running = 0;
            printf("Process '%s' (PID %d) stopped.\n", process_table[i].name, pid);
            return;
        }
    }
    printf("Process with PID %d not found or already stopped.\n", pid);
}

void list_processes() {
    printf("PID\tName\tStatus\tMemory\tDuration\n");
    for (int i = 0; i < process_count; i++) {
        Process p = process_table[i];
        char *status = p.is_running ? "Running" : "Stopped";
        time_t end = p.is_running ? time(NULL) : p.end_time;
        printf("%d\t%s\t%s\t%dMB\t%ld sec\n",
               p.pid, p.name, status, p.memory, end - p.start_time);
    }
}

int folder_exists(const char *path)
{
    struct stat info;

    if (stat(path, &info) != 0)
        return 0;
    else if (info.st_mode & S_IFDIR)
        return 1;
    else
        return 0;
}
void Header()
{
    printf("\n============= Welcome to MyKernalOS =============\n");
    printf("Type help for list of commands\n");
}

void sysinfo()
{
    printf("***System Information***\n");
    printf("Version - 0.1 (Console based)\n");
    printf("CPU     - Simulated x84_64\n");
    printf("RAM     - 4096 MB\n");
}

void cmd_list()
{
    printf("###### All Commands ######\n");
    printf("help        - list all commands.\n");
    printf("sysinfo     - print system information.\n");
    printf("clr         - clear and reset console.\n");
    printf("open        - open specific folder in directry.\n");
    printf("crtfolder   - Create Directory.\n");
    printf("crtfile     - Create File.\n");
    printf("strtprocess - Start new process.\n");
    printf("stopprocess - end old process.\n");
    printf("listprocess - list all process.\n");
}

void take_input(char *input, const char *loc)
{
    char temp[2000];
    printf("<%s> ", loc);
    fgets(temp, sizeof(temp), stdin);
    temp[strcspn(temp, "\n")] = '\0';
    strcpy(input, temp);
}

int main()
{
    char location[2000] = "MyKernalOS";
    char foldername[2000];
    char filename[2000];
    char processname[2000];
    char input[2000];
    Header();
    while (1)
    {
        take_input(input, location);
        if (strcmp(input, "back")==0)
        {
            strcpy(location,"MyKernalOS");
            continue;
        }
        if (strcmp(input, "help") == 0)
            cmd_list();
        if (strcmp(input, "sysinfo") == 0)
            sysinfo();
        if (strcmp(input, "clr") == 0)
        {
            system("cls");
            Header();
            continue;
        }
        if (sscanf(input, "open %1999s", foldername) == 1)
        {
            char path[2000];
            snprintf(path, sizeof(path), "%s/%s", location, foldername);

            if (folder_exists(path))
            {
                strcpy(location, path);
                printf("Directory is changed to <%s>\n", location);
            }
            else
            {
                printf("Folder '%s' does not exist!\n", path);
            }
            continue;
        }
        if (sscanf(input, "open %1999s", foldername) == 1)
        {
            char path[2000];
            snprintf(path, sizeof(path), "%s/%s", location, foldername);

            if (folder_exists(path))
            {
                strcpy(location, path);
                printf("Directory is changed to <%s>\n", location);
            }
            else
            {
                printf("Folder '%s' does not exist!\n", path);
            }
            continue;
        }
        if (sscanf(input, "crtfolder %1999s", foldername) == 1)
        {
            char path[2000];
            snprintf(path, sizeof(path), "%s/%s", location, foldername);

            if (folder_exists(path))
            {
                printf("Directory already exisits.\n");
            }
            else
            {
                if (_mkdir(path) == 0)
                {
                    printf("Folder '%s' created successfully.\n", foldername);
                }
                else
                {
                    printf("Error creating File");
                }
            }
            continue;
        }
        if (sscanf(input, "crtfile %1999s", filename) == 1)
        {
            char path[2000];
            snprintf(path, sizeof(path), "%s/%s", location, filename);
            FILE *f = fopen(path, "r");
            if (f)
            {
                fclose(f);
                printf("file already exisits.\n");
            }
            else
            {
                fclose(f);
                f = fopen(path,"w");
                if (f)
                {
                    printf("file '%s' created successfully.\n", filename);
                }
                else
                {
                    printf("Error creating File");
                }
            }
            continue;
        }
        if (sscanf(input, "strtprocess %1999s", processname) == 1)
        {
            for (int i = 0; i < process_count; i++)
            {
                if (strcmp(process_table[i].name,processname)==0)
                {
                    printf("already named process exist try diferent name");
                }
                else
                {
                    int pid;
                    printf("enter pid: ");
                    scanf("%d",&pid);
                    strcpy(process_table[process_count].name,processname);
                    process_table[process_count].pid = pid;
                    process_table[process_count].start_time = time(NULL);
                    process_table[process_count].is_running = 1;
                }
            }
            continue;
        }
        if (sscanf(input, "stopprocess %1999s", processname) == 1)
        {
            for (int i = 0; i < process_count; i++)
            {
                if (strcmp(process_table[i].name,processname)==0)
                {
                    process_table[process_count].end_time = time(NULL);
                    process_table[process_count].is_running = 0;
                }
                else
                {
                    printf("no such name process try again");
                }
            }
            continue;
        }
        if (strcmp(input,"listprocesses"))
        {
            list_processes();
        }
        if (strcmp(input,"exit"))
        {
            break;
        }
    }
    return 0;
}