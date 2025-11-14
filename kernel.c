/*
===============================================================================
                            MyKernelOS - Simple OS Simulation
===============================================================================

Author: [Megh Bhut] <meghbhut90@gmail.com>
Date: [11/14/2025]
Version: 0.3

Description:
-------------
MyKernelOS is a simple, console-based operating system simulation written in C.
It features basic file system management, process management, and system 
information functionalities. This program allows users to interact with a 
simulated OS environment via a command-line interface (CLI), where they can 
perform tasks like creating files, directories, managing processes, and 
executing basic system operations.

This project is intended for educational purposes to demonstrate how basic 
operating system concepts can be simulated in a C-based environment.

Key Features:
-------------
1. **Process Management**:
   - Start, stop, and list processes.
   - Each process has a simulated PID, memory usage, and running status.

2. **File Management**:
   - Create, delete, move, and modify files.
   - Create and navigate directories.
   - Read file contents and write/append to files.

3. **Directory Navigation**:
   - Change directories using `cd` command.
   - Create new directories with `mkdir`.

4. **System Information**:
   - Display system information (version, CPU architecture, and RAM).

5. **Console Clearing**:
   - Clear the console and reset the interface using `clr` command.

Available Commands:
-------------------
- `help`        - Display list of all commands.
- `sysinfo`     - Display system information (version, CPU, RAM).
- `clr`         - Clear the console screen.
- `cd <folder>` - Change to the specified directory.
- `mkdir <name>`- Create a new directory.
- `touch <file>`- Create a new file.
- `cat <file>`  - Display contents of the specified file.
- `write <file> "<text>"` - Write text to the specified file.
- `append <file> "<text>"` - Append text to the specified file.
- `rm <file>`   - Remove the specified file.
- `mv <file>,<new_location>` - Move file to a new location.
- `run <name>`  - Start a new process with the specified name.
- `terminate <pid>` - Terminate a running process by its PID.
- `tasklist`    - List all running processes.
- `exit`        - Exit the program.

Installation:
-------------
1. Clone the repository:
   git clone https://github.com/yourusername/MyKernelOS.git

2. Compile the code:
   gcc -o MyKernelOS main.c

3. Run the program:
   ./MyKernelOS

===============================================================================
*/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <direct.h>
#include <time.h>

