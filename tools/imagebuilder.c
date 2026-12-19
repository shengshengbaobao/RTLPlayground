/*
 * Adds data files into specified locations of an image, optionally creates
 * an index in the form of a header file
 */
#include "stdint.h"
#include "fcntl.h"
#include "sys/stat.h"
#include "unistd.h"
#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "argp.h"
#include "stdbool.h"


#define OFFSET 2
#define BANK0_SIZE 0x4000
#define BANK_SIZE 0xc000
#define BANK_STRIDE 0x10000

// Use a 4MB buffer, the maximum flash rom size
#define BUFFER_SIZE 0x400000
uint8_t buffer[BUFFER_SIZE];
FILE *inptr;
int outptr;

const char *argp_program_version = "imagebuilder 0.1";
const char *argp_program_bug_address = "<git@logicog.de>";
static char doc[] = "Create an image with multiple banks for RTL837X-based switches";
static char args_doc[] = "INPUT_IMAGE";
static struct argp_option options[] = {
    { "input", 'i', "FILE", 0, "Input file"},
    { 0 }
};


struct arguments {
        char *input_file;
};


static error_t parse_opt(int key, char *arg, struct argp_state *state)
{
	struct arguments *arguments = state->input;
	switch (key) {
	case 'i':
		arguments->input_file = arg;
		break;
	case ARGP_KEY_END:
		if (state->arg_num < 1)  // Expect 1 command line argument at end
			argp_usage(state);
		break;
	default:
		return ARGP_ERR_UNKNOWN;
    }
    return 0;
}


static struct argp argp = {
	options, parse_opt, args_doc, doc, 0, 0, 0
};


int main(int argc, char **argv)
{
	struct arguments arguments;
	int arg_index;

	arguments.input_file = NULL;

	argp_parse(&argp, argc, argv, 0, &arg_index, &arguments);

	memset(buffer, 0, BUFFER_SIZE);

	if (!arguments.input_file) {
		fprintf(stderr, "An input image is required (-i FILE)\n");
		return 5;
	}
	inptr = fopen(arguments.input_file, "rb");
	if (inptr == NULL) {
		printf("Cannot open input file %s\n", arguments.input_file);
		return 5;
	}

	long filesize = fseek(inptr, 0L, SEEK_END) ? -1 : ftell(inptr);
	rewind(inptr);
	printf("Input file size: %ld\n", filesize);
	if (filesize < BANK0_SIZE || filesize > BUFFER_SIZE) {
		fprintf(stderr, "Input image size is outside the supported range\n");
		return 5;
	}

	int nbanks = (filesize - BANK0_SIZE) / BANK_STRIDE;
	printf("Input file contains %d banks\n", nbanks+1);

	/* Verify the size of banks in input file:
	 * Bank 0: 0x00002 - 0x04000 <- 0x00000 - 0x03ffe
	 * Bank 1: 0x04000 - 0x10000 <- 0x14000 - 0x20000
	 * Bank 2: 0x10000 - 0x1c000 <- 0x24000 - 0x33000
	 * [...]
	 * by verifying whether other than 0-bytes are found in the input
	 * file after these ranges.
	 */
	size_t  bytes_read = fread(buffer, 1, filesize, inptr);
	fclose(inptr);
	if (bytes_read != (size_t)filesize) {
			printf("Error reading input file.\n");
			return 5;
	}
	if (buffer[0] != 2) {
			printf("Expected LJMP at offset 0.\n");
			return 5;
	}
	for (int b = BANK0_SIZE - OFFSET; b < BANK_STRIDE + BANK0_SIZE && b < filesize; b++) {
		if (buffer[b]) {
			printf("Error: Bank 0: code segment too large at 0x%x!\n", b);
			return 5;
		}
	}
	for (int bank = 1; bank <= nbanks; bank++) {
		int end = (bank + 1) * BANK_STRIDE;
		for (int b = end; b < end + BANK0_SIZE && b < filesize; b++) {
			if (buffer[b]) {
				printf("Error: Bank %d: code segment too large at 0x%x!\n", bank, b);
				return 5;
			}
		}
	}

	// Pack the validated bytes in place. The destination always precedes
	// the source for the banked segments.
	memmove(buffer + OFFSET, buffer, BANK0_SIZE - OFFSET);
	buffer[0] = 0x00;
	buffer[1] = 0x40;
	size_t pos = BANK0_SIZE;

	for (int bank = 1; bank <= nbanks; bank++) {
		size_t start = bank * BANK_STRIDE + BANK0_SIZE;
		size_t available = (size_t)filesize - start;
		size_t used = available < BANK_SIZE ? available : BANK_SIZE;
		memmove(buffer + pos, buffer + start, used);
		pos += used;
	}
	size_t output_size = (nbanks + 1) * BANK_STRIDE;
	memset(buffer + pos, 0, output_size - pos);

	outptr = creat(argv[arg_index], S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP);

	if (outptr < 0) {
		printf("Cannot open %s\n", argv[arg_index]);
		return 5;
	}

	ssize_t written = write(outptr, buffer, output_size);
	int close_status = close(outptr);

	if (written != (ssize_t)output_size || close_status < 0) {
		printf("Error writing output file.\n");
		return 5;
	}

	return 0;
}
