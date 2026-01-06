# Simple C Shell (CShell)

A lightweight, functional Unix shell written in C. This project implements the core mechanics of process management, command parsing, and dynamic memory allocation from the ground up.

## Features

* **Process Management**: Creates child processes using `fork()`, executes commands via `execvp()`, and ensures the parent waits for completion with `wait()`.
* **Dynamic Memory Management**: Implements a "stretchy" `argArray` that automatically doubles in size using `realloc()` to handle commands of any length.
* **Built-in Commands**: Includes custom logic for:
    * `cd [path]`: Changes the current working directory of the shell process.
    * `exit`: Safely deallocates all heap memory and terminates the shell.
* **Memory Safety**: Features a robust initialization and cleanup system to prevent memory leaks, including "waterfall" error handling during setup.

## Technical Implementation

### The Command Lifecycle
Every command entered follows a strict lifecycle within the shell:
1.  **Read**: Captures input using `fgets` into a 1024-byte buffer.
2.  **Parse**: Tokenizes the input string using `strtok`, dynamically resizing the argument pointer array as needed.
3.  **Identify**: Checks if the command is a "built-in" (run directly by the shell) or an external binary.
4.  **Execute**: Forks a child process and replaces its image with the target binary.



### Dynamic Resizing Logic
To handle commands with an unpredictable number of arguments, this shell monitors its internal capacity and doubles its allocated memory when a limit is reached. This ensures memory efficiency while maintaining high performance.

## How to Run

1.  **Clone the repository**:
    ```bash
    git clone [https://github.com/gio0git/my-shell.git](https://github.com/gio0git/my-shell.git)
    cd my-shell
    ```
2.  **Compile**:
    ```bash
    gcc -o cshell main.c
    ```
3.  **Run**:
    ```bash
    ./cshell
    ```

## Lessons Learned
* Managing separate virtual address spaces between parent and child processes.
* The importance of `fflush(stdout)` for interactive CLI responsiveness.
* Safe use of `realloc` with temporary pointers to prevent memory corruption on failure.

## Future Goals
- [ ] Implement I/O Redirection (`>` and `<`).
- [ ] Support for Piping (`|`) between multiple commands.
- [ ] Signal handling (e.g., catching `Ctrl+C`).
- [ ] Command history.

---
*Created as part of a deep-dive into C Systems Programming.*