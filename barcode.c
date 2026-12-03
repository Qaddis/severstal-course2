#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT 40

const char *data_array[44] = {
	"000110100", "100100001", "001100001", "101100000", "000110001",
	"100110000", "001110000", "000100101", "100100100", "001100100",
	"100001001", "001001001", "101001000", "000011001", "100011000",
	"001011000", "000001101", "100001100", "001001100", "000011100",
	"100000011", "001000011", "101000010", "000010011", "100010010",
	"001010010", "000000111", "100000110", "001000110", "000010110",
	"110000001", "011000001", "111000000", "010010001", "110010000",
	"011010000", "010000101", "110000100", "011000100", "010101000",
	"010100010", "010001010", "000101010", "010010100"
};

const char *alphabet = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ-. $/+%*";

int valid_char(char c) {
	c = toupper((unsigned char)c);

	for (int i = 0; i < 44; i++) {
		if (alphabet[i] == c) return i;
	}

	return -1;
}

char* wrap_text(const char *text) {
	int len = strlen(text);

	char *buffer = (char *)malloc(len + 3);
	if (!buffer) return NULL;

	buffer[0] = '*';
	strcpy(buffer + 1, text);

	int current_len = strlen(buffer);
	buffer[current_len] = '*';
	buffer[current_len + 1] = '\0';

	return buffer;
}

void audit_log(const char *str) {
	if (str) {
		printf("[AUDIT] Line length: %zu, first char: %c\n", strlen(str), str[0]);
	}
}

int encode_barcode(const char *input_text) {
	const char *status_msg = "Execution started";

	int errors = 0;
	for (int i = 0; input_text[i] != '\0'; i++) {
		if (valid_char(input_text[i]) == -1 || input_text[i] == '*') {
			fprintf(stderr, "Error: invalid character '%c' at position %d.\n", input_text[i], i + 1);
			errors++;
		}
	}

	if (errors > 0) {
		fprintf(stderr, "Barcode was not built: %d error(s) found.\n", errors);
		return 1;
	}

	char *full_text = wrap_text(input_text);
	if (!full_text) {
		fprintf(stderr, "Error: memory allocation failed!\n");
		return 1;
	}

	int len = strlen(full_text);
	int narrow = 1;
	int wide = 3;

	printf("\n[%s] Processing data...\n\n", status_msg);

	int total_width = 10;
	for (int i = 0; i < len; i++) {
		int idx = valid_char(full_text[i]);
		const char *pattern = data_array[idx];

		for (int j = 0; j < 9; j++) {
			total_width += (pattern[j] == '1') ? wide : narrow;
		}

		if (i < len - 1) {
			total_width += narrow;
		}
	}

	char *rendered_line = (char *)malloc(total_width * 4 + 1);
	if (!rendered_line) {
		fprintf(stderr, "Error: memory allocation failed!\n");
		free(full_text);
		return 1;
	}

	rendered_line[0] = '\0';
	for (int k = 0; k < 5; k++) strcat(rendered_line, " ");

	for (int i = 0; i < len; i++) {
		int idx = valid_char(full_text[i]);
		const char *pattern = data_array[idx];

		for (int j = 0; j < 9; j++) {
			int width = (pattern[j] == '1') ? wide : narrow;
			const char *block_str = (j % 2 == 0) ? "\xE2\x96\x88" : " ";

			for (int k = 0; k < width; k++) {
				strcat(rendered_line, block_str);
			}
		}

		if (i < len - 1) {
			for (int k = 0; k < narrow; k++) {
				strcat(rendered_line, " ");
			}
		}
	}
	for (int k = 0; k < 5; k++) strcat(rendered_line, " ");

	for (int row = 0; row < 8; row++) {
		printf("%s\n", rendered_line);
	}
	printf("\n");

	free(rendered_line);

	printf("Status: Rendering completed.\n");

	audit_log(full_text);

	free(full_text);

	return 0;
}

int main() {
	char text[MAX_INPUT + 2];

	printf("Enter string to encode: ");
	if (!fgets(text, sizeof(text), stdin)) {
		fprintf(stderr, "Error: no input!\n");
		return 1;
	}

	size_t len = strcspn(text, "\n");

	if (len > MAX_INPUT) {
		fprintf(stderr, "Error: input is too long (max %d characters)!\n", MAX_INPUT);
		return 1;
	}

	text[len] = '\0';

	if (len == 0) {
		fprintf(stderr, "Error: empty input!\n");
		return 1;
	}

	return encode_barcode(text);
}
