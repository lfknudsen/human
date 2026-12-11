#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
const double bytes_per_kb = 1024.0;
const char *const units[] = {"B", "KiB", "MiB", "GiB", "TiB"};
const char path_sep = '\\';
#else
const double bytes_per_kb = 1000.0;
const char *const units[] = {"B", "KB", "MB", "GB", "TB"};
const char path_sep = '/';
#endif

char *basename(char *path)
{
	int i = 0;
	char c = path[i];
	int last_slash_index = -1;
	while (c != '\0')
	{
		if (c == path_sep)
		{
			last_slash_index = i;
		}
		++i;
		c = path[i];
	}
	return path + last_slash_index + 1;
}

int main(int argc, char **argv)
{
	if (argc == 1 || argc == 2 && (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0))
	{
		char *base = basename(argv[0]);
		printf("Usage: %s <number(s)...>\n", base);
		exit(0);
	}
	for (int i = 1; i < argc; ++i)
	{
		int index = 0;
		char *end;
		double size = strtod(argv[i], &end);
		if (end == argv[i]) {
			printf("Invalid number: '%s'\n", argv[i]);
			exit(1);
		}
		while (size >= bytes_per_kb && index < 4)
		{
			size /= bytes_per_kb;
			++index;
		}
		printf("%0.2f %s\n", size, units[index]);
	}
}
