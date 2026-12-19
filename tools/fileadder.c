/*
 * Adds data files into specified locations of an image, optionally creates
 * an index in the form of a header file
 */
#include "fcntl.h"
#include "sys/stat.h"
#include "unistd.h"
#include "dirent.h"
#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "argp.h"
#include "stdbool.h"
#include "stdarg.h"
#include "stdint.h"
#include "errno.h"
#include "zlib.h"

#define OFFSET 2

// Use a 4MB buffer, the same as the flash rom size
#define BUFFER_SIZE 0x400000
char buffer[BUFFER_SIZE];
// Individual files are read and optionally compressed via this temporary buffer
char scratch[BUFFER_SIZE];
FILE *inptr;
int outptr;
#define PATH_SIZE 20480
#define INDEX_SIZE 20480
#define DEF_SIZE 20480
char pathbuffer[PATH_SIZE];
char ibuf[INDEX_SIZE];
char dbuf[DEF_SIZE];
size_t defbuf_p;
size_t ibuf_p;
bool addsDir = false;
struct arguments arguments;

const char *argp_program_version = "fileadder 0.1";
const char *argp_program_bug_address = "<git@logicog.de>";
static char doc[] = "Adds a file or a directory of files into an image";
static char args_doc[] = "addfile [options] INPUT_IMAGE";
static struct argp_option options[] = {
    { "size", 's', "SIZE", 0, "Resize image"},
    { "limit", 'l', "ADDR", 0, "Upper limit of region added data must fit into"},
    { "output", 'o', "FILE", 0, "Output image file name instead of overwriting input image"},
    { "data", 'd', "FILE", 0, "File or directory to add to image"},
    { "address", 'a', "ADDR", 0, "Address where data is placed (default: 0x1fd000)"},
    { "prefix", 'p', "FILE", 0, "Prefix for header and index file generation"},
    { "bank", 'b', "BANKNAME", 0, "Generate #pragma with given bank-name"},
    { "gzip", 'z', 0, 0, "gzip-compress the added files"},
    { "no-terminator", 'n', 0, 0, "Insert a single file without a trailing NUL"},
    { 0 }
};


struct arguments {
	int size, limit, address;
	char *output_file;
	char *data_file;
	char *prefix;
	char *bank;
	bool overwrite;
	bool add_zero;
	bool gzip;
};


static int parse_bound(const char *arg, struct argp_state *state)
{
	char *end;
	int base = arg[0] == '0' && (arg[1] == 'x' || arg[1] == 'X') ? 16 : 10;
	errno = 0;
	long value = strtol(arg, &end, base);
	if (end == arg || *end || errno || value < 0 || value > BUFFER_SIZE)
		argp_error(state, "Invalid image bound: %s", arg);
	return value;
}


static error_t parse_opt(int key, char *arg, struct argp_state *state)
{
	struct arguments *arguments = state->input;
	switch (key) {
	case 'a':
		arguments->address = parse_bound(arg, state);
		break;
	case 's':
		arguments->size = parse_bound(arg, state);
		break;
	case 'l':
		arguments->limit = parse_bound(arg, state);
		break;
	case 'o':
		arguments->output_file = arg;
		arguments->overwrite = false;
		break;
	case 'd':
		arguments->data_file = arg;
		break;
	case 'p':
		arguments->prefix = arg;
		break;
	case 'n':
		arguments->add_zero = false;
		break;
	case 'b':
		arguments->bank = arg? arg : "BANK1";
		break;
	case 'z':
		arguments->gzip = true;
		break;
	default:
		return ARGP_ERR_UNKNOWN;
    }
    return 0;
}


static struct argp argp = {
	options, parse_opt, args_doc, doc, 0, 0, 0
};


