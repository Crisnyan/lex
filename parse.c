#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <stdbool.h>

#define MAX_SIZE 8192
#define T_FLAG 0
#define N_FLAG 1
#define V_FLAG 2
#define STDIN "stdin"

#define DEBUG 1
#define debug(fmt, ...) \
	do { if (DEBUG) fprintf(stderr, fmt, __VA_ARGS__); } while(0)

char *outname = "lex.yy.c";
FILE *output = NULL;
bool options[3] = {false, false, false};

int parse(FILE *f) {
	// NOTE: This way we can track within the same function which section we're in
	const char *sections[] = {"%{", "%}", "%%", "%%"};
	size_t read = 1;
	char buffer[MAX_SIZE];
	while ((read = fread(buffer, sizeof(char), sizeof(buffer), f)) && read > 0) 
			fwrite(buffer, sizeof(char), read, output);
err_bad_section:
}

int handle_file(char *name) {
	static bool first = true;
	FILE *f = NULL;
	if (first)
		output = fopen(outname, "w");
	if (!output)
		goto err_output;
	f = !strcmp(name, STDIN) ? stdin : fopen(name , "r");
	if (!f) {
		fprintf(stderr, "error opening file with name: %s\n", name);
		goto err_fileptr;
	}
	if (first)
		parse(f);
	// INFO: this happens with flex too -\_(-_-)_/-
	else {
		size_t read = 1;
		char buffer[MAX_SIZE];
		while ((read = fread(buffer, sizeof(char), sizeof(buffer), f)) && read > 0) 
				fwrite(buffer, sizeof(char), read, output);
	}
	first = false;
	fclose(f);
	f = NULL;
	return 0;

err_fileptr:
	debug("%s", "enters err_fileptr\n");
	fclose(output);
err_output:
	debug("%s", "enters err_output\n");
	if (first)
		first = false;
	return -1;
}

int parse_flags(char *flags) {
	size_t len = strlen(flags);
	debug("strlen flag: %zu\n", len);
	for (size_t i = 1; i < len; ++i) {
		debug("current flag: %c with i: %d\n", flags[i], (int)i);
		if (flags[i] != 'n' && flags[i] != 't' && flags[i] != 'v')
			goto err_flag_not_found;
		else if (flags[i] == 'n')
			options[N_FLAG] = true;
		else if (flags[i] == 't')
			options[T_FLAG] = true;
		else if (flags[i] == 'v')
			options[V_FLAG] = true;
	}
	return 0;

err_flag_not_found:
	debug("%s", "enters err_flag_not_found\n");
	return -1;
}

int main(int argc, char **argv) {
	bool after_flags = false;
	if (argc == 1) {
		fprintf(stderr, "usage: lex <file>\n");
		if (handle_file(STDIN) == -1)
			goto main_err;
		debug("flags received are: t = %d, n = %d, v = %d\n", options[T_FLAG], options[N_FLAG], options[V_FLAG]);
		return 0;
	}
	for (int i = 1; i < argc; ++i) {
		char *name = argv[i];
		size_t len = strlen(name);
		if (!after_flags && len > 1 && name[0] == '-') {
			if (parse_flags(argv[i]) == -1)
				goto main_err;
		}
		else {
			after_flags = true;
			if (len == 1 && name[0] == '-')
				argv[i] = STDIN;
			if (handle_file(argv[i]) == -1)
				goto main_err;
		}
	}
	if (output)
		fclose(output);
	return 0;
main_err:
	debug("%s", "enters main_err\n");
	remove(outname);
	return 1;
}
