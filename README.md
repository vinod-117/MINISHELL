# 🐚 Mini Shell

A custom Unix-like command line interpreter developed in C that replicates the basic behavior of a Linux shell using system calls like fork(), execvp(), waitpid(), pipe(), and signal handling.

---

# 🚀 Features

✅ Built-in command support  
✅ External command execution  
✅ Pipe (|) implementation  
✅ Job control (jobs, fg, bg)  
✅ Signal handling (Ctrl+C, Ctrl+Z)  
✅ Custom shell prompt (PS1)  
✅ Foreground & background process handling  
✅ Linked list based job management  

---

# ⚙️ Built-in Commands

```bash
cd
pwd
exit
jobs
fg
bg
echo $$
echo $?
echo $SHELL
```

Implemented using internal command handling logic.

---

# 🔧 System Calls Used

| System Call | Purpose |
|---|---|
| fork() | Create child process |
| execvp() | Execute external commands |
| waitpid() | Wait for child process |
| pipe() | Inter-process communication |
| dup2() | Input/output redirection |
| kill() | Send signals |
| getcwd() | Get current directory |
| chdir() | Change current directory |

---

# 🧠 Concepts Covered

- Linux System Programming
- Process Management
- Process Synchronization
- Signal Handling
- Inter Process Communication (IPC)
- Linked List
- Job Control

---

# 📂 Project Structure

```bash
MiniShell/
│── main.c
│── command.c
│── scan_input.c
│── header.h
│── ext_cmd.txt
│── README.md
```

---

# 🔄 Execution Flow

```text
User Input
    ↓
Command Parsing
    ↓
Check Command Type
    ↓
Built-in / External
    ↓
fork()
    ↓
execvp()
    ↓
waitpid()
```

---

# 🛠️ Compilation

```bash
gcc *.c -o minishell
```

---

# ▶️ Run

```bash
./minishell
```

---

# 💡 Sample Commands

```bash
pwd
cd ..
ls
ls | grep txt
echo $$
echo $?
echo $SHELL
jobs
fg
bg
```

---

# 🔗 Pipe Support

Supports execution of piped commands using pipe() and dup2().

Example:

```bash
ls | grep txt
```

Implemented inside external command execution module.

---

# ⚡ Signal Handling

Handles:

- SIGINT → Ctrl+C
- SIGTSTP → Ctrl+Z
- SIGCHLD → Child termination

Implemented using custom signal handlers.

---

# 🧵 Job Control

Supports:

- jobs → List stopped jobs
- fg → Bring job to foreground
- bg → Resume background job

Implemented using linked list data structure.

---

# 📋 External Commands

External commands are loaded from:

```bash
ext_cmd.txt
```

Examples include:

- ls
- cat
- grep
- ps
- pwd
- mkdir
- rm

---

# ⚠️ Limitations

- No I/O redirection (>, <)
- No support for && and ||
- Limited command parsing
- Basic background execution support
- Memory cleanup improvements needed

---

# 🚀 Future Enhancements

- Add I/O redirection
- Implement command history
- Dynamic PATH parsing
- Multiple pipe support
- Better error handling
- Advanced job scheduling

---

# 📚 Learning Outcomes

Through this project, I gained practical experience in:

- Linux internals
- Process lifecycle
- Signal handling
- Pipe implementation
- Job control
- System programming in C

---

# 👨‍💻 Author

Vinod Kumar M

Embedded Systems & Linux System Programming Enthusiast

```
