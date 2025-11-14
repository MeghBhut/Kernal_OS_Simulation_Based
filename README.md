# MyKernelOS

**MyKernelOS** is a simple, console-based operating system simulation written in C. It features basic file management, process management, and system information functionalities. It is designed for educational purposes and offers a basic shell-like interface for interacting with files and processes.

---

## Features

- **Process Management**:
  - Start, stop, and list processes.
  - Each process has a simulated PID, memory usage, and running status.

- **File System Operations**:
  - Create, delete, move, and modify files and directories.
  - Read file contents and write to or append to files.

- **Directory Navigation**:
  - Change directories using `cd`.
  - Create new directories with `mkdir`.

- **System Information**:
  - Display system info such as version, simulated CPU architecture, and RAM.

- **Clear Console**:
  - Clear the console screen to reset the interface.

---

## Installation

To get started with **MyKernelOS**, follow these steps:

### Prerequisites

- A C compiler (like GCC or Clang)
- Make sure you have a development environment with basic C libraries.

---

## Usage
Once the program is running, you will be presented with a command-line interface to interact with the simulated operating system. Below are the available commands:

### Available Commands
- `help` – List all available commands.
- `sysinfo` – Display system information (version, CPU, RAM).
- `clr` – Clear the console and reset the interface.
- `cd` <foldername> – Change the current directory to <foldername>.
- `mkdir` <foldername> – Create a new directory called <foldername>.
- `touch` <filename> – Create a new file named <filename>.
- `cat` <filename> – Display the contents of the file <filename>.
- `write` <filename> "<text>" – Write <text> into the file <filename>.
- `append` <filename> "<text>" – Append <text> to the file <filename>.
- `rm` <filename> – Delete the file <filename>.
- `mv` <filename>,<new_location> – Move the file <filename> to <new_location>.
- `run` <processname> – Start a new process with the name <processname> and memory usage (you - will be prompted to enter memory in MB).
- `terminate` <pid> – Terminate a running process by its PID.
- `tasklist` – List all running processes.
- `exit` – Exit the program.

---

## Sample Output

```bash
    ============= Welcome to MyKernelOS =============
    Type help for list of commands

    <MyKernelOS> help
    ###### All Commands ######
    help        - list all commands.
    sysinfo     - print system information.
    clr         - clear and reset console.
    cd          - open specific folder in directory.
    cat         - read given file.
    rm          - remove given file.
    write       - write content given file.
    append      - append content given file.
    mkdir       - Create Directory.
    touch       - Create File.
    mv          - Move File.
    run         - Start new process.
    terminate   - end old process.
    listprocess - list all process.
    exit        - end program

    <MyKernelOS> run myProcess
    Enter memory (in MB): 100
    Process 'myProcess' started with PID 1

    <MyKernelOS> tasklist
    PID   Name       Status     Memory   Duration
    1     myProcess  Running    100MB    12 sec
```

## Acknowledgements
- The project was developed for educational purposes and is based on concepts of operating systems and process management.

- Special thanks to open-source communities and contributors for their continuous support in advancing software development knowledge.

## Author

Name:- Megh Bhut
Email:- meghbhut90@gmail.com