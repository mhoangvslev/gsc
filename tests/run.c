// Runs tests/smoke.gsc and checks what it reports
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <gsc.h>

static int reported;

static void *allocate_memory(void *userdata, int size)
{
	(void)userdata;
	return malloc(size);
}

static void free_memory(void *userdata, void *ptr)
{
	(void)userdata;
	free(ptr);
}

static const char *read_file(void *userdata, const char *filename, int *status)
{
	static char source[4096];
	char path[256];
	(void)userdata;
	snprintf(path, sizeof(path), "%s.gsc", filename);
	FILE *fp = fopen(path, "rb");
	if(!fp)
	{
		*status = GSC_NOT_FOUND;
		return NULL;
	}
	size_t n = fread(source, 1, sizeof(source) - 1, fp);
	source[n] = '\0';
	fclose(fp);
	*status = GSC_OK;
	return source;
}

static int f_report(gsc_Context *ctx)
{
	reported = (int)gsc_get_int(ctx, 0);
	return 0;
}

int main(void)
{
	gsc_CreateOptions options = { 0 };
	options.allocate_memory = allocate_memory;
	options.free_memory = free_memory;
	options.read_file = read_file;
	options.main_memory_size = 256 * 1024 * 1024;
	options.string_table_memory_size = 4 * 1024 * 1024;
	options.temp_memory_size = 32 * 1024 * 1024;
	options.default_self = "level";
	options.max_threads = 64;

	gsc_Context *ctx = gsc_create(options);
	if(!ctx)
	{
		fprintf(stderr, "could not create a context\n");
		return 1;
	}
	gsc_add_tagged_object(ctx, "#level");
	gsc_set_global(ctx, "level");
	gsc_register_function(ctx, NULL, "report", f_report);

	if(gsc_compile(ctx, "smoke", 0) != GSC_OK || gsc_link(ctx) != GSC_OK)
	{
		fprintf(stderr, "could not compile smoke.gsc\n");
		return 1;
	}
	gsc_call(ctx, "smoke", "main", 0);
	for(int frame = 0; frame < 100 && gsc_update(ctx, 0.05f) != GSC_OK; frame++)
		;
	if(reported != 22)
	{
		fprintf(stderr, "smoke.gsc reported %d, expected 22\n", reported);
		return 1;
	}
	return 0;
}