// Structures and variable defination.
typedef struct Process
{
    int pid;
    char name[50];
    char memory;
    time_t start_time;
    time_t end_time;
    int is_running;
} Process;
Process process_table[1000];
int process_count = 0;
// ======================Functions of Processes=========================
// Starting Process--->
void start_process(const char *name, int memory)
{
    if (process_count >= 1000)
    {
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
// Stoping Process--->
void stop_process(int pid)
{
    for (int i = 0; i < process_count; i++)
    {
        if (process_table[i].pid == pid && process_table[i].is_running)
        {
            process_table[i].end_time = time(NULL);
            process_table[i].is_running = 0;
            printf("Process '%s' (PID %d) stopped.\n", process_table[i].name, pid);
            return;
        }
    }
    printf("Process with PID %d not found or already stopped.\n", pid);
}
// Listing Processes
void list_processes()
{
    printf("PID\tName\tStatus\tMemory\tDuration\n");
    for (int i = 0; i < process_count; i++)
    {
        Process p = process_table[i];
        char *status = p.is_running ? "Running" : "Stopped";
        time_t end = p.is_running ? time(NULL) : p.end_time;
        printf("%d\t%s\t%s\t%dMB\t%ld sec\n",
               p.pid, p.name, status, p.memory, end - p.start_time);
    }
}

// ============================= checking Folder Existing ================================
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
// A header for every time console clear.
void Header()
{
    printf("\n============= Welcome to MyKernelOS =============\n");
    printf("Type help for list of commands\n");
}
// Information About Computer
void sysinfo()
{
    printf("***System Information***\n");
    printf("Version - 0.3 (Console based)\n");
    printf("CPU     - Simulated x84_64\n");
    printf("RAM     - 4096 MB\n");
}
// All commands List
void cmd_list()
{
    printf("###### All Commands ######\n");
    printf("help        - list all commands.\n");
    printf("sysinfo     - print system information.\n");
    printf("clr         - clear and reset console.\n");
    printf("cd          - open specific folder in directry.\n");
    printf("cat         - read given file.\n");
    printf("rm          - remove given file.\n");
    printf("write       - write content given file.\n");
    printf("append      - append content given file.\n");
    printf("mkdir       - Create Directory.\n");
    printf("touch       - Create File.\n");
    printf("mv          - Move File.\n");
    printf("run         - Start new process.\n");
    printf("terminate   - end old process.\n");
    printf("listprocess - list all process.\n");
    printf("exit        - end program\n");
}
// User input Taking Function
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
    char location[2000] = "MyKernelOS";
    char newlocation[2000];
    char foldername[2000];
    char file[2000], text[1500];
    char filename[2000];
    char processname[2000];
    char input[2000];
    Header();
    while (1)
    {
        take_input(input, location);
        // ======================= Navigation and Helping Commands =======================
        if (strcmp(input, "back") == 0)
        {
            strcpy(location, "MyKernelOS");
            continue;
        }
        if (strcmp(input, "help") == 0)
        {
            cmd_list();
            continue;
        }
        if (strcmp(input, "sysinfo") == 0)
        {
            sysinfo();
            continue;
        }
        if (strcmp(input, "clr") == 0)
        {
            system("cls");
            Header();
            continue;
        }
        if (strcmp(input, "exit") == 0)
        {
            break;
        }
        if (sscanf(input, "cd %1999s", foldername) == 1)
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
        // ===================== Making File and Directory ========================
        if (sscanf(input, "mkdir %1999s", foldername) == 1)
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
        if (sscanf(input, "touch %1999s", filename) == 1)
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
                f = fopen(path, "w");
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
        // ========================= Reading And writing File ==========================
        if (sscanf(input, "cat %1999s", filename) == 1)
        {
            char path[2000];
            snprintf(path, sizeof(path), "%s/%s", location, filename);
            FILE *f = fopen(path, "r");
            if (!f)
            {
                printf("File '%s' not found.\n", filename);
            }
            else
            {
                char line[1024];
                printf("---- Contents of %s ----\n", filename);
                while (fgets(line, sizeof(line), f))
                {
                    printf("%s", line);
                }
                fclose(f);
                printf("\n------------------------\n");
            }
            continue;
        }
        if (sscanf(input, "write %1999s \"%1499[^\"]\"", file, text) == 2)
        {
            char path[2000];
            snprintf(path, sizeof(path), "%s/%s", location, file);
            FILE *f = fopen(path, "w");
            if (f)
            {
                fprintf(f, "%s\n", text);
                fclose(f);
                printf("Written to '%s'.\n", file);
            }
            else
            {
                printf("Error writing to '%s'.\n", file);
            }
            continue;
        }
        if (sscanf(input, "append %1999s \"%1499[^\"]\"", file, text) == 2)
        {
            char path[2000];
            snprintf(path, sizeof(path), "%s/%s", location, file);
            FILE *f = fopen(path, "a");
            if (f)
            {
                fprintf(f, "%s\n", text);
                fclose(f);
                printf("Appended to '%s'.\n", file);
            }
            else
            {
                printf("Error appending to '%s'.\n", file);
            }
            continue;
        }
        // ================================= File Managment ===========================
        if (sscanf(input, "rm %1999s", filename) == 1)
        {
            char path[2000];
            snprintf(path, sizeof(path), "%s/%s", location, filename);
            if (remove(path) == 0)
            {
                printf("File '%s' deleted successfully.\n", filename);
            }
            else
            {
                printf("Failed to delete '%s'.\n", filename);
            }
            continue;
        }
        if (sscanf(input, "mv %1999[^,],%1999[^\n]", file, newlocation)==2)
        {
            char path[2000];
            char newpath[2000];

            snprintf(path, sizeof(path), "%s/%s", location, file);
            snprintf(newpath, sizeof(newpath), "%s/%s", newlocation, file);
            FILE *f = fopen(path, "r");
            if (!f)
            {
                printf("File '%s' not found.\n", path);
                continue;
            }
            fclose(f);
            if (rename(path, newpath) == 0)
                printf("File moved successfully.\n");
            else
                printf("Error moving file.\n");

            continue;
        }
        // ======================= Process Managment ===========================
        if (sscanf(input, "run %1999s", processname) == 1)
        {
            int mem;
            printf("Enter memory (in MB): ");
            if (scanf("%d", &mem) != 1)
            {
                printf("Invalid memory input.\n");
                while (getchar() != '\n')
                    ;
                continue;
            }
            while (getchar() != '\n')
                ;
            start_process(processname, mem);
            continue;
        }
        if (sscanf(input, "terminate %1999s", processname) == 1)
        {
            int input_pid;
            printf("Enter Pid of process you want to remove: ");
            scanf("%d", &input_pid);
            stop_process(input_pid);
            continue;
        }
        if (strcmp(input, "tasklist") == 0)
        {
            list_processes();
            continue;
        }
    }
    return 0;
}
