# Library Management System (C)

A console-based Library Management System written in C. It manages a book catalog (add/update/remove/search/list) and a book-issue/return workflow tied to a student record file, using singly linked lists in memory and flat text files for persistence.

## Features

- **Book Catalog**
  - Add new books (auto-increments copy count if the book/author already exists)
  - Update book name or author by Book ID or Book Name
  - Remove book by Book ID or Book Name
  - Search book by Book ID, Book Name, or Author Name
  - List all books
- **Issue / Return Workflow**
  - Issue a book to a student (looked up from `student_record.txt`), decrementing copy count and recording a 15-day due date
  - Return an issued book
  - List all currently issued books
- **Persistence**
  - Book catalog persists to `data.text`
  - Issued-book records persist to `student_issue.txt`
  - Student records are read from `student_record.txt` (must be created separately)

## Project Structure

| File | Responsibility |
|---|---|
| `front.c` | `main()` — menu loop and dispatch to all modules |
| `struct.h` | Shared struct definitions (`add`, `Return`) and function prototypes |
| `issue.h` | Unused/legacy `student` struct |
| `date_st.h` | Returns current localtime as `struct tm*` (adjusted year/month) |
| `add.c` | Add a new book / merge copies into an existing entry |
| `update.c` | Update book name or author |
| `remove.c` | Delete a book by ID or name |
| `search.c` | Search books by ID, name, or author |
| `show.c` | Print the full catalog |
| `save.c` | Manual "save & confirm" prompt (prints catalog, does not write file) |
| `data_read.c` | Load `data.text` into the `add` linked list (`hptr`) |
| `data_store.c` | Write the `add` list to `data.text`; write the `Return` list to `student_issue.txt` |
| `print.c` | Fixed-width table row printer for book records (`pf`) |
| `issue_book.c` | Orchestrates the issue flow (search book → verify student → confirm) |
| `issue_record_search.c` | Book/student lookup helpers, `student_connect_book` (creates issue record), `issue_print` (fixed-width row printer for issue records) |
| `return.c` | Loads existing issue records on startup (`Return_book_record`), handles returning a book (`issue_return`) |
| `list_issued.c` | Prints all rows from `student_issue.txt` |

## Data Structures

```c
struct add {              // Book catalog node
    unsigned int id;
    unsigned int copy;
    char book[25];
    char author[25];
    struct add *next;
};

struct Return {            // Active book-issue record
    int student_id;
    char student_name[15];
    int book_id;
    char book[15];
    char author[15];
    char date[15];
    char due_date[15];
    struct Return *next;
};
```

Both lists are maintained as global singly linked lists (`hptr` for books, `rt_hptr` for issue records) and are rebuilt into memory from disk on every run.

## File Formats

**`data.text`** (book catalog, space-separated, one record per line):
```
<id> <book> <author> <copy>
```

**`student_record.txt`** (must exist for issuing to work; not created by this program):
```
<student_id> <student_name>
```

**`student_issue.txt`** (active issues):
```
<student_id> <student_name> <book_id> <book> <author> <issue_date> <due_date>
```

> Note: since fields are read with `%s`, book/author/student names **must not contain spaces**.

## Building

```bash
gcc front.c add.c update.c remove.c search.c show.c save.c \
    data_read.c data_store.c print.c issue_book.c \
    issue_record_search.c return.c list_issued.c \
    -o library
```

> `date_st.h` is included via `#include` (header-only, no separate compilation unit needed).

## Running

```bash
./library
```

Create an empty or seeded `student_record.txt` in the same directory beforehand if you want to test the issue/return flow, e.g.:
```
101 Alice
102 Bob
```

You'll then get an interactive menu:
```
1. Add New Book
2. Update Book Details
3. Remove Book
4. Search Book
5. View All Books
6. Issue Book
7. Return Book
8. List Issued Books
9. Save
10. Exit
```

## Known Issues / Limitations

These are worth fixing before using this beyond a coursework/demo context:

- **Unbounded `scanf`**: `scanf("%[^\n]s", temp->book)` and similar calls have no width limit, so input longer than the destination buffer (`book[25]`, `author[15]`, etc.) will overflow the buffer. Add width specifiers, e.g. `scanf(" %24[^\n]", temp->book)`.
- **Recursive `main()`**: nearly every module returns to the menu by calling `main()` again instead of looping, which grows the call stack indefinitely during a long session and can eventually crash.
- **Struct field size mismatch**: `struct add` uses `book[25]`/`author[25]`, but `struct Return` and `issue_print` use 15-character buffers for the same data — long titles/authors get truncated or overflow when an issue record is created.
- **`data_store()` opens the file with `"w"` then calls `rewind(fb)`** — redundant, and `rewind` isn't needed after a fresh `"w"` open (also unsafe if `fopen` failed, since `rewind(NULL)` is undefined behavior — the NULL check happens *after* the `rewind` call).
- **`save.c`'s `save()`** opens `data.text` with `"r+"` but never actually writes to it; it only reprints the in-memory catalog. It doesn't perform a real save — `data_store()` (triggered from menu option 9) is what actually persists data.
- **`flag==1;` typo in `return.c`** (`issue_return`) — this is a no-op comparison, not an assignment, so `flag` is never actually set to `1` there.
- **Global mutable state** (`hptr`, `rt_hptr`, `flag`, `rt_flag`, several `static` counters/arrays) is shared across modules, making the control flow harder to trace and the code non-reentrant.
- **No `free()` after `remove.c` deletes a `struct add` node** in some paths, and no cleanup of the linked lists on exit — acceptable for a short-lived CLI process but not for long-running use.
- **No input validation on menu option `scanf("%hi", &option)`** beyond the default case; malformed input can desync the prompt flow.
- **Reproducibility of book IDs**: `add()` uses `rand() % 10000` for the book ID, seeded once with `srand(getpid())`, which allows unlikely but possible ID collisions.

## Possible Improvements

- Replace recursive `main()` calls with a `while(1)` menu loop.
- Switch to `fgets` + `sscanf`/manual parsing instead of raw `scanf("%s", ...)` for all string input.
- Unify book/author field widths across `struct add`, `struct Return`, and the `issue.h` struct.
- Move global state into a single context struct passed between functions.
- Add a proper build system (`Makefile`) and separate `.o` compilation.
- Support book/author names containing spaces (the current text-file format can't represent this without a delimiter change, e.g. CSV with quoting).