int addfile(const char *name, char *dst, size_t cap)
{
	int dataptr = open(name, 0);
	if (dataptr < 0) {
		fprintf(stderr, "%s: ", name);
		perror("Cannot open file for reading");
		exit(5);
	}

	// Check the size on disk
	struct stat st;
	int result = fstat(dataptr, &st);
	if (result) {
		fprintf(stderr, "%s ", name);
		perror("Unable to stat file");
		exit(5);
	}

	// Ensure that the file actually fits into the destination so we don't silently truncate it
	if (st.st_size >= (off_t)cap) {
		fprintf(stderr, "%s: %jd byte file does not fit into %zu byte buffer\n", name, (intmax_t)st.st_size, cap);
		exit(5);
	}

	ssize_t data_read = read(dataptr, dst, cap);
	if (data_read < 0) {
		perror("Error reading file");
		exit(5);
	}
	close(dataptr);
	if (data_read != st.st_size) {
		fprintf(stderr, "%s: size changed while reading\n", name);
		exit(5);
	}

	return data_read;
}


/*
 * gzip-compresses len bytes at src into dst, writing at most cap bytes.
 * Returns the compressed size.
 */
int gzipBuffer(const char *src, int len, char *dst, size_t cap)
{
	z_stream zs;
	memset(&zs, 0, sizeof(zs));
	if (deflateInit2(&zs, Z_BEST_COMPRESSION, Z_DEFLATED, 15 + 16, 8,
			 Z_DEFAULT_STRATEGY) != Z_OK) {
		fprintf(stderr, "gzip: deflateInit2 failed\n");
		exit(5);
	}

	// Account for the gzip header and trailer
	uLong bound = deflateBound(&zs, len);
	unsigned char *out = malloc(bound);
	if (!out) {
		perror("malloc");
		exit(5);
	}

	zs.next_in = (Bytef *)src;
	zs.avail_in = len;
	zs.next_out = out;
	zs.avail_out = bound;
	if (deflate(&zs, Z_FINISH) != Z_STREAM_END) {
		fprintf(stderr, "gzip: deflate failed\n");
		exit(5);
	}
	int out_len = zs.total_out;
	deflateEnd(&zs);

	if ((size_t)out_len > cap) {
		fprintf(stderr, "gzip: would exceed output buffer by %zu bytes\n", (size_t)out_len - cap);
		exit(5);
	}
	memcpy(dst, out, out_len);
	free(out);
	return out_len;
}


int hasSuffix(const char *str, const char *suffix)
{
    if (!str || !suffix)
        return 0;

    size_t lenstr = strlen(str);
    size_t lensuffix = strlen(suffix);

    if (lensuffix >  lenstr)
        return 0;

    return strncmp(str + lenstr - lensuffix, suffix, lensuffix) == 0;
}


char *getMime(const char *name)
{
	if (hasSuffix(name, ".html"))
		return "mime_HTML";
	else if (hasSuffix(name, ".svg"))
		return "mime_SVG";
	else if (hasSuffix(name, ".ico"))
		return "mime_SVG";
	else if (hasSuffix(name, ".png"))
		return "mime_PNG";
	else if (hasSuffix(name, ".js"))
		return "mime_JS";
	else if (hasSuffix(name, ".css"))
		return "mime_CSS";
	return "mime_TXT";
}


static void append_index(char *buf, size_t cap, size_t *pos, const char *format, ...)
{
	va_list args;
	va_start(args, format);
	int written = vsnprintf(buf + *pos, cap - *pos, format, args);
	va_end(args);
	if (written < 0 || (size_t)written >= cap - *pos) {
		fprintf(stderr, "Asset index exceeds its buffer\n");
		exit(5);
	}
	*pos += written;
}


static void addidx(const char *name, int addr, int len)
{
	char s[256];
	size_t length = strlen(name);

	if (length >= sizeof(s)) {
		fprintf(stderr, "Asset name is too long: %s\n", name);
		exit(5);
	}
	for (size_t i = 0; i < length; i++)
		s[i] = name[i] == '.' ? '_' : name[i];
	s[length] = '\0';

	append_index(dbuf, sizeof(dbuf), &defbuf_p, "#define FDATA_START_%s 0x%x\n#define FDATA_SIZE_%s %d\n", s, addr, s, len);
	append_index(ibuf, sizeof(ibuf), &ibuf_p, "  {\"/%s\", FDATA_START_%s, FDATA_SIZE_%s, %s, %d},\n",
		     name, s, s, getMime(name), arguments.gzip);
	if (!strcmp(name, "index.html"))
		append_index(ibuf, sizeof(ibuf), &ibuf_p, "  {\"/\", FDATA_START_%s, FDATA_SIZE_%s, mime_HTML, %d},\n",
			     s, s, arguments.gzip);
}


