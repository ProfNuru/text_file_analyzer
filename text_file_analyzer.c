#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define BOLD    "\033[1m"
#define CYAN    "\033[36m"

typedef struct {
	const char* data;
	int size;
} String_View;

typedef struct {
	int line_number;
	int index_number;
	String_View line;
} String_Position;

String_View to_sv(const char *cstr){
	String_View sv = {
		.data = cstr,
		.size = strlen(cstr),
	};

	return sv;
}

void sv_chop_left(String_View *sv, int n){
	if(n > sv->size) n = sv->size;
	sv->data += n;
	sv->size -= n;
}

void sv_chop_right(String_View *sv, int n){
	if(n > sv->size) n = sv->size;
	sv->size -= n;
}

void sv_trim_left(String_View *sv){
	while(sv->size > 0 && isspace(sv->data[0])){
		sv_chop_left(sv, 1);
	}
}

void sv_trim_right(String_View *sv){
	while(sv->size > 0 && isspace(sv->data[sv->size-1])){
		sv_chop_right(sv, 1);
	}
}

void sv_trim(String_View *sv){
	sv_trim_left(sv);
	sv_trim_right(sv);
}

String_View chop_by_delim(String_View *sv, char delim){
	int i=0;
	while(i<sv->size && sv->data[i] != delim){
		i++;
	}

	if(i<sv->size){
		String_View res = {
			.data = sv->data,
			.size = i,
		};

		sv_chop_left(sv, i+1);

		return res;
	}

	String_View res = *sv;
	sv_chop_left(sv, sv->size);

	return res;
}

String_View chop_by_type(String_View *sv, int (*istype)(int c)){
	int i=0;
	while(i<sv->size && !istype(sv->data[i])){
		i++;
	}

	if(i<sv->size){
		String_View res = {
			.data = sv->data,
			.size = i,
		};

		sv_chop_left(sv, i+1);

		return res;
	}

	String_View res = *sv;
	sv_chop_left(sv, sv->size);

	return res;
}

size_t get_line_count(String_View *sv){
	size_t count = 0;
	while(sv->size > 0){
		String_View chopped = chop_by_delim(sv, '\n');
		count++;
	}

	return count;
}

size_t get_word_count(String_View *sv){
	sv_trim(sv);
	size_t count = 0;
	while(sv->size > 0){
		String_View chopped = chop_by_type(sv, isspace);
		count++;
	}

	return count;
}

size_t get_char_count(String_View *sv){
	sv_trim(sv);
	size_t count = 0;
	while(sv->size > 0){
		sv_chop_left(sv,1);
		count++;
	}

	return count;
}

String_Position find_string_position(String_View *sv, const char *str){
	static String_View result_line;
	String_View target_str = to_sv(str);
	
	int line = 0;
	while(sv->size > 0){
		String_View line_str = chop_by_delim(sv, '\n');
		result_line = line_str;

		int idx = 0;
		while(line_str.size > 0 && line_str.size >= target_str.size){

			bool found = true;
			for(int i=0; i<target_str.size; i++){
				if(target_str.data[i] != line_str.data[i]){
					found = false;
				}
			}
			if(found){
				String_Position res = {
					.line_number = line,
					.index_number = idx,
					.line = result_line,
				};
				return res;
			}
			sv_chop_left(&line_str, 1);
			idx++;
		}
		line++;
	}

	result_line = to_sv("");
	String_Position res = {
		.line_number = -1,
		.index_number = -1,
		.line = result_line,
	};

	return res;
}

void print_usage_info(const char *arg){
	printf("Usage: %s <filepath> [OPTIONS]\n", arg);
	printf("[OPTIONS]\n");
	printf("line_count: returns number of lines in text file\n");
	printf("word_count: returns number of words in text file\n");
	printf("char_count: returns number of characters in text file\n");
	printf("find_string_position <string>: returns position of first occurrence of <string>\n");
	printf("find_string <string>: returns all lines containing <string>\n");
}

void format_print(String_View line, String_View target_str, int position_index){
	String_View left_str = {
		.data = line.data,
		.size = position_index,
	};

	sv_chop_left(&line, position_index);
	sv_chop_left(&line, target_str.size);

	printf("String found in: %.*s"CYAN"%.*s"RESET"%.*s\n", left_str.size, left_str.data, target_str.size, target_str.data, line.size, line.data);
}

int main(int argc, char *argv[]){
	// ./analyze_txt line_count
	// ./analyze_txt word_count
	// ./analyze_txt char_count
	// ./analyze_txt find_string_position "string"
	// ./analyze_txt find_string "string"

	if(argc < 3){
		print_usage_info(argv[0]);
		return -1;
	}

	FILE *f = fopen(argv[1], "rb");
	size_t capacity = 1024*1024;
	char *buffer = malloc(capacity);
	size_t size = fread(buffer, 1, capacity, f);

	String_View s = {
		.data = buffer,
		.size = size,
	};

	if(argc == 3){
		// ./analyze_txt line_count
		// ./analyze_txt word_count
		// ./analyze_txt char_count
		if(strcmp(argv[2], "line_count") == 0){
			size_t count = get_line_count(&s);
			printf("%zu lines\n", count);
		}else if(strcmp(argv[2], "word_count") == 0){
			size_t count = get_word_count(&s);
			printf("%zu words\n", count);
		}else if(strcmp(argv[2], "char_count") == 0){
			size_t count = get_char_count(&s);
			printf("%zu Characters\n", count);
		}
		else{
			printf("Invalid arguments\n");
			print_usage_info(argv[0]);
			return -1;
		}
	} else if(argc == 4) {
		// ./analyze_txt find_string_position "string"
		// ./analyze_txt find_string "string"
		if(strcmp(argv[2], "find_string_position") == 0){
			String_Position position = find_string_position(&s, argv[3]);
			if(position.line_number==-1 && position.index_number==-1){
				printf("String, '%s', not found in file\n", argv[3]);
			}else{
				printf("String '%s' is on line %d at position %d\n", argv[3], position.line_number+1, position.index_number+1);
			}
		}else if(strcmp(argv[2], "find_string") == 0){
			String_Position position = find_string_position(&s, argv[3]);
			if(position.line_number==-1 && position.index_number==-1){
				printf("String, '%s', not found in file\n", argv[3]);
			}else{
				format_print(position.line, to_sv(argv[3]), position.index_number);
			}
		}
		else{
			printf("Invalid arguments\n");
			print_usage_info(argv[0]);
			return -1;
		}
	}

	return 0;
}
