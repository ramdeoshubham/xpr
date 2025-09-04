
# ✨ XPR - Command-Line String Manipulation Utility

**XPR** is a lightweight C program designed to work with text files.  
It allows you to **search, replace, append, and display** file contents with line numbers.  

Created primarily as a **learning and demonstration project** to explore command-line utilities and string handling in C.

Experiment, learn and extend it! 😎

---

## Installation

Compile the program using GCC:

```bash
gcc -o xpr xpr.c
````

Run it directly:

```bash
./xpr [file] [option] [arguments...]
```

---

## Options & Examples

- **Display file contents with line numbers (`-o`)**
    
    ```bash
    ./xpr sample.txt -o
    ```
    
- **Append a string to the file (`-a`)**
    
    ```bash
    ./xpr sample.txt -a "This is a new line"
    ```
    
- **Search for a string in the file (`-s`)**
    
    ```bash
    ./xpr sample.txt -s "apple"
    ```
    
- **Replace a string and save to a new file (`-r`)**
    
    ```bash
    ./xpr sample.txt -r "old" "new" output.txt
    ```
    
- **Help (`-h` or `--help`)**
    
    ```bash
    ./xpr -h
    ./xpr --help
    ```
    
- **Version (`-v` or `--version`)**
    
    ```bash
    ./xpr -v
    ./xpr --version
    ```
    

---

## License

This project is licensed under the **MIT License**.