static bool write_index(const char *suffix, const char *text)
{
	int length = snprintf(pathbuffer, sizeof(pathbuffer), "%s.%s", arguments.prefix, suffix);
	if (length < 0 || (size_t)length >= sizeof(pathbuffer)) {
		fprintf(stderr, "Asset index path is too long\n");
		return false;
	}
	FILE *output = fopen(pathbuffer, "w");
	if (output) {
		int result = fputs(text, output);
		if (!fclose(output) && result != EOF)
			return true;
	}
	perror(pathbuffer);
	return false;
}


int main(int argc, char **argv)
{
	int arg_index;
	char tmpfilename[] = "image_XXXXXX";
	struct stat s;

	arguments.add_zero = true;
	arguments.address = 0x1fd000;
	arguments.size = 0;
	arguments.limit = 0;
	arguments.overwrite = true;
	arguments.prefix = 0;
	arguments.bank = NULL;
	arguments.gzip = false;

	argp_parse(&argp, argc, argv, 0, &arg_index, &arguments);
	if (!arg_index)
		argp_usage (0);
	if (!arguments.data_file || arguments.address >= BUFFER_SIZE) {
		fprintf(stderr, "Invalid data file or image bounds\n");
		return 5;
	}

	memset(buffer, 0, BUFFER_SIZE);

	size_t filesize = 0;
	if (argv[arg_index]) {
		inptr = fopen(argv[arg_index], "rb");
		if (inptr == NULL) {
			printf("Cannot open input file %s\n", argv[arg_index]);
			return 5;
		}

		long input_size = fseek(inptr, 0L, SEEK_END) ? -1 : ftell(inptr);
		rewind(inptr);
		printf("Input file size: %ld\n", input_size);
		if (input_size <= 0 || input_size > BUFFER_SIZE) {
			fprintf(stderr, "Input image size is outside the supported range\n");
			return 5;
		}
		filesize = input_size;
		size_t bytes_read = fread(buffer, 1, sizeof(buffer), inptr);

		printf("Bytes read: %ld\n", bytes_read);

		if (bytes_read != filesize) {
			printf("Error reading input file.\n");
			return 5;
		}
		fclose(inptr);
	}

	// Add preambles to index and header file
	append_index(dbuf, sizeof(dbuf), &defbuf_p, "// This file is automatically generated, do not edit!\n\n"
		     "#ifndef FDATA_DEFS_H\n#define FDATA_DEFS_H\n\n#include \"stdint.h\"\n\n");
	append_index(dbuf, sizeof(dbuf), &defbuf_p,
			     "typedef enum mime_type_e {\n  mime_HTML = 0,\n  mime_SVG,\n  mime_ICO,\n  mime_PNG,\n  mime_JS,\n  mime_CSS,\n  mime_TXT\n} mime_type_t;\n\n");
	append_index(dbuf, sizeof(dbuf), &defbuf_p, "struct f_data {\n  __code const char *file;\n  uint32_t start;\n  uint16_t len;\n  mime_type_t mime;\n  uint8_t gzip;\n};\n\n");

	append_index(ibuf, sizeof(ibuf), &ibuf_p, "// This file is automatically generated, do not edit!\n\n");
	if (arguments.prefix)
		append_index(ibuf, sizeof(ibuf), &ibuf_p, "#include \"%s.h\"\n\n", arguments.prefix);
	if (arguments.bank)
		append_index(ibuf, sizeof(ibuf), &ibuf_p, "#pragma codeseg %s\n#pragma constseg %s\n\n", arguments.bank, arguments.bank);
	append_index(ibuf, sizeof(ibuf), &ibuf_p, " __code const char * __code const mime_strings[] = {\n  \"text/html\",\n  \"image/svg+xml\",\n"
		"  \"image/svg+xml\",\n  \"image/png\",\n  \"text/javascript\",\n  \"text/css\",\n  \"text/plain\"};\n\n");
	append_index(ibuf, sizeof(ibuf), &ibuf_p, "__code const struct f_data f_data[] = {\n");

	// Now that the beginning of the buffer is filled with out image, optionally resize the image
	if (filesize)
		filesize = arguments.size? arguments.size : filesize;

	int end_addr = 0;
	if (stat(arguments.data_file, &s) == 0 && S_ISDIR(s.st_mode)) {
		printf("Adding entries in directory %s\n", arguments.data_file);
		addsDir = true;
		struct dirent **entries;
		int n_entries = scandir(arguments.data_file, &entries, NULL, alphasort);
		if (n_entries < 0) {
			fprintf(stderr, "%s: ", arguments.data_file);
			perror("Error opening directory");
			return 5;
		}
		int addr = arguments.address;
		for (int e = 0; e < n_entries; e++)  {
			struct dirent *in_file = entries[e];
			snprintf(pathbuffer, PATH_SIZE, "%s/%s", arguments.data_file, in_file->d_name);
			if (stat(pathbuffer, &s) < 0) {
				fprintf(stderr, "%s: ", pathbuffer);
				perror("Stat failed");
				continue;
			}
			if (!S_ISREG(s.st_mode))
				continue;

			size_t data_read = addfile(pathbuffer, scratch, sizeof(scratch));
			if (arguments.gzip) {
				data_read = gzipBuffer(scratch, data_read, &buffer[addr], sizeof(buffer) - addr);
			} else {
				if (data_read > sizeof(buffer) - addr) {
					fprintf(stderr, "%s: data exceeds buffer by %zu bytes\n", pathbuffer, addr + data_read - sizeof(buffer));
					exit(5);
				}
				memcpy(&buffer[addr], scratch, data_read);
			}

			if (data_read > UINT16_MAX) {
				fprintf(stderr, "%s: encoded size %zu exceeds UINT16_MAX (%u)\n", pathbuffer, data_read, UINT16_MAX);
				exit(5);
			}

			if (data_read)
				printf("Data inserted from %s at 0x%x, size: %ld\n", pathbuffer, addr, data_read);

			addidx(in_file->d_name, addr, data_read);
			addr += data_read;
		}
		end_addr = addr;
		for (int e = 0; e < n_entries; e++)
			free(entries[e]);
		free(entries);
	} else {
		size_t data_read = addfile(arguments.data_file, &buffer[arguments.address], sizeof(buffer) - arguments.address);

		if (data_read) {
			if (arguments.add_zero) {
				buffer[arguments.address + data_read] = '\0';
				data_read++;
			}
			printf("Data inserted at 0x%x, size: %ld\n", arguments.address, data_read);
		}
		end_addr = arguments.address + data_read;
	}

	// Ensure that we've not overrun the region boundary (-l)
	if (arguments.limit > 0 && end_addr > arguments.limit) {
		fprintf(stderr, "Data ends at 0x%x, over limit 0x%x by %d bytes\n", end_addr, arguments.limit, end_addr - arguments.limit);
		return 5;
	}
	if (filesize && (size_t)end_addr > filesize) {
		fprintf(stderr, "Data ends at 0x%x beyond the image size %zu\n", end_addr, filesize);
		return 5;
	}

	append_index(ibuf, sizeof(ibuf), &ibuf_p, "  {0, 0, 0}\n};\n");
	append_index(dbuf, sizeof(dbuf), &defbuf_p, "#endif\n");

	if (filesize) {
		if (!arguments.overwrite)
			outptr = creat(arguments.output_file, S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP);
		else
			outptr = mkstemp(tmpfilename);

		if (outptr < 0) {
			printf("Cannot open %s\n", arguments.output_file);
			return 5;
		}
		ssize_t written = write(outptr, buffer, filesize);
		int close_status = close(outptr);

		if (written != (ssize_t)filesize || close_status < 0) {
			printf("Error writing output file.\n");
			if (arguments.overwrite)
				unlink(tmpfilename);
			return 5;
		}

		if (arguments.overwrite) {
			if (rename(tmpfilename, argv[arg_index])) {
				fprintf(stderr, "Rename of %s -> %s failed: %s\n", tmpfilename, argv[arg_index], strerror(errno));
				unlink(tmpfilename);
				return 5;
			}
		}
	}

	if (arguments.prefix) {
		if (!write_index("h", dbuf) || !write_index("c", ibuf))
			return 5;
	} else if (addsDir && !argv[arg_index]) {
		puts(dbuf);
		puts(ibuf);
	}
	return 0;
}
