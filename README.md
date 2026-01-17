*This project has been created as part of the 42 curriculum by ajeloyan.*

## Description

The goal of this project is to program a function in C that returns a line read from a file descriptor.

This function allows reading a file line by line, regardless of the line size or the buffer size defined at compilation. This project serves as a fundamental introduction to the concept of **static variables** in C programming.

**Prototype:** `char *get_next_line(int fd);`

## Instructions

### Compilation

You must compile the project by defining the buffer size using the `-D BUFFER_SIZE=n` flag.

**For the mandatory part:**
```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
```

**For the bonus part:**
```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main_bonus.c -o gnl_bonus
```

### Execution

To run the program:
```bash
./gnl
```
(Ensure that the test files referenced in your main file, such as `test/variable_nls.txt`, exist before running).

## Algorithm Explanation

The algorithm relies on a static variable to store data that has been read but not yet returned between function calls.

1. **Reading (`read_stack`)**:  
   The function reads the file in blocks of `BUFFER_SIZE`. Each block is concatenated to an accumulator string (`line`) using `ft_strjoin` until a newline character (`\n`) is detected or the end of the file is reached.

2. **Extraction (`extract_stack`)**:  
   Once a newline is found, the part of the string from the beginning up to and including the `\n` is extracted. This is the line that will be returned.

3. **Cleaning (`clean_stack`)**:  
   Any characters remaining after the `\n` (the extra data read by `read`) are kept in the static variable and moved to the beginning of the buffer. This ensures the next call to `get_next_line` starts reading exactly where the previous one left off.

4. **Bonus Logic**:  
   To manage multiple file descriptors simultaneously, the static variable in the bonus version is handled as an array of buffers indexed by the file descriptor (`buffer_read[FD_MAX][BUFFER_SIZE]`). This allows the reading state of each file to be maintained independently.

## Resources

- Documentation: `man read`, `man malloc`, `man free`.  
- **AI Usage**: AI was used solely to assist in understanding the underlying concepts (specifically static variables and buffer management) and to help structure this documentation. 