#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>

#define MAX_SIZE 8192

char *outname = "lex.yy.c";
FILE *output = NULL;
char options = 0;

int handle_file(char *name) {
	static bool first = true;
	FILE *f = NULL;
	char buffer[MAX_SIZE];
	if (first)
		output = fopen(outname, "w");
	if (!output)
		goto err_output;
	f = !strncmp(name, "stdin", fmin(strlen(name), strlen("stdin"))) ? stdin : fopen(name , "r");
	if (!f) {
		fprintf(stderr, "error opening file with name: %s\n", name);
		goto err_fileptr;
	}
	size_t read = 1;
	// INFO: this happens with flex too -\_(-_-)_/-
	while ((read = fread(buffer, sizeof(char), sizeof(buffer), f)) && read > 0) { 
		if (first)
			//parse();
			fwrite(buffer, sizeof(char), read, output);
		else
			fwrite(buffer, sizeof(char), read, output);
	}
	first = false;
	fclose(f);
	f = NULL;
	return 0;

err_fileptr:
	fclose(output);
err_output:
	return -1;
}

int main(int argc, char **argv) {
	bool after_flags = false;
	if (argc == 1) {
		// TODO: read from stdin
		fprintf(stderr, "usage: lex <file>\n");
		handle_file("stdin");
		return 0;
	}
	for (int i = 1; i < argc; ++i) {
		char *name = argv[i];
		size_t len = strlen(name);
		if (len == 1 && name[0] == '-')
			handle_file("stdin");
		else if (!after_flags && len > 0 && name[0] == '-')
			parse_flag(argv[i]);
		else if (len < 3 || !(name[len - 2] == '.' && name[len -1] == 'l')) {
			fprintf(stderr, "file should be of form <name>.l\n");
			goto err;
		}
		else {
			handle_file(argv[i]);
		}
	}
	fclose(output);
	return 0;
err:
	remove(outname);
	return 1;
}
