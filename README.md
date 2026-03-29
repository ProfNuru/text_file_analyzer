# text_file_analyzer

A lightweight command-line tool written in C for analyzing text files. Supports line, word, and character counting, as well as string search with highlighted output.

## Build

```bash
gcc -o text_file_analyzer text_file_analyzer.c
```

## Usage

```bash
./text_file_analyzer <filepath> [OPTION]
```

## Options

| Option | Description |
|---|---|
| `line_count` | Returns the number of lines in the file |
| `word_count` | Returns the number of words in the file |
| `char_count` | Returns the number of characters in the file |
| `find_string_position <string>` | Returns the line number and index of the first occurrence of `<string>` |
| `find_string <string>` | Prints the line containing `<string>`, with `<string>` highlighted |

## Examples

```bash
# Count lines
./text_file_analyzer file.txt line_count

# Count words
./text_file_analyzer file.txt word_count

# Count characters
./text_file_analyzer file.txt char_count

# Find position of a string
./text_file_analyzer file.txt find_string_position "hello"

# Find and highlight a string in context
./text_file_analyzer file.txt find_string "hello"
```

## Source

| File | Description |
|---|---|
| `text_file_analyzer.c` | Main source file |
