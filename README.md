*This project has been created as part of the 42 curriculum by mouabous.*

# get_next_line

## Description

get_next_line() returns the next line of a file descriptor each time it is called. The line includes the final `\n`, except when the end of the file is reached and the file does not end with one. When there is nothing left to read, or if an error happens, it returns NULL.

```c
char *get_next_line(int fd);
```

It works on regular files and on standard input. The goal of the project is to learn how file descriptors, `read()`, static variables and dynamic memory work. The only allowed functions are `read`, `malloc` and `free`.

The bonus part handles several file descriptors at the same time. You can alternate calls between fd 3 and fd 4 and each one keeps its own position.

## Instructions

Mandatory files: `get_next_line.c`, `get_next_line_utils.c`, `get_next_line.h`.
Bonus files: the same names with `_bonus` added.

The buffer size is set at compile time with `-D BUFFER_SIZE=n`. If the flag is not given, the default value is 42.

```
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c
```

Bonus:

```
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c
```

Example of `main.c`:

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("file.txt", O_RDONLY);
	line = get_next_line(fd);
	while (line)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
```

To read from the standard input, call `get_next_line(0)`.

## Algorithm

The function keeps a static pointer to a linked list of buffers. Each node stores the result of one `read()`: the data (`content`), the index of the first unread character (`from`), the end of the data (`to`) and the next node.

Each call does this:

1. Find the last node of the list (the tail).
2. Fill: if the list already contains a `\n`, nothing is read. Otherwise call `read()` for `BUFFER_SIZE` bytes, add a new node at the end, and look for a `\n` only in that new node. Repeat until a `\n` is found, the end of the file is reached (`read` returns 0), or an error happens (`read` returns -1).
3. Count the length of the line: the characters up to and including the first `\n`, or everything that is left at the end of the file.
4. Allocate `len + 1` bytes and copy the line, moving `from` forward. Every node that becomes empty is freed right away.
5. What is left after the `\n` stays in the static list for the next call.

Why this design:

- A static variable is needed because `read()` cannot be undone. What was read after the `\n` has to be kept somewhere until the next call.
- A linked list is used instead of one string that grows. Joining strings after every `read()` copies all the data again each time, which becomes very slow for a long line with a small buffer. With a list and a tail pointer, adding a buffer is constant time and each character is copied only once, into the final line.
- `from` and `to` avoid moving the leftover data. Taking characters out of a node only moves `from`.
- The function stops reading as soon as it sees a `\n`, so it never reads the whole file, as the subject asks.
- Empty nodes are freed as soon as they are used, so the memory stays small and there are no leaks.
- The newline search only looks at the new node after each `read()`, so a character is not scanned again and again.

With `BUFFER_SIZE=1` there are many small nodes but it still works. With a very large value (like 10000000) there is one big allocation per read, and it also works because the data is freed once used.

For the bonus, the static pointer becomes an array with one list per file descriptor (`head[1024]`), so each fd has its own leftover data.

Tested with `BUFFER_SIZE` values of 1, 2, 3, 7, 42, 9999 and 10000000, on empty files, files with and without a final `\n`, files with only newlines, long lines, and standard input, checked with valgrind.

## Resources

- `man 2 read`, `man 3 malloc`: https://man7.org/linux/man-pages/man2/read.2.html and https://man7.org/linux/man-pages/man3/malloc.3.html
- File descriptor: https://en.wikipedia.org/wiki/File_descriptor
- Static storage duration in C: https://en.cppreference.com/w/c/language/storage_duration
- Linked list: https://en.wikipedia.org/wiki/Linked_list

### Use of AI

I used an AI assistant (Chat gpt) to help me understand how static variables, file descriptors and `read()` behave, to review my code and point out bugs (wrong line length, memory leaks, edge cases with different `BUFFER_SIZE`), to create test cases, and to write this README. The code in the `.c` and `.h` files is my own work. I tested it and I can explain every function.
