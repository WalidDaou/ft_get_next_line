*This project has been created as part of the 42 curriculum by wdaou.*

# get_next_line

## Description

get_next_line returns the next line of a file descriptor every time it is called.

```c
char	*get_next_line(int fd);
```

The returned string includes the newline that ends the line, except for the last line of a file when that line has no newline. The function returns NULL when there is nothing left to read or when an error happens.

Files: `get_next_line.h`, `get_next_line.c`, `get_next_line_utils.c`.

## Instructions

Compile with a buffer size of your choice:

```
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 -I . get_next_line.c get_next_line_utils.c -o gnl
./gnl file.txt
```

BUFFER_SIZE defaults to 42 when it is not defined at compile time. Leak check:

```
valgrind --leak-check=full --show-leak-kinds=all ./gnl file.txt
```

On macOS the equivalent is `leaks --atExit -- ./gnl file.txt`.

## Algorithm

The function keeps a static stash that survives between calls. Each call first looks for a newline in the stash. If there is none, it reads BUFFER_SIZE bytes into an allocated buffer, appends them to the stash, and checks again. Once a newline is found, or once read returns 0, everything up to and including the newline is copied into a new string and returned. The bytes after the newline stay in the stash for the next call. When the stash becomes empty it is freed and set to NULL, so the next call starts clean. A read error or an allocation failure frees the stash and returns NULL.

The read buffer is allocated with malloc instead of living on the stack because BUFFER_SIZE can be very large, for example 10000000, and a stack buffer of that size would overflow. A static stash is necessary because read cannot rewind, and the only allowed functions are read, malloc and free.

One call costs O(BUFFER_SIZE + length of the returned line). Since every read is appended by recopying the stash, a long line read with BUFFER_SIZE=1 costs O(n²) in the line length. The extra space is one stash plus one read buffer. A linked list or a growing buffer could avoid the recopy, but with only malloc and free allowed the flat stash is simpler and easier to verify.

## Resources

* get_next_line subject, version 14.3
* `man 2 read`
* `man 3 malloc`
* 42 Norm
* Valgrind manual: https://valgrind.org/docs/manual/mc-manual.html

## AI usage

An AI assistant was used to review the finished code for edge cases, memory management, and readability.