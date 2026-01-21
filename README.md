# minishell

A project to create a simple shell. It’s a deep dive into the inner workings of a command-line interface, process management, and signal handling.

---

### 💡 Key Features
* **Command Execution:** Executing binaries from the PATH or absolute/relative paths using `fork`, `execve`, and `waitpid`.
* **Pipelines:** Handling pipes `|` to connect the output of one command to the input of another.
* **Redirections:** Implementing `<`, `>`, `<<` (heredoc), and `>>`.
* **Built-ins:** Re-implementation of `echo`, `cd`, `pwd`, `export`, `unset`, `env`, and `exit`.
* **Environment Variables:** Managing a custom environment linked list, including variable expansion (`$VAR` and `$?`).
* **Signals:** Proper handling of `ctrl-c`, `ctrl-d`, and `ctrl-\` in both interactive and non-interactive modes.

---

### 🛠️ Compilation & Usage

This project uses a **Makefile** that automatically detects your architecture (Intel or Apple Silicon) to link the `readline` library correctly.

| Rule | Description |
| :--- | :--- |
| `make` | Compiles `minishell` with a custom progress bar. |
| `make debug` | Compiles with AddressSanitizer and debug symbols. |
| `make clean` | Removes object files and directories. |
| `make fclean` | Removes objects and the `minishell` binary. |
| `make re` | Recompiles the entire project. |

**Requirements:**
This project requires the `readline` library.
* **MacOS (Homebrew):** `brew install readline`

**To run the shell:**
```bash
./minishell
